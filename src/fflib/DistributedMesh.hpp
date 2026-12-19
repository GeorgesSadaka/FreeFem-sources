#pragma once

#include <vector>
#include <algorithm>
#include <functional>
#include "RNM.hpp"
#include <string>
#ifndef FF_PCOMMWORLD_TYPEDEF
#define FF_PCOMMWORLD_TYPEDEF
typedef void* pcommworld;
#endif

int commRank(pcommworld c);
int commSize(pcommworld c);
bool commIsNull(pcommworld c);
bool sameComm(pcommworld a, pcommworld b);
pcommworld duplicateComm(pcommworld c);
void releaseComm(pcommworld c);
void distributedError(pcommworld comm, const char* msg);   // ExecError collective sur comm
void localError(const char* msg); // ExecError local sur ce rang seul

enum DistributionMode {DM_SCATTER = 0, DM_REPLICATED = 1 };
enum TransferPath { XFER_GENERAL = 0, XFER_SINGLE_RANK = 1, XFER_LOCAL = 2 };
// Value given by the transfers between distributed fespaces to a destination interpolation point found in no source
// element (option outside= of transferPlan / interpolateD, default set by transferOutside): zero, or the value of the
// source function at the closest point of the closest source element over all the processes (as the sequential
// Vh v = u on mesh3, meshS, meshL; the sequential 2D Find does not always give the closest point)
enum TransferOutside { XOUT_ZERO = 0, XOUT_NEAREST = 1 };

template <class Mesh>
class DistributedMesh : public RefCounter {
public: 
  Mesh * LocalMesh;
  Mesh* BorderMesh;
  const Mesh* CoverMesh = nullptr; // referent for truncated LocalMesh
  const Mesh* TrueGlobalMesh = nullptr; // true global mesh; null in scatter mode

  int overlap;
  int interfaceLabel;

  KN<int> neighborRanks;
  KN<double> partitionOfUnity;
  KN<int> localToCoverElement; // n2o : LocalMesh -> CoverMesh
  KN<int> localToGlobalElement; // n2o (LocalMesh -> Th)
  KN<int> coverPartition; // parititon restreinte à CoverMesh

  pcommworld comm = nullptr;
  int rank = 0, size = 1;

  // Distributed plot (mode global) : construits au premier plot, LocalMesh ne changeant pas
  mutable bool plotOwnedBuilt = false;
  mutable KN<int> plotOwnedElements;        // elements locaux possedes, dans l'ordre du morceau
  mutable std::vector<char> plotOwnedMesh;  // maillage brut du morceau : nv nt nbe | xyz | vlab | tv | tlab | bv | blab

  // distribute(..., periodic=): the periodic class of each vertex of CoverMesh (the same number for the copies of a
  // vertex on the periodic borders, the vertex itself elsewhere); empty without periodic=. At the end of the class:
  // the plugins built before keep the place of the other members
  KN<int> coverVertexClass;
  KN<long> periodicLabels;// the labels of the periodic borders


  void adoptComm(pcommworld c) {
    ffassert(!comm);
    comm = c; rank = commRank(c); size = commSize(c);
  }
  
  DistributedMesh() : LocalMesh(nullptr), BorderMesh(nullptr), overlap(0), interfaceLabel(10),
  neighborRanks(), partitionOfUnity(), coverPartition() {}
//  DistributedMesh(Mesh * locmesh) : LocalMesh(locmesh) {}
  void setReferenceMeshes(const Mesh* cover, const Mesh* global){
    if (cover) cover->increment();
    if (global) global->increment();
    if (CoverMesh) CoverMesh->destroy();
    if (TrueGlobalMesh) TrueGlobalMesh->destroy();
    CoverMesh = cover;
    TrueGlobalMesh = global;
  }
  ~DistributedMesh() {
    if (LocalMesh) LocalMesh->destroy();
    if (BorderMesh) BorderMesh->destroy();
    if (CoverMesh) CoverMesh->destroy();
    if (TrueGlobalMesh) TrueGlobalMesh->destroy();
    releaseComm(comm);
  }

private:
  DistributedMesh(const DistributedMesh &); // pas de construction par copie
   void operator=(const DistributedMesh &);// pas affectation par copy
};

