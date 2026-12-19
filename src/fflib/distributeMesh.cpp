#include "ff++.hpp"
#include <map>
#include <array>
#include <limits>
#include <algorithm>

#ifdef FF_WITH_METIS
#include "metis.h"
#endif

#ifdef FF_WITH_SCOTCH
#include "PartitionScotch.hpp"
#endif

#ifdef PARALLELE
#include <mpi.h>
#endif

#if defined(PARALLELE) && defined(FF_WITH_PARMETIS)
#include "PartitionParmetis.hpp"
#endif


extern long mpisize, mpirank;
static const size_t CHUNK = size_t(512) << 20;
static const int TAG_SCATTER_HDR = 2000;
static const int TAG_SCATTER_BUF = 2001;
static const int TAG_SCATTER_PART = 2002;
static const int TAG_PLOT_BUF = 2003;
static const int TAG_POU_CHECK = 1003;
static const int TAG_SYM_CHECK = 1004; 
static const int TAG_DOF_POU = 1001;
static const int TAG_DOF_NUM = 1002;

#ifdef PARALLELE
static inline MPI_Comm ffComm(pcommworld c) { return c ? *(MPI_Comm*)c : MPI_COMM_WORLD; }

int commRank(pcommworld c) { int r; MPI_Comm_rank(ffComm(c), &r); return r; }
int commSize(pcommworld c) { int s; MPI_Comm_size(ffComm(c), &s); return s; }
bool commIsNull(pcommworld c) { return c && *(MPI_Comm*)c == MPI_COMM_NULL; }
bool sameComm(pcommworld a, pcommworld b) {
  if (a == b) return true;
  int r;
  MPI_Comm_compare(ffComm(a), ffComm(b), &r);
  return r == MPI_IDENT || r == MPI_CONGRUENT;
}
#else
int commRank(pcommworld c) { FF_DIST_FORWARD(FFH_commRank, commRank, c); return 0; }
int commSize(pcommworld c) { FF_DIST_FORWARD(FFH_commSize, commSize, c); return 1; }
bool commIsNull(pcommworld c) { FF_DIST_FORWARD(FFH_commIsNull, commIsNull, c); return false; }
bool sameComm(pcommworld a, pcommworld b) { FF_DIST_FORWARD(FFH_sameComm, sameComm, a, b); return true; }
#endif

#ifdef PARALLELE
// Rang dans comm du rang 0 du monde, -1 s'il n'y est pas (operation locale, sans communication).
int plotRoot(pcommworld c) {
  MPI_Group gw, gc;
  MPI_Comm_group(MPI_COMM_WORLD, &gw);
  MPI_Comm_group(ffComm(c), &gc);
  int zero = 0, r;
  MPI_Group_translate_ranks(gw, 1, &zero, gc, &r);
  MPI_Group_free(&gw); MPI_Group_free(&gc);
  return r == MPI_UNDEFINED ? -1 : r;
}
// Vrai si le rang 0 du monde appartient a comm.
static bool worldRootIn(pcommworld c) { return plotRoot(c) >= 0; }
#else
int plotRoot(pcommworld c) { FF_DIST_FORWARD(FFH_plotRoot, plotRoot, c); return 0; }
static bool worldRootIn(pcommworld) { return true; }
#endif

// Erreur COLLECTIVE sur comm. Le constructeur d'Error n'affiche le message que sur
// le rang 0 du monde : s'il n'est pas dans comm, le rang 0 de comm l'affiche.
void distributedError(pcommworld comm, const char* msg) {
  FF_DIST_FORWARD(FFH_distributedError, distributedError, comm, msg);
  if (commRank(comm) == 0 && !worldRootIn(comm))
    cerr << "[rank " << mpirank << "] " << msg << endl;
  ExecError(msg);
}

// Erreur LOCALE (ce rang seul). Les autres rangs ne l'attendent pas.
void localError(const char* msg) {
  if (mpirank != 0) cerr << "[rank " << mpirank << "] " << msg << endl;
  ExecError(msg);
}

#ifdef PARALLELE
pcommworld duplicateComm(pcommworld c) {
  if (commIsNull(c))
    localError("distribute: this rank does not belong to comm (MPI_COMM_NULL);"
              " call distribute inside if (comm) {...}");

  MPI_Comm* d = new MPI_Comm;
  MPI_Comm_dup(ffComm(c), d);
  return d;
}

void releaseComm(pcommworld c) {
  if (!c) return;
  MPI_Comm* p = (MPI_Comm*)c;
  int finalized = 0;
  MPI_Finalized(&finalized);
  if (!finalized && *p != MPI_COMM_NULL) MPI_Comm_free(p);
  delete p;
}
#else
pcommworld duplicateComm(pcommworld c) { FF_DIST_FORWARD(FFH_duplicateComm, duplicateComm, c); return nullptr; }
void releaseComm(pcommworld c) { FF_DIST_FORWARD(FFH_releaseComm, releaseComm, c); }
#endif

template<class Mesh>
int computeGlobalPartition(const Mesh &Th, KN<int> &part, const std::string &method, pcommworld comm, bool broadcast, int nWorkers){
    FF_DIST_FORWARD(FFH_computeGlobalPartition + ffDistMeshIndex<Mesh>(), computeGlobalPartition<Mesh>,
                    Th, part, method, comm, broadcast, nWorkers);
    const int nbt = Th.nt, nbv = Th.nv;
    const int nve = Mesh::Element::nv;
    const int csize = commSize(comm), crank = commRank(comm);

    // Séquentiel
    if (csize <= 1){
        part = 0;
        return DIST_OK;
    }

    int status = checkPartitionMethod(method);
    if (!status && csize >= nbt) status = DIST_NT_TOO_SMALL;
    if (status) return status;
#ifndef FF_WITH_METIS
    // checked here and not in checkPartitionMethod: "metis" is the default method and no partitioner is needed
    // on one process or with a user partition
    if (method == "metis") return DIST_METIS_NA;
#endif
    
    if (method == "parmetis") {
#if defined(PARALLELE) && defined(FF_WITH_PARMETIS)
      MPI_Comm cwp = ffComm(comm);
      if (ffParmetisPartFaceDual(Th, csize, (int*)part, cwp, nWorkers) != 0)
        status = DIST_PART_FAILED;
      return status;                 // tous les rangs ont part : pas de broadcast
#endif
  }

    if (crank == 0) {
      if (method == "metis") {
#ifdef FF_WITH_METIS
        idx_t nt = nbt, nv = nbv;
        KN<idx_t> eptr(nt + 1), elmnts(nve * nt), npart(nv), epart(nt, 0);
        for (idx_t k = 0, i = 0; k < nt; ++k) {
          eptr[k] = i;
          for (idx_t j = 0; j < nve; j++)
            elmnts[i++] = Th(k, j);
          eptr[k + 1] = i;
        }
        idx_t nparts = csize, edgecut, ncommon = 1;
        METIS_PartMeshDual(&nt, &nv, eptr, (idx_t *)elmnts, 0, 0, &ncommon, &nparts, 0, 0,
                          &edgecut, (idx_t *)epart, (idx_t *)npart);
        for (int k = 0; k < nbt; ++k) part[k] = (int)epart[k];
#endif
      }
      else {  // "scotch"
#ifdef FF_WITH_SCOTCH
        KN<SCOTCH_Num> epart(nbt);
        SCOTCH_randomReset();
        if (ffScotchPartFaceDual(Th, (SCOTCH_Num)csize, (SCOTCH_Num *)epart) != 0){
          status = DIST_PART_FAILED;
        }
        else {
          for (int k = 0; k < nbt; ++k) part[k] = (int)epart[k];
        }
#endif
      }
    }

  // --- Broadcast depuis le rang 0 (uniquement en build MPI) ---
#ifdef PARALLELE
  if (broadcast){
    MPI_Comm cw = ffComm(comm);
    MPI_Bcast((int*)part, nbt, MPI_INT, 0, cw);
  }
#endif
  return status;
}

