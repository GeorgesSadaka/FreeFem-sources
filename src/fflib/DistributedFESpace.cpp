#include "ff++.hpp"

// Utility functions for building distributed dof data
namespace {
template<class Mesh>
KN<long> buildInterfaceDofList(const DistributedMesh<Mesh>& D, int j, const GFESpace<Mesh>&Vhi){
    KN<int> n2oS;
    Mesh* S = buildInterfaceSubmesh(D, j, n2oS);
    if (!S) return KN<long>(0);

    const int me = D.rank;
    const int nb = D.neighborRanks[j];

    KN<int> coverToLocal(D.CoverMesh->nt, -1);
    for (int kl = 0; kl < D.localToCoverElement.n; ++kl){
        coverToLocal[D.localToCoverElement[kl]] = kl;
    }

    KN<long> out;
    {
        GFESpace<Mesh> Vs(*S, *Vhi.TFE[0]);
        KN<int> byI(Vs.NbOfDF, 0), byJ(Vs.NbOfDF, 0);
        for (int kS = 0; kS < Vs.NbOfElements; ++kS){
            const int p = D.coverPartition[n2oS[kS]];
            GFElement<Mesh> KS(&Vs, kS);
            for (int df = 0; df < KS.NbDoF(); ++df){
                const int d = KS(df);
                if (p == me) byI[d] = 1;
                else if (p == nb) byJ[d] = 1;
            }
        }
        KN<int> n2oLocal(Vs.NbOfElements);
        for (int kS = 0; kS < Vs.NbOfElements; ++kS){
            n2oLocal[kS] = coverToLocal[n2oS[kS]];
        }
        KN<long> mapS2L = restrictDOFPartial(Vs, Vhi, n2oLocal);

        int n = 0;
        for (int d = 0; d < Vs.NbOfDF; ++d) if (byI[d] && byJ[d]) ++n;
        out.resize(n);
        int c = 0;
        for (int d = 0; d < Vs.NbOfDF; ++d){
            if (byI[d] && byJ[d]) { ffassert(mapS2L[d] >= 0); out[c++] = mapS2L[d]; }
        }
    }
    S->destroy();
    return out;
}

// A dof given several times in the list of a neighbour (periodic fespace: the dof of the two periodic sides are
// the same dof of Vhi, not of the space of the intersection mesh) is kept once, at its first place; the list is
// unchanged without such a dof
static void keepFirstOccurrences(KN<long>& L, int ndof) {
    std::vector<char> seen(ndof, 0);
    long n = 0;
    for (long p = 0; p < L.n; ++p) {
        if (seen[L[p]]) continue;
        seen[L[p]] = 1;
        ++n;
    }
    if (n == L.n) return;
    KN<long> U(n);
    seen.assign(ndof, 0);
    n = 0;
    for (long p = 0; p < L.n; ++p) {
        if (seen[L[p]]) continue;
        seen[L[p]] = 1;
        U[n++] = L[p];
    }
    L.resize(n);
    L = U;
}

template<class Mesh>
KN<KN<long>> buildDofIntersection(const DistributedMesh<Mesh>& D, const GFESpace<Mesh>& Vhi){
    const int nN = D.neighborRanks.n;
    KN<KN<long>> dofI(1 + nN);
    dofI[0].resize(nN);

    for (int j = 0; j< nN; ++j) dofI[0][j] = D.neighborRanks[j];

    for (int j = 0; j < nN; ++j){
        if (D.overlap == 0) {
            dofI[1+j] = buildInterfaceDofList(D, j, Vhi);
            keepFirstOccurrences(dofI[1+j], Vhi.NbOfDF);
            continue;
        }
        KN<int> n2o;
        Mesh* WhMesh = buildIntersectionSubmesh(D, j, n2o);
        {
            GFESpace<Mesh> Wh(*WhMesh, *Vhi.TFE[0]);
            dofI[1+j] = restrictDOF(Wh, Vhi, n2o);
            keepFirstOccurrences(dofI[1+j], Vhi.NbOfDF);
        }
        WhMesh->destroy();
    }
    return dofI;
}

static KN<KN<long>> purgeEmptyIntersections(const KN<KN<long>>& raw) {
    const int nN = raw.n - 1;
    int nK = 0;
    for (int j = 0; j < nN; ++j) if (raw[1+j].n > 0) ++nK;
    KN<KN<long>> dofI(1+nK);
    dofI[0].resize(nK);
    int k = 0;
    for (int j = 0; j < nN; ++j){
        if (raw[1+j].n > 0) { 
            dofI[0][k] = raw[0][j];
            dofI[1+k] = raw[1+j];
            ++k;
        }
    }
    return dofI;
}

template<class Mesh>
KN<long> buildLoc2globDof(const DistributedMesh<Mesh>& D, const GFESpace<Mesh>& Vhi){
    ffassert(D.TrueGlobalMesh && D.localToGlobalElement.n == D.LocalMesh->nt);
    GFESpace<Mesh> Vhglob(*D.TrueGlobalMesh, *Vhi.TFE[0]);
    return restrictDOF(Vhi, Vhglob, D.localToGlobalElement);
}
}