struct FragInj {
    int      nd = 0;   // fragVh.NbOfDF : longueur du vecteur a emettre
    KN<int> src;      // src[d] = DDL source local du DDL d du fragment, -1 si aucun (longueur nd)
};

// Operateur de transfert : CSR en ordre de completion des lignes.
// Bloc s = ligne destination rowId[s], coefficients [start[s], start[s+1]).
// Colonnes = DDL des fragments concatenes (colOffset[j] + c).
struct TransferOp {
    int nrow = 0, ncol = 0;
    std::vector<int>    rowId;   // ligne destination du bloc s
    std::vector<int>    start;   // rowId.size()+1 debuts de bloc
    std::vector<int>    col;     // colonne concatenee
    std::vector<double> val;
};

template<class Mesh>
struct TransferPlan : public RefCounter {
    const DistributedMesh<Mesh>* Dsrc  = nullptr;  
    const DistributedMesh<Mesh>* Ddst  = nullptr;
    int        nSrcDof = 0, nDstDof = 0;
    int        path = XFER_GENERAL;
    pcommworld comm = nullptr;

    // emission 
    KN<int> sendToRanks;
    std::vector<FragInj> inj;

    // reception
    KN<int> recvFromRanks;
    TransferOp       op;
    std::vector<int> ndFrag;      // nb de DDL du fragment j
    std::vector<int> colOffset;   // nR+1 : debut des colonnes du fragment j dans op   

    KN<double> chi;
    KN<double> cover;

    // outside = "nearest" (path != XFER_LOCAL): the destination points found in no source fragment take the value
    // of the source function at the closest point of the closest owned source element over all the processes
    int  outside = XOUT_ZERO;
    bool hasExtrap = false;          // the replay exchanges the extrapolated values (same on all the processes)
    long nExtrap = 0;                // local number of extrapolated points
    // source side: xEval[i] gives the values asked by rank xSendTo[i] (rows: point * N + component, columns: local
    // source dof)
    KN<int> xSendTo;
    std::vector<TransferOp> xEval;
    // destination side: the values of rank xRecvFrom[j] are [xOffset[j], xOffset[j+1]) of the concatenated values;
    // xop: rows = destination dof, columns = concatenated values (interpolation coefficients)
    KN<int> xRecvFrom;
    std::vector<int> xOffset;
    TransferOp xop;

    TransferPlan() {};
    ~TransferPlan() {
        if (Dsrc) Dsrc->destroy();
        if (Ddst) Ddst->destroy();
    }
private:
    TransferPlan(const TransferPlan&);
    void operator=(const TransferPlan&);
};

struct OwnedComm {
  pcommworld c;
  explicit OwnedComm(pcommworld x) : c(x) {}
  ~OwnedComm() { releaseComm(c); }
  pcommworld release() { pcommworld r = c; c = nullptr; return r; }
private:
  OwnedComm(const OwnedComm&); void operator=(const OwnedComm&);
};