const char* distributeStatusMessage(int status) {
  switch (status) {
    case DIST_PART_SIZE: return "distribute: partition[] requires Th.nt values";
    case DIST_PART_RANGE : return "distribute: partition[] has a value outside [0, comm size[";
    case DIST_PART_EMPTY : return "distribute: at least one rank gets no element: use fewer ranks in comm or refine the mesh";
    case DIST_NT_TOO_SMALL : return "distribute: the size of comm must be < Th.nt";
    case DIST_PART_FAILED : return "distribute: partitioning failure";
    case DIST_METHOD_BAD : return "distribute: unknown partmethod (expected \"metis\", \"scotch\" or \"parmetis\")";
    case DIST_SCOTCH_NA : return "distribute: scotch partitioner is not available in this build";
    case DIST_PARMETIS_NA : return "distribute: parmetis partitioner is not available in this build";
    case DIST_PARMETIS_SCAT : return "distribute: parmetis is not compatible with scatter mode";
    case DIST_ARG_METHOD : return "distribute: partmethod differs between ranks";
    case DIST_ARG_OVERLAP : return "distribute: overlap differs between ranks";
    case DIST_ARG_KEEPGLOBAL : return "distribute: keepGlobal differs between ranks";
    case DIST_ARG_SCATTER : return "distribute: scatter argument does not agree with detected mode";
    case DIST_ARG_PARTWORKERS : return "distribute: partworkers argument differs between ranks";
    case DIST_METIS_NA : return "distribute: metis partitioner is not available in this build (use another partmethod= or partition=)";
  }
  return "distribute: unknown status";
}

int checkPartitionMethod(const std::string &method) {
  FF_DIST_FORWARD(FFH_checkPartitionMethod, checkPartitionMethod, method);
  if (method != "metis" && method != "scotch" && method != "parmetis") return DIST_METHOD_BAD;
#ifndef FF_WITH_SCOTCH
  if (method == "scotch") return DIST_SCOTCH_NA;
#endif
#if !defined(PARALLELE) || !defined(FF_WITH_PARMETIS)
  if (method == "parmetis") return DIST_PARMETIS_NA;
#endif
  return DIST_OK;
}

int checkPartitionUsable(const KN<int>& part, int nt, int nparts, bool allowEmpty){
  if (part.n != nt) return DIST_PART_SIZE;
  KN<int> count(nparts, 0);
  for (int k = 0; k < nt; ++k){
    const int p = part[k];
    if (p < 0 || p >= nparts) return DIST_PART_RANGE;
    count[p]++;
  }
  if (!allowEmpty){
    for (int r = 0; r < nparts; ++r) if (count[r] == 0) return DIST_PART_EMPTY;
  }
  return DIST_OK;
}

#ifdef PARALLELE
template<class T, class Vec>
static void exchangeOnIntersections(MPI_Comm cw, const KN<int>& nbr, const KN<KN<long>>& dofI, const Vec& v, MPI_Datatype dt, int tag, std::vector<std::vector<T>>& rcv)
{
  const int nN = nbr.n;
  std::vector<std::vector<T>> snd(nN);
  rcv.assign(nN, std::vector<T>());
  std::vector<MPI_Request> rq(2*nN);
  for (int j = 0; j < nN; ++j){
    const KN<long>& L = dofI[1+j];
    snd[j].resize(L.n);
    rcv[j].resize(L.n);
    for (long p = 0; p < L.n; ++p) snd[j][p] = v[L[p]];
    MPI_Irecv(rcv[j].data(), (int)L.n, dt, nbr[j], tag, cw, &rq[j]);
    MPI_Isend(snd[j].data(), (int)L.n, dt, nbr[j], tag, cw, &rq[nN+j]);
  }
  MPI_Waitall(2*nN, rq.data(), MPI_STATUSES_IGNORE);
}

static double pouResidualLocal(const KN<KN<long>>& dofI, const KN<double>& Ddof, int nLocDof, const std::vector<std::vector<double>>& rcvD){
  std::vector<double> sum(nLocDof);
  const int nN = dofI.n - 1;
  for (int d = 0; d < nLocDof; ++d) sum[d] = Ddof[d];
  for (int j = 0; j < nN; ++j){
    const KN<long>& L = dofI[1+j];
    for (long p = 0; p < L.n; ++p) sum[L[p]] += rcvD[j][p];
  }
  double e = 0.0;
  for (int d = 0; d < nLocDof; ++d) e = std::max(e, fabs(sum[d] - 1.0));
  return e;
}

int detectDistributionMode(int localNt, pcommworld comm)
{
  MPI_Comm cw = ffComm(comm);

  int size;
  MPI_Comm_size(cw, &size);

  int has = (localNt > 0) ? 1 : 0;
  KN<int> hasMesh(size);
  MPI_Allgather(&has, 1, MPI_INT, (int*)hasMesh, 1, MPI_INT, cw);

  int nHas = hasMesh.sum();
  if (nHas == size){
    return DM_REPLICATED;
  }
  else if (nHas == 1 && hasMesh[0] == 1){
    return DM_SCATTER;
  }
  else if (nHas == 0){
    distributedError(comm, "distribute: no rank has a mesh");
  }
  else if (hasMesh[0] == 0){
    distributedError(comm, "distribute: to use scatter mode, the global mesh must be built on rank 0 of comm");
  }
  else{
    distributedError(comm, "distribute: mixed mode not supported: either all ranks have the global mesh, or only rank 0 of comm");
  }
  return DM_REPLICATED;
}

int agreeOnStatus(int local, pcommworld comm){
  MPI_Comm cw = ffComm(comm);
  int global = 0;
  MPI_Allreduce(&local, &global, 1, MPI_INT, MPI_MAX, cw);
  return global;
}

static bool hasAttached(const Mesh3& Th) { return Th.meshS != nullptr; }
static bool hasAttached(const MeshS&) { return false; }
static bool hasAttached(const MeshL&) { return false; }
static bool hasAttached(const Mesh2&) { return false; }
static void rebuildAttached(Mesh3* Th, bool f) {if (f) Th->BuildMeshS();}
static void rebuildAttached(MeshS*, bool) {}
static void rebuildAttached(MeshL*, bool) {}
static void rebuildAttached(Mesh2*, bool) {}

template<class Mesh>
void sendMesh(const Mesh& Th, int dest, pcommworld comm){
  MPI_Comm cw = ffComm(comm);
  Serialize buf = Th.serialize();
  long long hdr[2] = { (long long)buf.size(), hasAttached(Th) ? 1LL : 0LL};

  MPI_Send(hdr, 2, MPI_LONG_LONG, dest, TAG_SCATTER_HDR, cw);

  char* raw = (char*)buf;
  size_t total = (size_t)hdr[0], off = 0;
  while (off < total) {
    int n = (int)std::min(CHUNK, total - off);
    MPI_Send(raw+off, n, MPI_BYTE, dest, TAG_SCATTER_BUF, cw);
    off +=n;
  }
}