// P1 function u (one value per vertex of the mesh of K) at the point PHat of the reference element of K
template<class Mesh>
static double p1ValueAt(const Mesh& Th, const typename Mesh::Element& K, const typename Mesh::Element::RdHat& PHat,
                        const KN<double>& u) {
    const int dHat = Mesh::Element::RdHat::d;
    double l0 = 1.0, s = 0.0;
    for (int j = 0; j < dHat; ++j) { l0 -= PHat[j]; s += PHat[j] * u[Th(K[j + 1])]; }
    return s + l0 * u[Th(K[0])];
}

template<class Mesh>
bool nodalFESpace(const GFESpace<Mesh>& Vh) {
    typedef typename Mesh::Element::RdHat RdHat;
    if (Vh.NbOfElements == 0) return true;
    InterpolationMatrix<RdHat> ipmat(Vh);
    typename GFESpace<Mesh>::FElement K = Vh[0];
    ipmat.set(K);
    KN<int> nrow(K.NbDoF());
    nrow = 0;
    for (int i = 0; i < ipmat.ncoef; ++i) {
        if (ipmat.coef[i] != 1.0) return false;
        ++nrow[ipmat.dofe[i]];
    }
    for (int l = 0; l < K.NbDoF(); ++l) if (nrow[l] != 1) return false;
    return true;
}

template<class Mesh>
KN<double> distributedPoU(const DistributedMesh<Mesh>& D, const GFESpace<Mesh>& Vh) {
    typedef typename Mesh::Element::RdHat RdHat;
    KN<double> chi = interpolatePoU(D, Vh);
    if (nodalFESpace(Vh)) return chi;
    const Mesh& Th = Vh.Th;
    const KN<double>& pou = D.partitionOfUnity;
    ffassert(pou.N() == Th.nv);
    InterpolationMatrix<RdHat> ipmat(Vh);
    KN<double> chiP(ipmat.np);
    std::vector<double> sumc, mincoef, suma, wsum;
    std::vector<char> done(Vh.NbOfDF, 0);
    for (int k = 0; k < Vh.NbOfElements; ++k) {
        typename GFESpace<Mesh>::FElement K = Vh[k];
        const int nl = K.NbDoF();
        bool todo = false;
        for (int l = 0; l < nl; ++l) if (!done[K(l)]) { todo = true; break; }
        if (!todo) continue;
        ipmat.set(K);
        for (int p = 0; p < ipmat.np; ++p) chiP[p] = p1ValueAt(Th, Th[k], ipmat.P[p], pou);
        sumc.assign(nl, 0.0); mincoef.assign(nl, 0.0); suma.assign(nl, 0.0); wsum.assign(nl, 0.0);
        for (int i = 0; i < ipmat.ncoef; ++i) {
            const int l = ipmat.dofe[i];
            const double c = ipmat.coef[i];
            sumc[l] += c; mincoef[l] = std::min(mincoef[l], c);
            suma[l] += std::abs(c); wsum[l] += std::abs(c) * chiP[ipmat.p[i]];
        }
        for (int l = 0; l < nl; ++l) {
            const int d = K(l);
            if (done[d]) continue;
            done[d] = 1;
            // a convex combination of point values keeps the interpolated value
            const bool convex = (mincoef[l] >= 0.0 && std::abs(sumc[l] - 1.0) <= 1e-10);
            if (!convex && suma[l] > 0.0) chi[d] = wsum[l] / suma[l];
        }
    }
    return chi;
}