// The owned elements and vertices of the local mesh of a distributed mesh (DTh.owned, DTh.ownedvertices, the remaps of
// the plugin adaptmesh_ddm): own[k] = 1 on the elements of this process (its partition), 0 on the overlap; ownv[i] = 1
// on the vertices owned by this process: the lowest process of the elements around the vertex (in the cover mesh,
// which holds all the elements around the vertices of the elements of this process; a local element and its cover
// element matched vertex by vertex through the coordinates, a truncation can reorient an element): the same choice on
// all the processes, each vertex owned once (overlap >= 1). No communication.
template<class Mesh>
inline void ownedElementsOf(const DistributedMesh<Mesh> &D, KN<double> &own) {
  const Mesh &Th = *D.LocalMesh;
  own.resize(Th.nt);
  for (int k = 0; k < Th.nt; ++k) own[k] = D.coverPartition[D.localToCoverElement[k]] == D.rank ? 1. : 0.;
}
template<class Mesh>
inline void ownedVerticesOf(const DistributedMesh<Mesh> &D, KN<double> &ownv) {
  typedef typename Mesh::Rd Rd;
  const Mesh &Th = *D.LocalMesh, &Tc = *D.CoverMesh;
  const int nve = Mesh::Element::nv;
  KN<int> minRank(Tc.nv);
  minRank = 2147483647;
  for (int kc = 0; kc < Tc.nt; ++kc)
    for (int a = 0; a < nve; ++a) minRank[Tc(kc, a)] = std::min(minRank[Tc(kc, a)], D.coverPartition[kc]);
  if (D.coverVertexClass.N() == Tc.nv) {// periodic: the copies of a vertex have the same owner
    const KN<int> &cls = D.coverVertexClass;
    std::vector<std::pair<int, int>> cm(Tc.nv);
    for (int v = 0; v < Tc.nv; ++v) cm[v] = std::make_pair(cls[v], v);
    std::sort(cm.begin(), cm.end());
    for (size_t i = 0, j; i < cm.size(); i = j) {
      int m = 2147483647;
      for (j = i; j < cm.size() && cm[j].first == cm[i].first; ++j) m = std::min(m, minRank[cm[j].second]);
      for (size_t l = i; l < j; ++l) minRank[cm[l].second] = m;
    }
  }
  ownv.resize(Th.nv);
  ownv = 0.;
  for (int k = 0; k < Th.nt; ++k) {
    const int kc = D.localToCoverElement[k];
    for (int a = 0; a < nve; ++a) {
      int bmin = 0;
      double dmin = 1e300;
      for (int b = 0; b < nve; ++b) {
        const double dd = ((Rd)Th[k][a] - (Rd)Tc[kc][b]).norme2( );
        if (dd < dmin) { dmin = dd; bmin = b; }
      }
      ownv[Th(k, a)] = minRank[Tc(kc, bmin)] == D.rank ? 1. : 0.;
    }
  }
}

// Helpers géométriques (liens géométrie (msh3.cpp) - FESpace (lgmat.cpp))
// the elements of Th kept by the process rank (its overlap; periodic: cls the periodic classes of the vertices of Th,
// periodicLabels the labels of the periodic borders, empty without periodic=)
template<class Mesh>
KN<int> keptElements(const Mesh& Th, const KN<int>& coverPartition, long sizeoverlaps, int rank, const KN<int>& cls,
                     const KN<long>& periodicLabels);

// Sous maillage d'intersections
template<class Mesh>
Mesh* buildIntersectionSubmesh(const DistributedMesh<Mesh>& D, int j, KN<int>& n2o);

template<class Mesh>
Mesh* buildInterfaceSubmesh(const DistributedMesh<Mesh>& D, int j, KN<int>& n2o);

Mesh3 *truncmesh(const Mesh3 &Th, const long &kksplit, int *split, bool kk, const int newbelabel, double precis_mesh, long orientation, bool cleanmesh, bool removeduplicate);
MeshS *truncmesh(const MeshS &Th, const long &kksplit, int *split, bool WithMortar, const int newbelabel, double precis_mesh, long orientation, bool cleanmesh, bool removeduplicate);
MeshL *truncmesh(const MeshL &Th, const long &kksplit, int *split, bool WithMortar, const int newbelabel, double precis_mesh, long orientation, bool cleanmesh, bool removeduplicate);
// 2D mesh (lgmesh2tools.cpp): kksplit = 1 only
Mesh2 *truncmesh(const Mesh2 &Th, const long &kksplit, int *split, bool WithMortar, const int newbelabel, double precis_mesh, long orientation, bool cleanmesh, bool removeduplicate);

template<class Mesh>
KN<int> n2oFromSplit(const Mesh& parent, const Mesh& sub, const KN<int>& splitMask);

template<class Mesh>
KN<double> interpolatePoU(const DistributedMesh<Mesh>& DTh, const GFESpace<Mesh>& Uh_target);
// Partition of unity on the dof of Vh (a fespace on DTh.LocalMesh): interpolatePoU for the dof whose interpolation
// is a convex combination of point values (Lagrange-like dof: nonnegative coefficients of sum 1, kept unchanged);
// for the other dof (moments of H(div) / H(curl) elements: fluxes, circulations, derivatives) the mean of the P1
// partition of unity at the interpolation points of the dof, weighted by |coefficient| (DistributedFESpace.cpp)
template<class Mesh>
KN<double> distributedPoU(const DistributedMesh<Mesh>& DTh, const GFESpace<Mesh>& Vh);