template<class Mesh>
Mesh* recvMesh(int src, pcommworld comm){
  MPI_Comm cw = ffComm(comm);
  MPI_Status st;
  long long hdr[2];
  MPI_Recv(hdr, 2, MPI_LONG_LONG, src, TAG_SCATTER_HDR, cw, &st);
  ffassert(hdr[0]>0);

  Serialize buf((size_t)hdr[0], Fem2D::GenericMesh_magicmesh);
  char* raw = (char*)buf;
  size_t total = (size_t)hdr[0], off = 0;

  while (off < total){
    int n = (int)std::min(CHUNK, total-off);
    MPI_Recv(raw+off, n, MPI_BYTE, src, TAG_SCATTER_BUF, cw, &st);
    int got;
    MPI_Get_count(&st, MPI_BYTE, &got);
    off +=got;
  }

  Mesh* Th = new Mesh(buf);
  rebuildAttached(Th, hdr[1] != 0);
  return Th;
}

void sendPartition(const KN<int>& part, int dest, pcommworld comm){
  MPI_Comm cw = ffComm(comm);
  MPI_Send((int*)part, part.n, MPI_INT, dest, TAG_SCATTER_PART, cw);
}

KN<int> recvPartition(int n, int src, pcommworld comm){
  MPI_Comm cw = ffComm(comm);
  KN<int> partition(n);
  MPI_Status st;
  MPI_Recv((int*)partition, n, MPI_INT, src, TAG_SCATTER_PART, cw, &st);
  return partition;
}

int bcastInt(int v, int root, pcommworld comm){
  MPI_Bcast(&v, 1, MPI_INT, root, ffComm(comm));
  return v;
}

void gatherPlotBuffers(const std::vector<char>& mine, int root, pcommworld comm,
                       std::vector<std::vector<char>>& all){
  MPI_Comm cw = ffComm(comm);
  int rank, size;
  MPI_Comm_rank(cw, &rank);
  MPI_Comm_size(cw, &size);
  long long n = (long long)mine.size();
  std::vector<long long> sizes(rank == root ? size : 0);
  MPI_Gather(&n, 1, MPI_LONG_LONG, sizes.data(), 1, MPI_LONG_LONG, root, cw);

  if (rank != root){
    char* raw = const_cast<char*>(mine.data());
    size_t total = mine.size(), off = 0;
    while (off < total){
      int c = (int)std::min(CHUNK, total - off);
      MPI_Send(raw + off, c, MPI_BYTE, root, TAG_PLOT_BUF, cw);
      off += c;
    }
    all.clear();
    return;
  }
  all.assign(size, std::vector<char>());
  all[root] = mine;
  for (int r = 0; r < size; ++r){
    if (r == root) continue;
    all[r].resize((size_t)sizes[r]);
    size_t total = all[r].size(), off = 0;
    while (off < total){
      int c = (int)std::min(CHUNK, total - off);
      MPI_Recv(all[r].data() + off, c, MPI_BYTE, r, TAG_PLOT_BUF, cw, MPI_STATUS_IGNORE);
      off += c;
    }
  }
}
#else
int detectDistributionMode(int localNt, pcommworld comm){
  FF_DIST_FORWARD(FFH_detectDistributionMode, detectDistributionMode, localNt, comm);
  return DM_REPLICATED;
}

int agreeOnStatus(int local, pcommworld comm){
  FF_DIST_FORWARD(FFH_agreeOnStatus, agreeOnStatus, local, comm);
  return local;
}

template<class Mesh>
void sendMesh(const Mesh& Th, int dest, pcommworld comm){
  FF_DIST_FORWARD(FFH_sendMesh + ffDistMeshIndex<Mesh>(), sendMesh<Mesh>, Th, dest, comm);
  ExecError("sendMesh is used only in a parallel setting.");
}
template<class Mesh>
Mesh* recvMesh(int src, pcommworld comm){
  FF_DIST_FORWARD(FFH_recvMesh + ffDistMeshIndex<Mesh>(), recvMesh<Mesh>, src, comm);
  ExecError("recvMesh is used only in a parallel setting.");
  return nullptr;
}
void sendPartition(const KN<int>& part, int dest, pcommworld comm){
  FF_DIST_FORWARD(FFH_sendPartition, sendPartition, part, dest, comm);
  ExecError("sendPartition is only used in a parallel setting");
}
KN<int> recvPartition(int n, int src, pcommworld comm){
  FF_DIST_FORWARD(FFH_recvPartition, recvPartition, n, src, comm);
  ExecError("recvPartition is only used in a parallel setting");
  return KN<int>(0);
}
int bcastInt(int v, int root, pcommworld comm) {
  FF_DIST_FORWARD(FFH_bcastInt, bcastInt, v, root, comm);
  return v;
}
void gatherPlotBuffers(const std::vector<char>& mine, int root, pcommworld comm, std::vector<std::vector<char>>& all){
  FF_DIST_FORWARD(FFH_gatherPlotBuffers, gatherPlotBuffers, mine, root, comm, all);
  all.assign(1, mine);
}

#endif

// Garde-fou de l'evaluation d'une fonction EF distribuee
static int g_devalDepth = 0;           // scopes ouverts
static int g_devalLateDepth = 0;       // scopes lateOnly ouverts (formules)
static long g_devalFail = 0;           // refus depuis l'ouverture du scope externe
static int g_devalStatus = DEVAL_OK;   // premier refus
static double g_devalP[3] = {0., 0., 0.};
static int g_devalRetry = 0;           // operations refaites (functions found late, then transferred)
struct LateFE { void* fe; const void* DTh; void (*refresh)(void*); };
static std::vector<LateFE> g_devalLate;   // the late functions noted, in the order of the evaluations

const char* distributedEvalMessage(int status){
  switch (status) {
    case DEVAL_OUTSIDE:
      return "a distributed FE function is evaluated outside its local mesh (other mesh or other Dmesh): transfer it first, e.g. Vdh w = u;";
    case DEVAL_NOPOINT:
      return "a distributed FE function cannot be evaluated at an arbitrary point (real a = u, cout << u; u(x,y,z): on the local mesh)";
    case DEVAL_LATE:
      return "a distributed FE function is on a previous mesh of its Dmesh: transfer it first, e.g. u = u;";
    default:
      return "distributed FE function: evaluation refused";
  }
}

void distributedEvalFailure(int status, double x, double y, double z){
  if (g_devalDepth == 0) {
    // ExecError n'est affichee que par le rang 0 (lg.ypp) : le rang fautif parle lui-meme
    cerr << "[rank " << mpirank << "] " << distributedEvalMessage(status)
         << " (point " << x << ", " << y << ", " << z << ")" << endl;
    ExecError(distributedEvalMessage(status));
  }
  if (g_devalFail++ == 0) {
    g_devalStatus = status;
    g_devalP[0] = x; g_devalP[1] = y; g_devalP[2] = z;
  }
}

bool distributedEvalDeferred(){ return g_devalDepth > 0; }

bool distributedEvalMarkLate(void* fe, const void* DTh, void (*refresh)(void*)){
  if (g_devalDepth == 0 && g_devalLateDepth == 0) return false;
  for (const LateFE& l : g_devalLate) if (l.fe == fe) return true;
  g_devalLate.push_back(LateFE{fe, DTh, refresh});
  return true;
}

DistributedEvalScope::DistributedEvalScope(bool active, bool late)
  : act(active), lateOnly(late), nFail0(g_devalFail), nLate0(g_devalLate.size()){
  if (act) { if (lateOnly) ++g_devalLateDepth; else ++g_devalDepth; }
}