// buildDistributedDofData() needed for the constructor
template<class Mesh>
void DGFESpace<Mesh>::buildDistributedDofData(){
    const DistributedMesh<Mesh>& D = DTh();
    const bool collective = (checkDfespace != 0) && (D.size > 1);

    KN<KN<long>> raw = buildDofIntersection(D, *this);

    if (D.overlap == 0){
        Ddof.resize(this->NbOfDF);
        Ddof = 1.0;
        for (int j = 0; j < raw.n -1; ++j){
            for (long p = 0; p < raw[1+j].n; ++p) Ddof[raw[1+j][p]] += 1.0;
        }
        for (int d = 0; d < this->NbOfDF; ++d) Ddof[d] = 1.0 / Ddof[d];
    }
    else {
        Ddof = distributedPoU(D, *this);
    }

    if (collective){ 
        const int bad = checkIntersectionSymmetry(D.comm, raw);
        if (bad >= 0){
            cerr << "fespace distribute: ddl intersection asymmetric on the rank" << raw[0][bad] << " (local " << raw[1+bad].n << ")" << endl;
        }
        if (agreeOnStatus(bad >= 0 ? 1 : 0, D.comm)){
            distributedError(D.comm, "fespace distribute: incoherent intersection map");
        }
    }
    dofIntersectionDof = purgeEmptyIntersections(raw);

    pouResidual = (D.size <= 1) ? 0.0 : -1.0;
    if (collective){
        pouResidual = checkPartitionOfUnity(D.comm, dofIntersectionDof, Ddof, this->NbOfDF);
        if (pouResidual > 1.0e-8) {
            if (D.rank == 0){
                cout << "[fespace distribute] Problem with the partition of unity: max|sum -1| = " << pouResidual << endl;
            }
        }
    }
}

template<class Mesh>
void DGFESpace<Mesh>::ensureLoc2glob() const {
    if (loc2globBuilt) return;
    const DistributedMesh<Mesh>& D = DTh();
    if (!D.TrueGlobalMesh){
        distributedError(D.comm, "Udh.loc2glob : unavailable: no global mesh in scatter mode or distribute(..., keepGlobal=false)");
    }
    loc2globDof = buildLoc2globDof(D, *this);
    loc2globBuilt = true;
}

template<class Mesh>
void DGFESpace<Mesh>::ensureNumbering() const {
    if (numberingBuilt) return;
    const DistributedMesh<Mesh>& D = DTh();
    numberingDof = distributedDofNumbering(D.comm, dofIntersectionDof, Ddof, this->NbOfDF, globalNdof);
    numberingBuilt = true;
}

// the dofs on the vertices or on the elements only (P0, P1, P1dc, [P0,P0,P0], [P1,P1], ...): a dof on an edge or a
// face (P2, RT0, ...) has no owner rule here
template<class Mesh>
void DGFESpace<Mesh>::ensureOwned() const {
    if (ownedBuilt) return;
    const DistributedMesh<Mesh>& D = DTh();
    if (!D.LocalMesh || !D.CoverMesh) ExecError("Mat A(Udh, owned=true): the distributed mesh has no local or cover mesh");
    KN<double> own, ownv;
    ownedElementsOf(D, own);
    ownedVerticesOf(D, ownv);
    const int nve = Mesh::Element::nv, itemK = Mesh::Element::nitem - 1;// the item of the element itself: the last one
    const Mesh& Th = this->Th;
    KN<double> o(this->NbOfDF);
    o = 0.;
    for (int k = 0; k < this->NbOfElements; ++k) {
        typename GFESpace<Mesh>::FElement K = (*this)[k];
        for (int i = 0; i < K.NbDoF(); ++i) {
            const int w = K.DFOnWhat(i);
            double v;
            if (w < nve) v = ownv[Th(k, w)];
            else if (w == itemK) v = own[k];
            else ExecError("Mat A(Udh, owned=true): only the dofs on the vertices or on the elements (P0, P1, ...)");
            const int d = K(i);
            o[d] = std::max(o[d], v);
        }
    }
    ownedDof.resize(o.N());
    ownedDof = o;
    ownedBuilt = true;
}