// true if every dof of Vh is a point value (one interpolation coefficient, equal to 1): the interpolation of a
// source whose basis functions sum to 1 is then normalized by the interpolation of the weights (transferPlan)
template<class Mesh>
bool nodalFESpace(const GFESpace<Mesh>& Vh);

template<class Mesh>
KN<long> restrictDOFPartial(const GFESpace<Mesh>& Wh, const GFESpace<Mesh>& Vhi, const KN<int>& n2o);

template<class Mesh>
KN<long> restrictDOF(const GFESpace<Mesh>& Wh, const GFESpace<Mesh>& Vhi, const KN<int>& n2o);

template<class Mesh>
void registerTransferInterpolateOps();

template<class Mesh, class R>
Expression newAssignFEDistributed(Expression dst, Expression src);

// c = c (transferInterpolate.cpp): a distributed FE function on the previous mesh of its Dmesh variable transferred to
// the current one, nothing if it is up to date. Collective.
template<class R, class v_fes> class FEbase;
template<class Mesh> class v_dfes;
template<class Mesh, class R>
void refreshFEDistributed(FEbase<R, v_dfes<Mesh>>* fe);

// Local block of the interpolation matrix from srcVh to dstVh (two distributed fespaces on the same communicator),
// as built by transferPlan + interpolateMat: rows = the local dof of dstVh, columns = colGlobal.n local columns,
// colGlobal[c] = the global number (in srcNumbering) of column c; srcNumbering = the global numbering of the
// local dof of srcVh (GlobalNumbering of Mat(srcVh)); outside: "zero", "nearest" or nullptr (the default set by
// transferOutside). Collective. The caller deletes the matrix.
// Used by the PETSc plugin (Mat P = interpolateD(Uh, Vh, outside=)). HashMatrix<int, double> is MatriceMorse<double>.
template<class TypeIndex, class TypeScalaire> class HashMatrix;
template<class Mesh>
HashMatrix<int, double>* interpolationMatrixD(const GFESpace<Mesh>& srcVh, const GFESpace<Mesh>& dstVh,
                                           const KN<long>& srcNumbering, KN<long>& colGlobal,
                                           const char* outside = nullptr);

// Partition globale
// the core of distribute (msh3.cpp): pTh on all the processes of commIn or on its process 0 only (scatter, nullptr
// elsewhere), puserpart the partition of the elements (nullptr: method), commIn adopted; used by parmmgs on a DmeshS
template <class Mesh>
// periodicClass, periodicLabels (distribute(..., periodic=)): the periodic classes of the vertices of pTh (where it is
// given) and the labels of the periodic borders (on all the processes)
DistributedMesh<Mesh>* buildDistributedMesh(const Mesh *pTh, const KN_<long> *puserpart, pcommworld commIn,
                                            std::string method, long sizeoverlaps, bool keepGlobal, long nWorkers,
                                            double precis_mesh, long orientation, bool cleanmesh, bool removeduplicate,
                                            const KN<int> *periodicClass = nullptr,
                                            const KN<long> *periodicLabels = nullptr);
// distribute(Th, pieces=true) and the adaptation of a distributed mesh (distributeMesh.cpp): the cover of this process
// built from the pieces of the processes (piece: its own elements, no overlap; ilab: the label of its border elements
// on the interfaces), no global mesh: the neighbours exchange the elements at most depth layers from their interfaces;
// coverPart: the process of each element. Collective. The caller destroys the mesh.
template<class Mesh>
Mesh* gatherPiecesCover(const Mesh& piece, int ilab, long depth, pcommworld comm, KN<int>& coverPart,
                        const KN<long>* periodicLabels = nullptr);
// the distributed mesh from the pieces of the processes (msh3.cpp), commIn adopted
template <class Mesh>
DistributedMesh<Mesh>* buildDistributedMeshFromPieces(const Mesh *piece, int ilab, pcommworld commIn, long sizeoverlaps,
                                                      double precis_mesh, long orientation, bool cleanmesh,
                                                      bool removeduplicate);