DistributedEvalScope::~DistributedEvalScope(){
  if (!act) return;
  if (lateOnly) --g_devalLateDepth;
  else if (--g_devalDepth == 0) { g_devalFail = 0; g_devalStatus = DEVAL_OK; }
  if (g_devalLate.size() > nLate0) g_devalLate.resize(nLate0);
  if (g_devalDepth == 0 && g_devalLateDepth == 0) { g_devalRetry = 0; g_devalLate.clear(); }
}

// the late functions noted since nLate0: those of the Dmesh DTh transferred (c = c) in the order of the evaluations
// (the same on all the processes: the same operation); false if one is of another Dmesh (refused)
static bool transferLate(size_t nLate0, const void* DTh, pcommworld comm){
  std::vector<LateFE> late(g_devalLate.begin() + nLate0, g_devalLate.end());
  g_devalLate.resize(nLate0);
  const int n = late.size();
  int other = 0;
  for (const LateFE& l : late) if (!DTh || l.DTh != DTh) other = 1;
  if (agreeOnStatus(other, comm)) return false;
  if (agreeOnStatus(n, comm) != -agreeOnStatus(-n, comm))
    distributedError(comm, "distributed FE functions on a previous mesh of their Dmesh, not the same on all the processes: transfer them first, e.g. u = u;");
  if (++g_devalRetry > 4) distributedError(comm, "distributed FE functions on a previous mesh of their Dmesh: transfer them first, e.g. u = u;");
  for (const LateFE& l : late) l.refresh(l.fe);
  return true;
}

bool DistributedEvalScope::check(pcommworld comm, const void* DTh){
  if (!act) return false;
  int local = (g_devalFail > nFail0) ? g_devalStatus : DEVAL_OK;
  if (local == DEVAL_OK && g_devalLate.size() > nLate0) local = DEVAL_LATE;
  int global = agreeOnStatus(local, comm);   // MPI_MAX
  if (global == DEVAL_OK) return false;
  if (global == DEVAL_LATE) {
    if (transferLate(nLate0, DTh, comm)) { g_devalFail = nFail0; return true; }
    local = (g_devalLate.size() > nLate0 || local == DEVAL_LATE) ? DEVAL_OUTSIDE : local;
    global = DEVAL_OUTSIDE;
  }
  if (local != DEVAL_OK)
    cerr << "[rank " << mpirank << "] " << distributedEvalMessage(local) << " (first point "
         << g_devalP[0] << ", " << g_devalP[1] << ", " << g_devalP[2] << ")" << endl;
  ExecError(distributedEvalMessage(global));
  return false;
}

bool DistributedEvalScope::checkLate(pcommworld comm, const void* DTh){
  if (!act || g_devalLate.size() == nLate0) return false;   // nothing late: no communication
  for (size_t i = nLate0; i < g_devalLate.size(); ++i)
    if (g_devalLate[i].DTh != DTh) {   // a late function of another Dmesh: refused (immediate, as before)
      g_devalLate.resize(nLate0);
      cerr << "[rank " << mpirank << "] " << distributedEvalMessage(DEVAL_OUTSIDE) << endl;
      ExecError(distributedEvalMessage(DEVAL_OUTSIDE));
    }
  return transferLate(nLate0, DTh, comm);
}


static KN<long> trivialNumbering(int nLocDof, long& globalNdof){
  KN<long> num(nLocDof);
  for (int d = 0; d < nLocDof; ++d) num[d] = d;
  globalNdof = nLocDof;
  return num;
}

#ifndef PARALLELE
KN<long> distributedDofNumbering(pcommworld comm, const KN<KN<long> > &dofI, const KN<double> &Ddof, int nLocDof, long &globalNdof)
{
  FF_DIST_FORWARD(FFH_distributedDofNumbering, distributedDofNumbering, comm, dofI, Ddof, nLocDof, globalNdof);
  return trivialNumbering(nLocDof, globalNdof);
}

double checkPartitionOfUnity(pcommworld comm, const KN<KN<long> >& dofI, const KN<double>& Ddof, int nLocDof){
  FF_DIST_FORWARD(FFH_checkPartitionOfUnity, checkPartitionOfUnity, comm, dofI, Ddof, nLocDof);
  return 0.0;
}

int checkIntersectionSymmetry(pcommworld comm, const KN<KN<long>>& dofI) {
  FF_DIST_FORWARD(FFH_checkIntersectionSymmetry, checkIntersectionSymmetry, comm, dofI);
  return -1;
}

int checkPartitionConsistency(pcommworld comm, const KN<int> &part) {
  FF_DIST_FORWARD(FFH_checkPartitionConsistency, checkPartitionConsistency, comm, part);
  return 0;
}

template<class R> R distributedReduce(pcommworld comm, R local) {
  FF_DIST_FORWARD(FFH_distributedReduce + ffDistRIndex<R>(), distributedReduce<R>, comm, local);
  return local;
}
template double distributedReduce<double>(pcommworld, double);
template Complex distributedReduce<Complex>(pcommworld, Complex);

double distributedMax(pcommworld comm, double local) {
  FF_DIST_FORWARD(FFH_distributedMax, distributedMax, comm, local);
  return local;
}

#else
KN<long> distributedDofNumbering(pcommworld comm, const KN<KN<long>>& dofI, const KN<double>& Ddof, int nLocDof, long& globalNdof)
{
  if (commSize(comm) <= 1) return trivialNumbering(nLocDof, globalNdof);

  MPI_Comm cw = ffComm(comm);
  const int nN = dofI.n - 1;
  ffassert(dofI[0].n == nN);
  KN<int> nbr(nN);
  for (int j = 0; j < nN; ++j) nbr[j] = (int)dofI[0][j];
  int rank, size;
  MPI_Comm_rank(cw, &rank);
  MPI_Comm_size(cw, &size);

  std::vector<std::vector<double>> rcvD;
  exchangeOnIntersections<double>(cw, nbr, dofI, Ddof, MPI_DOUBLE, TAG_DOF_POU, rcvD);

  const double EPS = 1.0e-12; // HPDDM_EPS
  std::vector<char> owned(nLocDof, 1);

  for (int j = 0; j < nN; ++j){
    const KN<long>& L = dofI[1+j];
    for (long p = 0; p <L.n; ++p){
      const long d = L[p];
      const double v = Ddof[d] - rcvD[j][p];
      const bool win = (v > EPS) || (fabs(v) < EPS && rank > nbr[j]);
      if (!win) owned[d] = 0;
    }
  }

  long nOwned = 0;
  for (int d = 0; d < nLocDof; ++d) if (owned[d]) ++nOwned;

  std::vector<long> counts(size);
  MPI_Allgather(&nOwned, 1, MPI_LONG, counts.data(), 1, MPI_LONG, cw);

  long start = 0;
  for (int r = 0; r < rank; ++r) start += counts[r];
  globalNdof = 0;
  for (int r = 0; r < size; ++r) globalNdof += counts[r];

  KN<long> num(nLocDof, -1L);
  long c = start;
  for (int d = 0; d < nLocDof; ++d) if (owned[d]) num[d] = c++;

  std::vector<std::vector<long>> rcvN;
  exchangeOnIntersections<long>(cw, nbr, dofI, num, MPI_LONG, TAG_DOF_NUM, rcvN);

  for (int j = 0; j < nN; ++j){
    const KN<long>& L = dofI[1+j];
    for (long p = 0; p < L.n; ++p) {
      const long d = L[p];
      if (num[d] < 0 && rcvN[j][p] >= 0) num[d] = rcvN[j][p];
    }
  }
  if (nLocDof > 0) ffassert(num.min() >= 0);
  return num;
}