// constructor & destructor
template<class Mesh>
DGFESpace<Mesh>::DGFESpace(const DistributedMesh<Mesh>& D, const GTypeOfFE<Mesh>& tfe, int nbequibe, int* equibe)
    : GFESpace<Mesh>(*D.LocalMesh, tfe, nbequibe, equibe), dmesh(D) {
    buildDistributedDofData();
}

template<class Mesh>
DGFESpace<Mesh>::~DGFESpace() {
    if (exchangeHandle) g_distributedBackend->destroyExchangeHandle(exchangeHandle);
}

// dist() and factory functions to make the connection to lgfem.hpp
template<class Mesh>
const DGFESpace<Mesh>& dist(const GFESpace<Mesh>& Vh) {
    return static_cast<const DGFESpace<Mesh>&>(Vh);
}

template<class Mesh>
GFESpace<Mesh>* newDistributedFESpace(const DistributedMesh<Mesh>& DTh, const GTypeOfFE<Mesh>& tfe, int nbequibe, int* equibe) {
    return new DGFESpace<Mesh>(DTh, tfe, nbequibe, equibe);
}

// Instanciations
template class DGFESpace<Mesh3>;
template const DGFESpace<Mesh3>& dist(const GFESpace<Mesh3>& Vh);
template GFESpace<Mesh3>* newDistributedFESpace(const DistributedMesh<Mesh3>& DTh, const GTypeOfFE<Mesh3>& tfe, int nbequibe, int* equibe);

template class DGFESpace<MeshS>;
template const DGFESpace<MeshS>& dist(const GFESpace<MeshS>& Vh);
template GFESpace<MeshS>* newDistributedFESpace(const DistributedMesh<MeshS>& DTh, const GTypeOfFE<MeshS>& tfe, int nbequibe, int* equibe);

template class DGFESpace<MeshL>;
template const DGFESpace<MeshL>& dist(const GFESpace<MeshL>& Vh);
template GFESpace<MeshL>* newDistributedFESpace(const DistributedMesh<MeshL>& DTh, const GTypeOfFE<MeshL>& tfe, int nbequibe, int* equibe);

// 2D mesh
template class DGFESpace<Mesh2>;
template const DGFESpace<Mesh2>& dist(const GFESpace<Mesh2>& Vh);
template GFESpace<Mesh2>* newDistributedFESpace(const DistributedMesh<Mesh2>& DTh, const GTypeOfFE<Mesh2>& tfe, int nbequibe, int* equibe);

template KN<double> distributedPoU<Mesh3>(const DistributedMesh<Mesh3>&, const GFESpace<Mesh3>&);
template bool nodalFESpace<Mesh3>(const GFESpace<Mesh3>&);
template KN<double> distributedPoU<MeshS>(const DistributedMesh<MeshS>&, const GFESpace<MeshS>&);
template bool nodalFESpace<MeshS>(const GFESpace<MeshS>&);
template KN<double> distributedPoU<MeshL>(const DistributedMesh<MeshL>&, const GFESpace<MeshL>&);
template bool nodalFESpace<MeshL>(const GFESpace<MeshL>&);
template KN<double> distributedPoU<Mesh2>(const DistributedMesh<Mesh2>&, const GFESpace<Mesh2>&);
template bool nodalFESpace<Mesh2>(const GFESpace<Mesh2>&);