// the same for a periodic distributed mesh (distribute(..., pieces=true, periodic=), adaptmeshddm(DTh, ...) on a periodic
// DTh): periodicLabels the labels of the periodic borders, classesOf(G, cls) the periodic classes of the vertices of
// the cover G (its periodic sides may be incomplete: periodicVertexClassesGeom)
template <class Mesh>
DistributedMesh<Mesh>* buildDistributedMeshFromPiecesPeriodic(const Mesh *piece, int ilab, pcommworld commIn,
                                                              long sizeoverlaps, double precis_mesh, long orientation,
                                                              bool cleanmesh, bool removeduplicate,
                                                              const KN<long>& periodicLabels,
                                                              const std::function<void(const Mesh&, KN<int>&)>& classesOf);
template<class Mesh>
int computeGlobalPartition(const Mesh& Th, KN<int>& part, const std::string& method, pcommworld comm = nullptr, bool broadcast = true, int nWorkers = 0);

int detectDistributionMode(int localNt, pcommworld comm);

int agreeOnStatus(int local, pcommworld comm);
// Collective error codes
enum DistributeStatus {
  DIST_OK = 0,
  DIST_PART_SIZE = 1, // partition[] does not have Th.nt values
  DIST_PART_RANGE = 2, // partition[k] outside [0, mpisize[
  DIST_PART_EMPTY = 3, // At least one rank without element
  DIST_NT_TOO_SMALL = 4, // mpisize >= Th.nt
  DIST_PART_FAILED = 5, // partitioner return error
  DIST_METHOD_BAD = 6, // unknown partmethod
  DIST_SCOTCH_NA = 7, // build without scotch
  DIST_PARMETIS_NA = 8, // build without parmetis
  DIST_PARMETIS_SCAT = 9, // parmetis incompatible with scatter mode
  DIST_ARG_METHOD = 10, // partmethod different between ranks
  DIST_ARG_OVERLAP = 11, // overlap differs between ranks
  DIST_ARG_KEEPGLOBAL = 12, // keepGlobal differs between ranks
  DIST_ARG_SCATTER = 13, // scatter does not agree with detected mode
  DIST_ARG_PARTWORKERS = 14, // partworkers differs between ranks
  DIST_METIS_NA = 15 // build without metis
};
const char* distributeStatusMessage(int status);
// 0 if method known and available in build
int checkPartitionMethod(const std::string& method);
// 0 if part is usable
int checkPartitionUsable(const KN<int>& part, int nt, int nparts, bool allowEmpty = false);

template<class Mesh>
void sendMesh(const Mesh& Th, int dest, pcommworld comm);

template<class Mesh>
Mesh* recvMesh(int src, pcommworld comm);

void sendPartition(const KN<int>& part, int dest, pcommworld comm);

KN<int> recvPartition(int n, int src, pcommworld comm);

KN<long> distributedDofNumbering(pcommworld comm, const KN<KN<long>>& dofI, const KN<double>& Ddof, int nLocDof, long& globalNdof);

double checkPartitionOfUnity(pcommworld comm, const KN<KN<long>>& dofI, const KN<double>& Ddof, int nLocDof);

int checkIntersectionSymmetry(pcommworld comm, const KN<KN<long>>& dofI);

// 0 if user partition equal on all ranks, 1 else
int checkPartitionConsistency(pcommworld comm, const KN<int>& part);

template<class R>
R distributedReduce(pcommworld comm, R local);
// the max over the processes of comm (the min: -distributedMax(comm, -x)). Collective.
double distributedMax(pcommworld comm, double local);

// Distributed plot
// Rang dans comm du rang 0 du monde (seul a afficher), -1 s'il n'est pas dans comm. Local.
int plotRoot(pcommworld comm);
// Diffuse v depuis root sur comm. Collectif.
int bcastInt(int v, int root, pcommworld comm);
// Rassemble sur root le tampon de chaque rang : all[r] sur root, vide ailleurs. Collectif.
void gatherPlotBuffers(const std::vector<char>& mine, int root, pcommworld comm,
                       std::vector<std::vector<char>>& all);