double checkPartitionOfUnity(pcommworld comm, const KN<KN<long>>& dofI, const KN<double>& Ddof, int nLocDof){
  if (commSize(comm) <= 1) return 0.0;

  MPI_Comm cw = ffComm(comm);
  const int nN = dofI.n-1;
  ffassert(dofI[0].n == nN);
  ffassert(Ddof.n == nLocDof);
  KN<int> nbr(nN);
  for (int j = 0; j < nN; ++j) nbr[j] = (int)dofI[0][j];

  std::vector<std::vector<double>> rcvD;
  exchangeOnIntersections<double>(cw, nbr, dofI, Ddof, MPI_DOUBLE, TAG_POU_CHECK, rcvD);

  const double e = pouResidualLocal(dofI, Ddof, nLocDof, rcvD);

  double eg = 0.0;
  MPI_Allreduce(&e, &eg, 1, MPI_DOUBLE, MPI_MAX, cw);
  return eg;
}

// Return -1 if all sizes match, else the local index of the faulty neighbour
// Application before purge, to have all Irecv matched
int checkIntersectionSymmetry(pcommworld comm, const KN<KN<long>>& dofI) {
  if (commSize(comm) <= 1) return -1;

  MPI_Comm cw = ffComm(comm);
  const int nN = dofI.n -1;
  ffassert(dofI[0].n == nN);

  std::vector<MPI_Request> rq(2*nN);
  std::vector<long> mine(nN), his(nN);
  for (int j = 0; j < nN; ++j) mine[j] = dofI[1+j].n;
  for (int j = 0; j < nN; ++j){
    const int nb = (int)dofI[0][j];
    MPI_Irecv(&his[j], 1, MPI_LONG, nb, TAG_SYM_CHECK, cw, &rq[j]);
    MPI_Isend(&mine[j], 1, MPI_LONG, nb, TAG_SYM_CHECK, cw, &rq[nN+j]);
  }
  MPI_Waitall(2*nN, rq.data(), MPI_STATUSES_IGNORE);

  for (int j = 0; j < nN; ++j) if (mine[j] != his[j]) return j;
  return -1;
}

int checkPartitionConsistency(pcommworld comm, const KN<int>& part){
  if (commSize(comm) <= 1) return 0;

  MPI_Comm cw = ffComm(comm);
  int rank;
  MPI_Comm_rank(cw, &rank);

  int bad = (agreeOnStatus(part.n, comm) != part.n) ? 1 : 0;
  if (agreeOnStatus(bad, comm)) return 1;

  KN<int> ref(part.n);
  if (rank == 0) ref = part;
  MPI_Bcast((int*)ref, part.n, MPI_INT, 0, cw);
  for (int k = 0; k < part.n; ++k){
    if (ref[k] != part[k]) {bad = 1; break; }
  }

  return agreeOnStatus(bad, comm);
}

template<class R>
R distributedReduce(pcommworld comm, R local) {
  if (commSize(comm) <= 1) return local;

  MPI_Comm cw = ffComm(comm);
  R global;
  MPI_Allreduce(&local, &global, sizeof(R)/sizeof(double), MPI_DOUBLE, MPI_SUM, cw);
  return global;
}
template double distributedReduce<double>(pcommworld, double);
template Complex distributedReduce<Complex>(pcommworld, Complex);

// the max over the processes of comm (the min: -distributedMax(comm, -x)). Collective.
double distributedMax(pcommworld comm, double local) {
  if (commSize(comm) <= 1) return local;
  double global;
  MPI_Allreduce(&local, &global, 1, MPI_DOUBLE, MPI_MAX, ffComm(comm));
  return global;
}

#endif

// The cover of a distributed mesh built from the pieces of the processes (distribute(Th, pieces=true), the adaptation of
// a distributed mesh): P the piece of this process (its own elements, no overlap), ilab the label of its border elements
// on the interfaces with the other processes (not kept). No global mesh: the processes whose bounding boxes are at most
// (depth + 1) hmax away exchange their boundary vertices (the vertices found on both sides: the interfaces), then the
// elements at most depth layers from their interfaces. The cover: the piece and the elements received; coverPart: the
// process of each element. The same order on all the processes (the distributed fespaces compare the intersections
// dof by dof): the vertices sorted by their key (the lowest process which has the vertex, its number there), the
// elements by (process, number in its piece). The boundary faces of the cover without border element: label 9999 (as
// the cover of distribute). periodicLabels (distribute(..., pieces=true, periodic=)): the labels of the periodic
// borders; the elements at most depth layers from them are also sent to all the processes (the band around the
// periodic borders: the elements on the other side of a periodic border are far away in space).
namespace {
typedef std::pair<int, int> PieceKey;
template<class Rd> inline void setCoords(Rd &X, const double *c) { for (int j = 0; j < Rd::d; ++j) X[j] = c[j]; }
}