// Hooks of the distributed layer (Windows)
// On Windows every executable shares one libff.dll, compiled without PARALLELE: its copies of
// distributeMesh.cpp and transferInterpolate.cpp are the sequential ones. FreeFem++-mpi.exe links its
// own PARALLELE copies (as on Unix) and, at static initialization, stores their addresses in a table of
// libff.dll (ffDistSetHook, defined in global.cpp); the sequential entry points below forward to them
// (FF_DIST_FORWARD), so the calls made inside libff.dll and by the plugins reach the MPI versions.
// Without registration (FreeFem++.exe, FreeFem++-nw.exe, bamg.exe...) the sequential code runs.
// On the other systems FF_DIST_HOOKS is not defined and nothing changes.
#if defined(_WIN32) && !defined(FF_DIST_HOOKS)
#define FF_DIST_HOOKS
#endif

#ifdef FF_DIST_HOOKS
#include <type_traits>
#define FF_DIST_HOOKS_MAX 64   // size of the table in global.cpp
enum FFDistHookId {
  FFH_commRank, FFH_commSize, FFH_commIsNull, FFH_sameComm, FFH_plotRoot, FFH_distributedError,
  FFH_duplicateComm, FFH_releaseComm, FFH_checkPartitionMethod, FFH_detectDistributionMode,
  FFH_agreeOnStatus, FFH_sendPartition, FFH_recvPartition, FFH_bcastInt, FFH_gatherPlotBuffers,
  FFH_distributedDofNumbering, FFH_checkPartitionOfUnity, FFH_checkIntersectionSymmetry,
  FFH_checkPartitionConsistency,
  FFH_distributedReduce,                                              // + ffDistRIndex<R>()
  FFH_computeGlobalPartition = FFH_distributedReduce + 2,             // + ffDistMeshIndex<Mesh>()
  FFH_sendMesh = FFH_computeGlobalPartition + 4,                      // + ffDistMeshIndex<Mesh>()
  FFH_recvMesh = FFH_sendMesh + 4,                                    // + ffDistMeshIndex<Mesh>()
  FFH_registerTransferInterpolateOps = FFH_recvMesh + 4,              // + ffDistMeshIndex<Mesh>()
  FFH_newAssignFEDistributed = FFH_registerTransferInterpolateOps + 4, // + 2*ffDistMeshIndex<Mesh>() + ffDistRIndex<R>()
  FFH_interpolationMatrixD = FFH_newAssignFEDistributed + 8,          // + ffDistMeshIndex<Mesh>()
  FFH_gatherPiecesCover = FFH_interpolationMatrixD + 4,              // + ffDistMeshIndex<Mesh>()
  FFH_refreshFEDistributed = FFH_gatherPiecesCover + 4,              // + 2*ffDistMeshIndex<Mesh>() + ffDistRIndex<R>()
  FFH_distributedMax = FFH_refreshFEDistributed + 8,
  FFH_N = FFH_distributedMax + 1
};
static_assert(FFH_N <= FF_DIST_HOOKS_MAX, "FF_DIST_HOOKS_MAX too small");

template<class Mesh> constexpr int ffDistMeshIndex() {
  return std::is_same<Mesh, Mesh3>::value ? 0 : std::is_same<Mesh, MeshS>::value ? 1
       : std::is_same<Mesh, MeshL>::value ? 2 : 3;
}
template<class R> constexpr int ffDistRIndex() { return std::is_same<R, double>::value ? 0 : 1; }

typedef void (*FFDistFn)();
void ffDistSetHook(int id, FFDistFn f);   // global.cpp
FFDistFn ffDistGetHook(int id);           // global.cpp
template<class F> inline void ffDistSet(int id, F f) { ffDistSetHook(id, reinterpret_cast<FFDistFn>(f)); }
template<class F> inline F ffDistGet(int id) { return reinterpret_cast<F>(ffDistGetHook(id)); }
#endif

// First statement of a sequential entry point: call the registered MPI version if there is one.
#if defined(FF_DIST_HOOKS) && !defined(PARALLELE)
#define FF_DIST_FORWARD_T(id, F, ...) \
  do { if (F ffdist_h_ = ffDistGet<F>(id)) return ffdist_h_(__VA_ARGS__); } while (0)
#else
#define FF_DIST_FORWARD_T(id, F, ...) do {} while (0)
#endif
#define FF_DIST_FORWARD(id, fn, ...) FF_DIST_FORWARD_T(id, decltype(&fn), __VA_ARGS__)