template<class Mesh>
Mesh* gatherPiecesCover(const Mesh& P, int ilab, long depth, pcommworld comm, KN<int>& coverPart,
                        const KN<long>* periodicLabels) {
#ifndef PARALLELE
  FF_DIST_FORWARD(FFH_gatherPiecesCover + ffDistMeshIndex<Mesh>(), gatherPiecesCover<Mesh>, P, ilab, depth, comm, coverPart,
                  periodicLabels);
#endif
  typedef typename Mesh::Element T;
  typedef typename Mesh::BorderElement B;
  typedef typename Mesh::Vertex V;
  typedef typename Mesh::Rd Rd;
  const int d = Rd::d, nve = T::nv, nvb = B::nv, nea = T::nea, nva = T::nva;
  int rank = 0, size = 1;
#ifdef PARALLELE
  MPI_Comm cw = ffComm(comm);
  MPI_Comm_rank(cw, &rank);
  MPI_Comm_size(cw, &size);
#endif
  std::vector<PieceKey> key(P.nv);         // the key of each vertex of the piece
  for (int i = 0; i < P.nv; ++i) key[i] = PieceKey(rank, i);
  std::vector<std::vector<long long> > rI; // the messages received: integers, coordinates
  std::vector<std::vector<double> > rX;
  std::vector<int> rFrom;
#ifdef PARALLELE
  if (size > 1) {
    const double inf = std::numeric_limits<double>::max();
    std::vector<double> bb(2*d), bbAll(2*d*size);
    for (int j = 0; j < d; ++j) { bb[j] = inf; bb[d + j] = -inf; }
    double hloc = 0, hmax = 0;
    for (int i = 0; i < P.nv; ++i) for (int j = 0; j < d; ++j) { bb[j] = std::min(bb[j], P(i)[j]); bb[d + j] = std::max(bb[d + j], P(i)[j]); }
    for (int k = 0; k < P.nt; ++k) for (int a = 0; a < nve; ++a) for (int b = a + 1; b < nve; ++b)
      hloc = std::max(hloc, ((Rd)P[k][a] - (Rd)P[k][b]).norme());
    MPI_Allgather(bb.data(), 2*d, MPI_DOUBLE, bbAll.data(), 2*d, MPI_DOUBLE, cw);
    MPI_Allreduce(&hloc, &hmax, 1, MPI_DOUBLE, MPI_MAX, cw);
    double ext = 0;
    {
      std::vector<double> g(2*d);
      for (int j = 0; j < d; ++j) { g[j] = inf; g[d + j] = -inf; }
      for (int r = 0; r < size; ++r) for (int j = 0; j < d; ++j)
        if (bbAll[2*d*r + j] <= bbAll[2*d*r + d + j]) { g[j] = std::min(g[j], bbAll[2*d*r + j]); g[d + j] = std::max(g[d + j], bbAll[2*d*r + d + j]); }
      for (int j = 0; j < d; ++j) if (g[j] <= g[d + j]) ext = std::max(ext, g[d + j] - g[j]);
    }
    const double tol = 1e-9*std::max(ext, 1e-300), margin = (depth + 1)*hmax + tol;
    auto near = [&](int r, const double *X, double m) {// X in the box of r enlarged by m
      for (int j = 0; j < d; ++j) if (X[j] < bbAll[2*d*r + j] - m || X[j] > bbAll[2*d*r + d + j] + m) return false;
      return true;
    };
    std::vector<int> nbr;                  // the candidate neighbours: the boxes at most margin away
    for (int r = 0; r < size; ++r) {
      if (r == rank || bbAll[2*d*r] > bbAll[2*d*r + d] || bb[0] > bb[d]) continue;
      bool ok = true;
      for (int j = 0; j < d; ++j) if (bbAll[2*d*r + d + j] < bb[j] - margin || bbAll[2*d*r + j] > bb[d + j] + margin) ok = false;
      if (ok) nbr.push_back(r);
    }
    const int nn = nbr.size();
    // the exchanges with the neighbours: Isend, then Probe + Recv (the sizes are not known)
    auto exchangeD = [&](const std::vector<std::vector<double> > &out, std::vector<std::vector<double> > &in, int tag) {
      std::vector<MPI_Request> rq(nn);
      for (int q = 0; q < nn; ++q) MPI_Isend(out[q].data(), out[q].size(), MPI_DOUBLE, nbr[q], tag, cw, &rq[q]);
      in.assign(nn, std::vector<double>());
      for (int q = 0; q < nn; ++q) {
        MPI_Status st; int n;
        MPI_Probe(nbr[q], tag, cw, &st);
        MPI_Get_count(&st, MPI_DOUBLE, &n);
        in[q].resize(n);
        MPI_Recv(in[q].data(), n, MPI_DOUBLE, nbr[q], tag, cw, MPI_STATUS_IGNORE);
      }
      MPI_Waitall(nn, rq.data(), MPI_STATUSES_IGNORE);
    };
    auto exchangeI = [&](const std::vector<std::vector<long long> > &out, std::vector<std::vector<long long> > &in, int tag) {
      std::vector<MPI_Request> rq(nn);
      for (int q = 0; q < nn; ++q) MPI_Isend(out[q].data(), out[q].size(), MPI_LONG_LONG, nbr[q], tag, cw, &rq[q]);
      in.assign(nn, std::vector<long long>());
      for (int q = 0; q < nn; ++q) {
        MPI_Status st; int n;
        MPI_Probe(nbr[q], tag, cw, &st);
        MPI_Get_count(&st, MPI_LONG_LONG, &n);
        in[q].resize(n);
        MPI_Recv(in[q].data(), n, MPI_LONG_LONG, nbr[q], tag, cw, MPI_STATUS_IGNORE);
      }
      MPI_Waitall(nn, rq.data(), MPI_STATUSES_IGNORE);
    };
    // the boundary vertices of the piece (on a face of only one element)
    std::vector<char> bv(P.nv, 0);
    {
      std::map<std::array<int, 3>, int> cnt;
      for (int k = 0; k < P.nt; ++k) for (int f = 0; f < nea; ++f) {
        std::array<int, 3> s = {-1, -1, -1};
        for (int l = 0; l < nva; ++l) s[l] = P(k, T::nvadj[f][l]);
        std::sort(s.begin(), s.begin() + nva);
        cnt[s]++;
      }
      for (auto &c : cnt) if (c.second == 1) for (int l = 0; l < nva; ++l) bv[c.first[l]] = 1;
    }
    // they are sent to the neighbours (those in their box): number, coordinates
    std::vector<std::vector<double> > out(nn), in;
    for (int q = 0; q < nn; ++q)
      for (int i = 0; i < P.nv; ++i) {
        if (!bv[i]) continue;
        double X[3] = {0, 0, 0};
        for (int j = 0; j < d; ++j) X[j] = P(i)[j];
        if (!near(nbr[q], X, tol)) continue;
        out[q].push_back(i);
        for (int j = 0; j < d; ++j) out[q].push_back(X[j]);
      }
    exchangeD(out, in, 2010);
    // the vertices found on both sides: the interfaces; the key, the lowest (process, number)
    std::vector<char> seed(P.nv, 0);
    {
      const double q = 4*tol;
      std::map<std::array<long long, 3>, std::vector<int> > grid;
      auto cell = [&](const double *X) { std::array<long long, 3> c = {0, 0, 0}; for (int j = 0; j < d; ++j) c[j] = (long long)std::floor(X[j]/q); return c; };
      for (int i = 0; i < P.nv; ++i) if (bv[i]) {
        double X[3] = {0, 0, 0};
        for (int j = 0; j < d; ++j) X[j] = P(i)[j];
        grid[cell(X)].push_back(i);
      }
      for (int qn = 0; qn < nn; ++qn)
        for (size_t p = 0; p + d < in[qn].size() + 1; p += 1 + d) {
          const int jr = (int)in[qn][p];
          const double *X = &in[qn][p + 1];
          std::array<long long, 3> c0 = cell(X);
          for (int a = -1; a <= 1; ++a) for (int b = (d > 1 ? -1 : 0); b <= (d > 1 ? 1 : 0); ++b) for (int e = (d > 2 ? -1 : 0); e <= (d > 2 ? 1 : 0); ++e) {
            std::array<long long, 3> c = {c0[0] + a, c0[1] + b, c0[2] + e};
            auto it = grid.find(c);
            if (it == grid.end()) continue;
            for (int i : it->second) {
              double dist = 0;
              for (int j = 0; j < d; ++j) dist = std::max(dist, std::abs(P(i)[j] - X[j]));
              if (dist > tol) continue;
              seed[i] = 1;
              key[i] = std::min(key[i], PieceKey(nbr[qn], jr));
            }
          }
        }
    }
    // the elements at most depth layers from the interfaces
    std::vector<char> em(P.nt, 0), vm(seed.begin(), seed.end());
    for (long l = 0; l < depth; ++l) {
      for (int k = 0; k < P.nt; ++k) if (!em[k]) for (int a = 0; a < nve; ++a) if (vm[P(k, a)]) { em[k] = 2; break; }
      for (int k = 0; k < P.nt; ++k) if (em[k] == 2) { em[k] = 1; for (int a = 0; a < nve; ++a) vm[P(k, a)] = 1; }
    }
    // the message to each neighbour (the elements with a vertex at most margin from its box): the vertices (key,
    // label, coordinates), the elements (number, label, vertices), the border elements not on the interfaces
    std::vector<std::vector<long long> > oI(nn), iI;
    for (int q = 0; q < nn; ++q) {
      std::vector<int> vloc(P.nv, -1), ek;
      for (int k = 0; k < P.nt; ++k) {
        if (!em[k]) continue;
        bool ok = false;
        for (int a = 0; a < nve && !ok; ++a) {
          double X[3] = {0, 0, 0};
          for (int j = 0; j < d; ++j) X[j] = P[k][a][j];
          ok = near(nbr[q], X, margin);
        }
        if (ok) ek.push_back(k);
      }
      std::vector<int> vl;
      for (int k : ek) for (int a = 0; a < nve; ++a) { int i = P(k, a); if (vloc[i] < 0) { vloc[i] = vl.size(); vl.push_back(i); } }
      std::vector<int> bl;
      std::vector<char> ein(P.nt, 0);
      for (int k : ek) ein[k] = 1;
      for (int e = 0; e < P.nbe; ++e) {
        if (P.be(e).lab == ilab) continue;
        int ie, k = P.BoundaryElement(e, ie);
        if (k >= 0 && k < P.nt && ein[k]) bl.push_back(e);
      }
      std::vector<long long> &I = oI[q];
      out[q].clear();
      I.push_back(vl.size()); I.push_back(ek.size()); I.push_back(bl.size());
      for (int i : vl) { I.push_back(key[i].first); I.push_back(key[i].second); I.push_back(P(i).lab); for (int j = 0; j < d; ++j) out[q].push_back(P(i)[j]); }
      for (int k : ek) { I.push_back(k); I.push_back(P[k].lab); for (int a = 0; a < nve; ++a) I.push_back(vloc[P(k, a)]); }
      for (int e : bl) { I.push_back(P.be(e).lab); for (int a = 0; a < nvb; ++a) I.push_back(vloc[P(P.be(e)[a])]); }
    }
    exchangeI(oI, iI, 2011);
    exchangeD(out, in, 2012);
    rI = iI; rX = in; rFrom = nbr;
    if (periodicLabels && periodicLabels->N()) {// the band around the periodic borders, to all the processes
      std::vector<char> pm(P.nv, 0), eb(P.nt, 0);
      for (int e = 0; e < P.nbe; ++e) {
        bool lab = false;
        for (int l = 0; l < periodicLabels->N(); ++l) lab = lab || P.be(e).lab == (*periodicLabels)[l];
        if (lab) for (int a = 0; a < nvb; ++a) pm[P(P.be(e)[a])] = 1;
      }
      for (long l = 0; l < depth; ++l) {
        for (int k = 0; k < P.nt; ++k) if (!eb[k]) for (int a = 0; a < nve; ++a) if (pm[P(k, a)]) { eb[k] = 2; break; }
        for (int k = 0; k < P.nt; ++k) if (eb[k] == 2) { eb[k] = 1; for (int a = 0; a < nve; ++a) pm[P(k, a)] = 1; }
      }
      std::vector<int> ek, vl, vloc(P.nv, -1), bl;
      for (int k = 0; k < P.nt; ++k) if (eb[k]) ek.push_back(k);
      for (int k : ek) for (int a = 0; a < nve; ++a) { int i = P(k, a); if (vloc[i] < 0) { vloc[i] = vl.size(); vl.push_back(i); } }
      for (int e = 0; e < P.nbe; ++e) {
        if (P.be(e).lab == ilab) continue;
        int ie, k = P.BoundaryElement(e, ie);
        if (k >= 0 && k < P.nt && eb[k]) bl.push_back(e);
      }
      std::vector<long long> I;
      std::vector<double> X;
      I.push_back(vl.size()); I.push_back(ek.size()); I.push_back(bl.size());
      for (int i : vl) { I.push_back(key[i].first); I.push_back(key[i].second); I.push_back(P(i).lab); for (int j = 0; j < d; ++j) X.push_back(P(i)[j]); }
      for (int k : ek) { I.push_back(k); I.push_back(P[k].lab); for (int a = 0; a < nve; ++a) I.push_back(vloc[P(k, a)]); }
      for (int e : bl) { I.push_back(P.be(e).lab); for (int a = 0; a < nvb; ++a) I.push_back(vloc[P(P.be(e)[a])]); }
      int nI = I.size(), nX = X.size();
      std::vector<int> cI(size), cX(size), oIo(size + 1, 0), oXo(size + 1, 0);
      MPI_Allgather(&nI, 1, MPI_INT, cI.data(), 1, MPI_INT, cw);
      MPI_Allgather(&nX, 1, MPI_INT, cX.data(), 1, MPI_INT, cw);
      for (int r = 0; r < size; ++r) { oIo[r + 1] = oIo[r] + cI[r]; oXo[r + 1] = oXo[r] + cX[r]; }
      std::vector<long long> aI(oIo[size]);
      std::vector<double> aX(oXo[size]);
      MPI_Allgatherv(I.data(), nI, MPI_LONG_LONG, aI.data(), cI.data(), oIo.data(), MPI_LONG_LONG, cw);
      MPI_Allgatherv(X.data(), nX, MPI_DOUBLE, aX.data(), cX.data(), oXo.data(), MPI_DOUBLE, cw);
      for (int r = 0; r < size; ++r) {
        if (r == rank || cI[r] <= 3) continue;
        rI.push_back(std::vector<long long>(aI.begin() + oIo[r], aI.begin() + oIo[r + 1]));
        rX.push_back(std::vector<double>(aX.begin() + oXo[r], aX.begin() + oXo[r + 1]));
        rFrom.push_back(r);
      }
    }
  }
#endif
  // the cover: the vertices (sorted by key), the elements (sorted by process and number), the border elements
  std::map<PieceKey, int> vnum;
  std::map<PieceKey, std::pair<std::array<double, 3>, int> > vdat;
  struct E { int r, k, lab; std::array<PieceKey, 4> v; };
  struct BE { int r, lab; std::array<PieceKey, 3> v; };
  std::vector<E> els;
  std::map<std::array<PieceKey, 3>, BE> bes;
  const PieceKey none(-1, -1);
  auto addBE = [&](const BE &b) {
    std::array<PieceKey, 3> s = {none, none, none};
    for (int a = 0; a < nvb; ++a) s[a] = b.v[a];
    std::sort(s.begin(), s.begin() + nvb);
    auto it = bes.find(s);
    if (it == bes.end() || b.r < it->second.r) bes[s] = b;// the orientation of the lowest process
  };
  for (int i = 0; i < P.nv; ++i) {
    std::array<double, 3> X = {0, 0, 0};
    for (int j = 0; j < d; ++j) X[j] = P(i)[j];
    vdat.insert(std::make_pair(key[i], std::make_pair(X, (int)P(i).lab)));
  }
  for (int k = 0; k < P.nt; ++k) {
    E e; e.r = rank; e.k = k; e.lab = P[k].lab;
    for (int a = 0; a < nve; ++a) e.v[a] = key[P(k, a)];
    els.push_back(e);
  }
  for (int e = 0; e < P.nbe; ++e) {
    if (P.be(e).lab == ilab) continue;
    BE b; b.r = rank; b.lab = P.be(e).lab;
    for (int a = 0; a < nvb; ++a) b.v[a] = key[P(P.be(e)[a])];
    addBE(b);
  }
  for (size_t q = 0; q < rI.size(); ++q) {
    const std::vector<long long> &I = rI[q];
    const std::vector<double> &X = rX[q];
    if (I.size() < 3) continue;
    const int nv = I[0], nt = I[1], nb = I[2];
    size_t p = 3;
    std::vector<PieceKey> vk(nv);
    for (int i = 0; i < nv; ++i, p += 3) {
      vk[i] = PieceKey((int)I[p], (int)I[p + 1]);
      std::array<double, 3> c = {0, 0, 0};
      for (int j = 0; j < d; ++j) c[j] = X[d*i + j];
      vdat.insert(std::make_pair(vk[i], std::make_pair(c, (int)I[p + 2])));
    }
    for (int k = 0; k < nt; ++k, p += 2 + nve) {
      E e; e.r = rFrom[q]; e.k = (int)I[p]; e.lab = (int)I[p + 1];
      for (int a = 0; a < nve; ++a) e.v[a] = vk[I[p + 2 + a]];
      els.push_back(e);
    }
    for (int e = 0; e < nb; ++e, p += 1 + nvb) {
      BE b; b.r = rFrom[q]; b.lab = (int)I[p];
      for (int a = 0; a < nvb; ++a) b.v[a] = vk[I[p + 1 + a]];
      addBE(b);
    }
  }
  std::sort(els.begin(), els.end(), [](const E &a, const E &b) { return a.r != b.r ? a.r < b.r : a.k < b.k; });
  els.erase(std::unique(els.begin(), els.end(), [](const E &a, const E &b) { return a.r == b.r && a.k == b.k; }), els.end());
  // the boundary faces of the cover without border element: label 9999
  {
    std::map<std::array<PieceKey, 3>, std::pair<int, int> > cnt;// face -> number of elements, (element, face)
    for (size_t k = 0; k < els.size(); ++k) for (int f = 0; f < nea; ++f) {
      std::array<PieceKey, 3> s = {none, none, none};
      for (int l = 0; l < nva; ++l) s[l] = els[k].v[T::nvadj[f][l]];
      std::sort(s.begin(), s.begin() + nva);
      auto it = cnt.find(s);
      if (it == cnt.end()) cnt[s] = std::make_pair(1, (int)(k*nea + f));
      else it->second.first++;
    }
    for (auto &c : cnt) {
      if (c.second.first != 1 || bes.count(c.first)) continue;
      const int k = c.second.second/nea, f = c.second.second%nea;
      BE b; b.r = size; b.lab = 9999;
      for (int l = 0; l < nva; ++l) b.v[l] = els[k].v[T::nvadj[f][l]];
      bes[c.first] = b;
    }
  }
  const int nv = vdat.size(), nt = els.size(), nbe = bes.size();
  V *vv = new V[nv];
  int i = 0;
  for (auto &v : vdat) {
    vnum[v.first] = i;
    setCoords((Rd &)vv[i], v.second.first.data());
    vv[i].lab = v.second.second;
    ++i;
  }
  T *tt = new T[nt];
  coverPart.resize(nt);
  for (int k = 0; k < nt; ++k) {
    int iv[4];
    for (int a = 0; a < nve; ++a) iv[a] = vnum[els[k].v[a]];
    tt[k].set(vv, iv, els[k].lab);
    coverPart[k] = els[k].r;
  }
  B *bb = new B[std::max(nbe, 1)];
  int e = 0;
  for (auto &b : bes) {
    int iv[3];
    for (int a = 0; a < nvb; ++a) iv[a] = vnum[b.second.v[a]];
    bb[e++].set(vv, iv, b.second.lab);
  }
  return new Mesh(nv, nt, nbe, vv, tt, bb);
}

// Instanciations explicites (miroir de registerDistributedMeshOps<MeshS/Mesh3/MeshL>)
template MeshS* gatherPiecesCover<MeshS>(const MeshS&, int, long, pcommworld, KN<int>&, const KN<long>*);
template Mesh3* gatherPiecesCover<Mesh3>(const Mesh3&, int, long, pcommworld, KN<int>&, const KN<long>*);
template MeshL* gatherPiecesCover<MeshL>(const MeshL&, int, long, pcommworld, KN<int>&, const KN<long>*);
template Mesh2* gatherPiecesCover<Mesh2>(const Mesh2&, int, long, pcommworld, KN<int>&, const KN<long>*);
template int computeGlobalPartition<MeshS>(const MeshS&, KN<int>&, const std::string&, pcommworld, bool, int);
template int computeGlobalPartition<Mesh3>(const Mesh3&, KN<int>&, const std::string&, pcommworld, bool, int);
template int computeGlobalPartition<MeshL>(const MeshL&, KN<int>&, const std::string&, pcommworld, bool, int);
template int computeGlobalPartition<Mesh2>(const Mesh2&, KN<int>&, const std::string&, pcommworld, bool, int);

template void sendMesh<MeshS>(const MeshS&, int, pcommworld);
template MeshS* recvMesh<MeshS>(int, pcommworld);
template void sendMesh<Mesh3>(const Mesh3&, int, pcommworld);
template Mesh3* recvMesh<Mesh3>(int, pcommworld);
template void sendMesh<MeshL>(const MeshL&, int, pcommworld);
template MeshL* recvMesh<MeshL>(int, pcommworld);
template void sendMesh<Mesh2>(const Mesh2&, int, pcommworld);
template Mesh2* recvMesh<Mesh2>(int, pcommworld);

#if defined(FF_DIST_HOOKS) && defined(PARALLELE)
// FreeFem++-mpi.exe: store the MPI versions of this file in the hook table of libff.dll
// (see FF_DIST_HOOKS in DistributedMesh.hpp), at static initialization, before main.
template<class Mesh> static void ffDistRegisterMesh() {
  const int m = ffDistMeshIndex<Mesh>();
  ffDistSet(FFH_computeGlobalPartition + m, &computeGlobalPartition<Mesh>);
  ffDistSet(FFH_sendMesh + m, &sendMesh<Mesh>);
  ffDistSet(FFH_recvMesh + m, &recvMesh<Mesh>);
  ffDistSet(FFH_gatherPiecesCover + m, &gatherPiecesCover<Mesh>);
}
static struct FFDistRegisterDistributeMesh {
  FFDistRegisterDistributeMesh() {
    ffDistSet(FFH_commRank, &commRank);
    ffDistSet(FFH_commSize, &commSize);
    ffDistSet(FFH_commIsNull, &commIsNull);
    ffDistSet(FFH_sameComm, &sameComm);
    ffDistSet(FFH_plotRoot, &plotRoot);
    ffDistSet(FFH_distributedError, &distributedError);
    ffDistSet(FFH_duplicateComm, &duplicateComm);
    ffDistSet(FFH_releaseComm, &releaseComm);
    ffDistSet(FFH_checkPartitionMethod, &checkPartitionMethod);
    ffDistSet(FFH_detectDistributionMode, &detectDistributionMode);
    ffDistSet(FFH_agreeOnStatus, &agreeOnStatus);
    ffDistSet(FFH_sendPartition, &sendPartition);
    ffDistSet(FFH_recvPartition, &recvPartition);
    ffDistSet(FFH_bcastInt, &bcastInt);
    ffDistSet(FFH_gatherPlotBuffers, &gatherPlotBuffers);
    ffDistSet(FFH_distributedDofNumbering, &distributedDofNumbering);
    ffDistSet(FFH_checkPartitionOfUnity, &checkPartitionOfUnity);
    ffDistSet(FFH_checkIntersectionSymmetry, &checkIntersectionSymmetry);
    ffDistSet(FFH_checkPartitionConsistency, &checkPartitionConsistency);
    ffDistSet(FFH_distributedReduce + ffDistRIndex<double>(), &distributedReduce<double>);
    ffDistSet(FFH_distributedReduce + ffDistRIndex<Complex>(), &distributedReduce<Complex>);
    ffDistSet(FFH_distributedMax, &distributedMax);
    ffDistRegisterMesh<Mesh3>();
    ffDistRegisterMesh<MeshS>();
    ffDistRegisterMesh<MeshL>();
    ffDistRegisterMesh<Mesh2>();
  }
} ffDistRegisterDistributeMesh;
#endif
