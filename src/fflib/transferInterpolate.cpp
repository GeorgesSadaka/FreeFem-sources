#include "ff++.hpp"
#include "AFunction_ext.hpp"
#include "compositeFESpace.hpp"
#include <cstdint>
#ifdef PARALLELE
#include <mpi.h>
static inline MPI_Comm ffComm(pcommworld c) { return c ? *(MPI_Comm*)c : MPI_COMM_WORLD; }
#endif

static const int TAG_XFER_HDR = 3000;
static const int TAG_XFER_BODY = 3001;
static const int TAG_XFER_DOF = 3002;
static const int TAG_XFER_OCC = 3003;

static const double COVER_EMPTY_TOL = 1e-12;
static const double COVER_ONE_TOL = 1e-9;
static double transferTolN = 0.0;
static double transferTolT = 0.0;
static const int OCC_G = 32; // cellules par axe de la carte d'occupation
static long transferOccupancy = 1; // 0 ; filtre historique (barycentre), pour comparer

// outside = "nearest": the tags of the exchanges of the extrapolation (one per phase)
static const int TAG_XFER_XPTS = 3004;    // points sent to the candidate ranks
static const int TAG_XFER_XDIST = 3005;   // their distances to the closest owned element
static const int TAG_XFER_XWIN = 3006;    // the rank chosen for each point
static const int TAG_XFER_XVAL = 3007;    // the extrapolated values (replay)
static const int TAG_XFER_XMCNT = 3008;   // matrix: number of coefficients of each extrapolated value
static const int TAG_XFER_XMENT = 3009;   // matrix: the coefficients (global column, value)

// default of the option outside= of the transfers (set by transferOutside("zero" | "nearest"))
static long transferOutsideMode = XOUT_ZERO;

static int parseTransferOutside(const std::string& v) {
    if (v == "zero") return XOUT_ZERO;
    if (v == "nearest") return XOUT_NEAREST;
    ExecError("outside = \"" + v + "\": unknown value (accepted values: \"zero\", \"nearest\")");
    return XOUT_ZERO;
}
static const char* transferOutsideName(long m) { return m == XOUT_NEAREST ? "nearest" : "zero"; }

template<class Mesh>
double localMaxEdgeLength(const Mesh& Th) {
    double hmax = 0;
    for (int k = 0; k < Th.nt; ++k) {
        for (int i = 0; i < Mesh::Element::nv; ++i) {
            for (int j = i+1; j < Mesh::Element::nv; ++j) {
                hmax = std::max(hmax, (Th[k][i] - Th[k][j]).norme());
            }
        }
    }
    return hmax;
}

struct BBox { double pmin[3], pmax[3]; bool empty;};

template<class Mesh>
static BBox rawBoxOf(const Mesh& Th) {
    typename Mesh::Rd pmin, pmax;
    Th.BoundingBox(pmin, pmax);
    BBox b = {};
    b.empty = (Th.nt == 0);
    for (int d=0; d<3; ++d){
        b.pmin[d] = (d < Mesh::Rd::d) ? pmin[d] : 0.0;
        b.pmax[d] = (d<Mesh::Rd::d) ? pmax[d] : 0.0;
    }
    return b;
}

static void inflate(BBox& b, double h) {
    if (b.empty) return;
    for (int d=0; d<3; ++d) {
        b.pmin[d] -= h;
        b.pmax[d] += h;
    }
}

static bool bboxOverlap(const BBox& a, const BBox& b) {
    if (a.empty || b.empty) return false;
    for (int d = 0; d < 3; ++d) {
        if (a.pmax[d] < b.pmin[d] || b.pmax[d] < a.pmin[d]) return false;
    }
    return true;
}

template<class Rd>
static bool pointInBox(const BBox& b, const Rd& p) {
    if (b.empty) return false;
    for (int d = 0; d<Rd::d; ++d) {
        if (p[d] < b.pmin[d] || p[d] > b.pmax[d]) return false;
    }
    return true;
}

static bool boxContains(const BBox& outer, const BBox& inner) {
    if (outer.empty) return false;
    if (inner.empty) return true;
    
    for (int d = 0; d < 3; ++d) {
        if (inner.pmin[d] < outer.pmin[d] || inner.pmax[d] > outer.pmax[d]) return false;
    }
    return true;
}

template<class E>
static void elementBox(const E& K, double lo[3], double hi[3]) {
    for (int d = 0; d < 3; ++d) { lo[d] = 1e300; hi[d] = -1e300; }
    for (int i = 0; i < E::nv; ++i)
        for (int d = 0; d < 3; ++d) {
            const double c = (d < E::Rd::d) ? K[i][d] : 0.0;
            lo[d] = std::min(lo[d], c); hi[d] = std::max(hi[d], c);
        }
}

// Carte d'occupation d'un rang destination : OCC_G^3 bits dans SA boite (allDst[r]).
// Construite a l'identique par l'emetteur et le destinataire (meme boite, meme formule).
struct OccGrid {
    double org[3] = {0,0,0}, top[3] = {0,0,0}, inv[3] = {0,0,0};
    int    n[3]   = {1,1,1};
    std::vector<uint64_t> bits;

    void init(const BBox& frame, int G) {
        for (int d = 0; d < 3; ++d) {
            org[d] = frame.pmin[d]; top[d] = frame.pmax[d];
            const double ext = top[d] - org[d];
            if (!frame.empty && ext > 0) { n[d] = G; inv[d] = G / ext; }
            else                         { n[d] = 1; inv[d] = 0.0; }
        }
        bits.assign(((size_t)n[0]*n[1]*n[2] + 63) / 64, 0);
    }
    // plage de cellules couverte par [lo,hi] ; false si la boite ne rencontre pas le repere
    bool range(const double lo[3], const double hi[3], int a[3], int b[3]) const {
        for (int d = 0; d < 3; ++d) {
            if (hi[d] < org[d] || lo[d] > top[d]) return false;
            // marge d'arrondi de 1e-9 cellule des deux cotes : marquage et test l'appliquent tous deux
            a[d] = (int)std::floor((lo[d] - org[d]) * inv[d] - 1e-9);
            b[d] = (int)std::floor((hi[d] - org[d]) * inv[d] + 1e-9);
            a[d] = std::max(a[d], 0); b[d] = std::min(b[d], n[d] - 1);
            if (b[d] < a[d]) b[d] = a[d];
        }
        return true;
    }
    size_t cell(int x, int y, int z) const { return (size_t)x + n[0]*((size_t)y + n[1]*(size_t)z); }
    void mark(const double lo[3], const double hi[3]) {
        int a[3], b[3];
        if (!range(lo, hi, a, b)) return;
        for (int z = a[2]; z <= b[2]; ++z) for (int y = a[1]; y <= b[1]; ++y) for (int x = a[0]; x <= b[0]; ++x) {
            const size_t c = cell(x, y, z); bits[c >> 6] |= (uint64_t)1 << (c & 63);
        }
    }
    bool touches(const double lo[3], const double hi[3]) const {
        int a[3], b[3];
        if (!range(lo, hi, a, b)) return false;
        for (int z = a[2]; z <= b[2]; ++z) for (int y = a[1]; y <= b[1]; ++y) for (int x = a[0]; x <= b[0]; ++x) {
            const size_t c = cell(x, y, z); if (bits[c >> 6] >> (c & 63) & 1) return true;
        }
        return false;
    }
};

// ---------------------------------------------------------------------------------------------------------------
// outside = "nearest": the closest point of a source element (as the sequential Find of a point outside a mesh3,
// meshS or meshL, which gives the projection of the point on the closest boundary element: EF23::Find, MeshS::Find,
// MeshL::Find with GenericDataFindBoundary::Find; Mesh2::Find ends a walk on the boundary and may give a farther
// boundary point)
// ---------------------------------------------------------------------------------------------------------------
static inline R3 asR3(const R2& p) { return R3(p.x, p.y, 0.); }
static inline R3 asR3(const R3& p) { return p; }
static inline void setHat(R1& p, const double* l) { p = R1(l[0]); }
static inline void setHat(R2& p, const double* l) { p = R2(l[0], l[1]); }
static inline void setHat(R3& p, const double* l) { p = R3(l[0], l[1], l[2]); }

// squared distance from P to the segment [A, B]; l: barycentric coordinates of the closest point
static double closestOnSegment(const R3& A, const R3& B, const R3& P, double* l) {
    const R3 AB(A, B), AP(A, P);
    const double ab2 = (AB, AB);
    double t = ab2 > 0 ? (AP, AB) / ab2 : 0.0;
    t = std::min(1.0, std::max(0.0, t));
    l[0] = 1.0 - t; l[1] = t;
    return R3(A + AB*t, P).norme2();
}

// squared distance from P to the triangle ABC (in R^3, or in the plane z = 0); l: barycentric coordinates of the
// closest point (C. Ericson, Real-Time Collision Detection, 5.1.5: Voronoi regions of the vertices, edges, face)
static double closestOnTriangle(const R3& A, const R3& B, const R3& C, const R3& P, double* l) {
    const R3 AB(A, B), AC(A, C), AP(A, P);
    const double d1 = (AB, AP), d2 = (AC, AP);
    if (d1 <= 0 && d2 <= 0) { l[0] = 1; l[1] = l[2] = 0; return AP.norme2(); }
    const R3 BP(B, P);
    const double d3 = (AB, BP), d4 = (AC, BP);
    if (d3 >= 0 && d4 <= d3) { l[1] = 1; l[0] = l[2] = 0; return BP.norme2(); }
    const double vc = d1*d4 - d3*d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0) {
        const double v = d1 / (d1 - d3);
        l[0] = 1 - v; l[1] = v; l[2] = 0;
    } else {
        const R3 CP(C, P);
        const double d5 = (AB, CP), d6 = (AC, CP);
        if (d6 >= 0 && d5 <= d6) { l[2] = 1; l[0] = l[1] = 0; return CP.norme2(); }
        const double vb = d5*d2 - d1*d6;
        if (vb <= 0 && d2 >= 0 && d6 <= 0) {
            const double w = d2 / (d2 - d6);
            l[0] = 1 - w; l[1] = 0; l[2] = w;
        } else {
            const double va = d3*d6 - d5*d4;
            if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0) {
                const double w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
                l[0] = 0; l[1] = 1 - w; l[2] = w;
            } else {
                const double den = 1.0 / (va + vb + vc);
                l[1] = vb*den; l[2] = vc*den; l[0] = 1 - l[1] - l[2];
            }
        }
    }
    return R3(A*l[0] + B*l[1] + C*l[2], P).norme2();
}

// squared distance from P to the tetrahedron V; l: barycentric coordinates of the closest point
static double closestOnTet(const R3* V, const R3& P, double* l) {
    const double d = det(V[0], V[1], V[2], V[3]);
    if (d != 0) {
        l[1] = det(V[0], P, V[2], V[3]) / d;
        l[2] = det(V[0], V[1], P, V[3]) / d;
        l[3] = det(V[0], V[1], V[2], P) / d;
        l[0] = 1 - l[1] - l[2] - l[3];
        if (l[0] >= 0 && l[1] >= 0 && l[2] >= 0 && l[3] >= 0) return 0.0;
    }
    double best = 1e300;
    for (int i = 0; i < 4; ++i) {        // the face opposite to the vertex i
        const int a = (i + 1) % 4, b = (i + 2) % 4, c = (i + 3) % 4;
        double lf[3];
        const double d2 = closestOnTriangle(V[a], V[b], V[c], P, lf);
        if (d2 < best) { best = d2; l[i] = 0; l[a] = lf[0]; l[b] = lf[1]; l[c] = lf[2]; }
    }
    return best;
}

template<class Element>
static double closestOnElement(const Element& K, const R3& P, double* l) {
    R3 V[4];
    for (int i = 0; i < Element::nv; ++i) V[i] = asR3(K[i]);
    if (Element::nv == 2) return closestOnSegment(V[0], V[1], P, l);
    if (Element::nv == 3) return closestOnTriangle(V[0], V[1], V[2], P, l);
    return closestOnTet(V, P, l);
}

// closest element of a set of elements of a mesh: a grid of cells, each one with the elements whose box meets it;
// the search visits the cells by rings of increasing size around the cell of the point and stops when the rings
// visited contain every point closer than the best distance found (ties: the smallest element number)
template<class Mesh>
struct NearestLocator {
    const Mesh* Th = nullptr;
    double org[3] = {0, 0, 0}, invh[3] = {0, 0, 0};
    int nc[3] = {1, 1, 1};
    std::vector<int> cellStart, cellElem;
    mutable std::vector<int> stamp;
    mutable int query = 0;

    void build(const Mesh& T, const std::vector<char>& use) {
        Th = &T;
        cellStart.assign(1, 0); cellElem.clear();
        const int dH = Mesh::Element::RdHat::d;
        double lo[3] = {1e300, 1e300, 1e300}, hi[3] = {-1e300, -1e300, -1e300}, mes = 0.0;
        long n = 0;
        for (int k = 0; k < T.nt; ++k) {
            if (!use[k]) continue;
            ++n; mes += std::abs(T[k].mesure());
            double a[3], b[3];
            elementBox(T[k], a, b);
            for (int d = 0; d < 3; ++d) { lo[d] = std::min(lo[d], a[d]); hi[d] = std::max(hi[d], b[d]); }
        }
        if (n == 0) return;
        double ext[3], prodExt = 1.0, L2 = 0.0;
        int nActive = 0;
        for (int d = 0; d < 3; ++d) {
            ext[d] = std::max(0.0, hi[d] - lo[d]);
            L2 += ext[d]*ext[d];
            if (ext[d] > 0) { ++nActive; prodExt *= ext[d]; }
        }
        double h = (mes > 0) ? std::pow(mes / (double)n, 1.0 / dH) : 0.0;
        if (nActive > 0) {
            const double hMin = std::pow(prodExt / (4.0*(double)n), 1.0 / nActive);
            if (!(h > hMin)) h = hMin;
        }
        if (!(h > 0)) h = 1.0;
        for (int d = 0; d < 3; ++d) {
            org[d] = lo[d];
            if (ext[d] > 0) {
                const double t = ext[d]/h + 1.0;
                nc[d] = (t > 1e7) ? 10000000 : std::max(1, (int)t);
                invh[d] = nc[d] / ext[d];
            } else { nc[d] = 1; invh[d] = 0.0; }
        }
        const double margin = 1e-12*std::sqrt(L2);
        const long nCells = (long)nc[0]*nc[1]*nc[2];
        cellStart.assign(nCells + 1, 0);
        std::vector<int> fill;
        for (int pass = 0; pass < 2; ++pass) {
            for (int k = 0; k < T.nt; ++k) {
                if (!use[k]) continue;
                double a[3], b[3];
                int ca[3], cb[3];
                elementBox(T[k], a, b);
                for (int d = 0; d < 3; ++d) {
                    ca[d] = std::max(0, std::min(nc[d] - 1, (int)std::floor((a[d] - margin - org[d])*invh[d])));
                    cb[d] = std::max(ca[d], std::min(nc[d] - 1, (int)std::floor((b[d] + margin - org[d])*invh[d])));
                }
                for (int z = ca[2]; z <= cb[2]; ++z) for (int y = ca[1]; y <= cb[1]; ++y) for (int x = ca[0]; x <= cb[0]; ++x) {
                    const long c = (long)x + nc[0]*((long)y + nc[1]*(long)z);
                    if (pass == 0) cellStart[c + 1]++;
                    else cellElem[fill[c]++] = k;
                }
            }
            if (pass == 0) {
                for (long c = 0; c < nCells; ++c) cellStart[c + 1] += cellStart[c];
                cellElem.resize(cellStart[nCells]);
                fill.assign(cellStart.begin(), cellStart.end() - 1);
            }
        }
        stamp.assign(T.nt, -1);
    }

    // the closest element k to P (false if there is none), l: barycentric coordinates of the closest point, d2:
    // squared distance
    bool nearest(const R3& P, int& k, double* l, double& d2) const {
        if (cellElem.empty()) return false;
        if (++query == INT_MAX) { std::fill(stamp.begin(), stamp.end(), -1); query = 0; }
        const double X[3] = {P.x, P.y, P.z};
        int c0[3];
        for (int d = 0; d < 3; ++d) {
            c0[d] = invh[d] > 0 ? (int)std::floor((X[d] - org[d])*invh[d]) : 0;
            c0[d] = std::max(0, std::min(nc[d] - 1, c0[d]));
        }
        double best = 1e300, lb[4] = {0, 0, 0, 0};
        int kb = -1;
        for (int r = 0; ; ++r) {
            int a[3], b[3];
            bool whole = true;
            for (int d = 0; d < 3; ++d) {
                a[d] = std::max(c0[d] - r, 0); b[d] = std::min(c0[d] + r, nc[d] - 1);
                if (a[d] > 0 || b[d] < nc[d] - 1) whole = false;
            }
            for (int z = a[2]; z <= b[2]; ++z) for (int y = a[1]; y <= b[1]; ++y) for (int x = a[0]; x <= b[0]; ++x) {
                if (std::max(std::abs(x - c0[0]), std::max(std::abs(y - c0[1]), std::abs(z - c0[2]))) != r) continue;
                const long c = (long)x + nc[0]*((long)y + nc[1]*(long)z);
                for (int q = cellStart[c]; q < cellStart[c + 1]; ++q) {
                    const int kk = cellElem[q];
                    if (stamp[kk] == query) continue;
                    stamp[kk] = query;
                    double ll[4] = {0, 0, 0, 0};
                    const double dd = closestOnElement((*Th)[kk], P, ll);
                    if (dd < best || (dd == best && kk < kb)) { best = dd; kb = kk; for (int i = 0; i < 4; ++i) lb[i] = ll[i]; }
                }
            }
            if (whole) break;
            if (kb >= 0) {     // lower bound of the distance to the elements not yet seen
                double LB = 1e300;
                for (int d = 0; d < 3; ++d) {
                    if (a[d] > 0) LB = std::min(LB, X[d] - (org[d] + a[d] / invh[d]));
                    if (b[d] < nc[d] - 1) LB = std::min(LB, org[d] + (b[d] + 1) / invh[d] - X[d]);
                }
                if (LB > 0 && best <= LB*LB) break;
            }
        }
        if (kb < 0) return false;
        k = kb; d2 = best;
        for (int i = 0; i < 4; ++i) l[i] = lb[i];
        return true;
    }
};

// squared distances from P to the closest and to the farthest point of the box b
static double boxMinDist2(const BBox& b, const R3& P) {
    const double X[3] = {P.x, P.y, P.z};
    double s = 0;
    for (int d = 0; d < 3; ++d) { const double e = std::max(0.0, std::max(b.pmin[d] - X[d], X[d] - b.pmax[d])); s += e*e; }
    return s;
}
static double boxMaxDist2(const BBox& b, const R3& P) {
    const double X[3] = {P.x, P.y, P.z};
    double s = 0;
    for (int d = 0; d < 3; ++d) { const double e = std::max(std::abs(X[d] - b.pmin[d]), std::abs(X[d] - b.pmax[d])); s += e*e; }
    return s;
}

// the sequential evaluation of a FE function at a point outside the mesh gives 0 for these elements (lgmesh3.cpp:
// pf2r2R for the 2D mesh: no dof on the vertices and edges; pf3r2R, pfSr2R, pfLr2R: the flag discontinue)
template<class Mesh>
static bool zeroOutside(const GTypeOfFE<Mesh>& t) { return t.discontinue; }
static bool zeroOutside(const GTypeOfFE<Mesh2>& t) { return !t.ndfonVertex && !t.ndfonEdge; }

// sends snd[i] to the rank to[i] and receives from the rank from[j] the part [off[j], off[j+1]) of rcv (the sizes
// are known by both sides); the messages of a phase have their own tag
template<class T>
static void exchangeKnown(pcommworld comm, const std::vector<int>& to, const std::vector<std::vector<T> >& snd,
                          const std::vector<int>& from, const std::vector<long>& off, std::vector<T>& rcv, int tag) {
    ffassert(snd.size() == to.size() && off.size() == from.size() + 1);
    rcv.assign(off.back(), T());
#ifdef PARALLELE
    MPI_Comm cw = ffComm(comm);
    std::vector<MPI_Request> rq;
    rq.reserve(to.size() + from.size());            // no reallocation: the requests keep their address
    for (size_t j = 0; j < from.size(); ++j) {      // all the Irecv before the Isend
        const long n = off[j + 1] - off[j];
        if (n == 0) continue;
        ffassert(n*(long)sizeof(T) < (long)INT_MAX);
        rq.resize(rq.size() + 1);
        MPI_Irecv(rcv.data() + off[j], (int)(n*sizeof(T)), MPI_BYTE, from[j], tag, cw, &rq.back());
    }
    for (size_t i = 0; i < to.size(); ++i) {
        if (snd[i].empty()) continue;
        ffassert((long)snd[i].size()*(long)sizeof(T) < (long)INT_MAX);
        rq.resize(rq.size() + 1);
        MPI_Isend((void*)snd[i].data(), (int)(snd[i].size()*sizeof(T)), MPI_BYTE, to[i], tag, cw, &rq.back());
    }
    if (!rq.empty()) MPI_Waitall((int)rq.size(), rq.data(), MPI_STATUSES_IGNORE);
#else
    for (size_t j = 0; j < from.size(); ++j)
        for (size_t i = 0; i < to.size(); ++i)
            if (to[i] == from[j]) {
                ffassert((long)snd[i].size() == off[j + 1] - off[j]);
                std::copy(snd[i].begin(), snd[i].end(), rcv.begin() + off[j]);
            }
#endif
}

static void allToAllCounts(pcommworld comm, const std::vector<int>& s, std::vector<int>& r) {
    r.assign(s.size(), 0);
#ifdef PARALLELE
    MPI_Alltoall(const_cast<int*>(s.data()), 1, MPI_INT, r.data(), 1, MPI_INT, ffComm(comm));
#else
    r = s;
#endif
}

// the destination points found in no source fragment (outside = "nearest") and their interpolation coefficients
struct ExtrapEntry { int row, slot, comp, ldf; double coef, covw; };
struct ExtrapRequest {
    std::vector<R3> pts;
    std::vector<ExtrapEntry> ent;
};

struct CoverStats {
    long nRows = 0;
    long nEmpty = 0;
    long nPartial = 0;
    double vmin = 1.0;
};

static CoverStats coverageOf(const KN<double>& cover) {
    CoverStats s; s.nRows = cover.n;
    if (cover.n == 0) return s;
    s.vmin = cover[0];
    for (int i = 0; i < cover.n; ++i) {
        const double c = cover[i];
        s.vmin = std::min(s.vmin, c);
        if (std::abs(c) <= COVER_EMPTY_TOL) s.nEmpty++;
        else if (std::abs(c-1.0) > COVER_ONE_TOL) s.nPartial++;
    }
    return s;
}

static bool coversAll(const CoverStats& s) { return s.nEmpty == 0 && s.nPartial == 0; }

static KN<double> rowSums(const MatriceMorse<double>* M, int nrow) {
    KN<double> r(nrow, 0.0);
    for (size_t k = 0; k < M->nnz; ++k) r[M->i[k]] += M->aij[k];
    return r;
}

// Localisation in simplex of dimension dHat
template<int dHat> struct LocateByDim;

template<> struct LocateByDim<3> {
    template<class E>
    static bool refCoords(const E& K, const R3& x, R3& xhat, double epsT, double, double& dist2) {
        const R3 &A = K[0], &B = K[1], &C = K[2], &D = K[3];
        const double detK = 6.0*K.mesure();
        double l[4];
        l[1] = det(A, x, C, D) / detK;
        l[2] = det(A, B, x, D) / detK;
        l[3] = det(A, B, C, x) / detK;
        l[0] = 1.0 - l[1] - l[2] - l[3];
        dist2 = 0.0;
        for (int i = 0; i < 4; ++i) if (l[i] < -epsT) return false;
        xhat = R3(l[1], l[2], l[3]);
        return true;
    }
};

template<> struct LocateByDim<2> {
    template<class E>
    static bool refCoords(const E& K, const R3& x, R2& xhat, double epsT, double epsN, double& dist2) {
        const R3 &A = K[0], &B = K[1], &C = K[2];
        const R3 AB(A, B), AC(A, C), AP(A, x);
        const R3 N = AB^AC;
        const double N2 = (N, N);
        if (!(N2>0)) return false; // triangle dégénéré
        const double pn = (AP, N);
        if (pn*pn > epsN*epsN*N2) return false;
        dist2 = pn*pn/N2;
        double l[3];
        l[1] = det(AP, AC, N) / N2;
        l[2] = det(AB, AP, N) / N2;
        l[0] = 1.0 - l[1] - l[2];
        for (int i = 0; i < 3; ++i) if (l[i] < -epsT) return false;
        xhat = R2(l[1], l[2]);
        return true;
    }
};

template<> struct LocateByDim<1> {          // EdgeL dans R^3
    template<class E>
    static bool refCoords(const E& K, const R3& x, R1& xhat,
                          double epsT, double epsN, double& dist2) {
        const R3 &A = K[0], &B = K[1];
        const R3 AB(A, B), AP(A, x);
        const double ab2 = (AB, AB);
        if (!(ab2 > 0)) return false; //segment dégénéré
        const double l1  = (AP, AB) / ab2;
        if (l1 < -epsT || l1 > 1.0 + epsT) return false;
        const R3 Pj = A + l1*AB;
        dist2 = R3(Pj, x).norme2();                   // distance a la DROITE
        if (dist2 > epsN*epsN) return false;
        xhat = R1(l1);
        return true;
    }
};

// The locator of an element of dimension dHat in R^d: the ones above in R^3; the triangle of the 2D mesh (in R^2)
// has its own (the triangle of LocateByDim<2> is a surface triangle in R^3)
template<int dHat, int d> struct LocateByDimIn : public LocateByDim<dHat> {};

template<> struct LocateByDimIn<2, 2> {
    template<class E>
    static bool refCoords(const E& K, const R2& x, R2& xhat, double epsT, double, double& dist2) {
        const R2 &A = K[0], &B = K[1], &C = K[2];
        const R2 AB(A, B), AC(A, C), AP(A, x);
        const double detK = AB^AC;
        if (!(detK != 0)) return false; // degenerated triangle
        double l[3];
        l[1] = (AP^AC) / detK;
        l[2] = (AB^AP) / detK;
        l[0] = 1.0 - l[1] - l[2];
        dist2 = 0.0;
        for (int i = 0; i < 3; ++i) if (l[i] < -epsT) return false;
        xhat = R2(l[1], l[2]);
        return true;
    }
};

template<class Mesh>
struct ElementLocator {
    typedef typename Mesh::Element Element;
    typedef typename Mesh::Rd Rd;
    typedef typename Element::RdHat RdHat;
    static bool refCoords(const Element& K, const Rd& x, RdHat& xhat, double epsT, double epsN, double& dist2)
    { return LocateByDimIn<RdHat::d, Rd::d>::refCoords(K, x, xhat, epsT, epsN, dist2); }
};

template<class Mesh>
struct FragLocator {
    double org[3], invh[3];
    int    nc[3];
    double epsT = 0.0;
    double epsN = 0.0;
    double hCell = 0.0;
    std::vector<int> cellStart;         // nCells+1, CSR
    std::vector<int> fragOf, elemOf;
    const std::vector<Mesh*>* frags = nullptr;

    void cellRange(const typename Mesh::Element& K, int* a, int* b) const {
        double lo[3], hi[3];
        for (int d = 0; d < 3; ++d) { lo[d] = 1e300; hi[d] = -1e300; }
        for (int i = 0; i < Mesh::Element::nv; ++i)
            for (int d = 0; d < 3; ++d) {
                const double c = (d < Mesh::Rd::d) ? K[i][d] : 0.0;    // 2D mesh: z = 0
                lo[d] = std::min(lo[d], c); hi[d] = std::max(hi[d], c);
            }
        for (int d = 0; d < 3; ++d) { lo[d] -= epsN; hi[d] += epsN; }
        for (int d = 0; d < 3; ++d) {
            a[d] = (int)((lo[d] - org[d]) * invh[d]);
            b[d] = (int)((hi[d] - org[d]) * invh[d]);
            if (a[d] < 0) a[d] = 0;
            if (b[d] > nc[d]-1) b[d] = nc[d]-1;
            if (b[d] < a[d]) b[d] = a[d];
        }
    }


    void build(const std::vector<Mesh*>& F, double epsNRequested = 0.0, double epsTRequested = 0.0, double epsNFracOfH = 0.0);
    bool locate(const typename Mesh::Rd& x, int& j, int& k,
                typename Mesh::Element::RdHat& xhat, double* d2out = nullptr) const;
};

template<class Mesh>
void FragLocator<Mesh>::build(const std::vector<Mesh*>& F, double epsNRequested, double epsTRequested, double epsNFracOfH) {
    frags = &F;
    cellStart.clear(); fragOf.clear(); elemOf.clear();

    // 1. bbox de l'union + comptage
    double lo[3] = { 1e300, 1e300, 1e300 }, hi[3] = { -1e300, -1e300, -1e300 };
    long Ntot = 0;
    for (size_t j = 0; j < F.size(); ++j) {
        if (!F[j]) continue;
        Ntot += F[j]->nt;
        for (int iv = 0; iv < F[j]->nv; ++iv)
            for (int d = 0; d < 3; ++d) {
                const double c = (d < Mesh::Rd::d) ? (*F[j])(iv)[d] : 0.0;    // 2D mesh: z = 0
                lo[d] = std::min(lo[d], c); hi[d] = std::max(hi[d], c);
            }
    }
    if (Ntot == 0) { nc[0]=nc[1]=nc[2]=0; cellStart.assign(1,0); return; }

    double ext[3]; int nActive = 0; double prodExt = 1.0, L2 = 0.0;
    for (int d = 0; d < 3; ++d) {
        ext[d] = std::max(0.0, hi[d] - lo[d]);
        L2 += ext[d]*ext[d];
        if (ext[d] > 0) { ++nActive; prodExt *= ext[d]; }
    }
    epsN = std::max(epsNRequested, 1e-12*std::sqrt(L2));
    epsT = std::max(epsTRequested, 1e-10);

    double mesTot = 0.0;
    for (size_t j = 0; j < F.size(); ++j) {
        if (!F[j]) continue;
        for (int k = 0; k < F[j]->nt; ++k) mesTot += std::abs((*F[j])[k].mesure());
    }

    const int dH = Mesh::Element::RdHat::d;
    double h = (mesTot > 0) ? std::pow(mesTot/(double)Ntot, 1.0/dH) : 0.0;

    const double nCellsMax = 4.0*(double)Ntot;
    if (nActive > 0) {
        const double hMin = std::pow(prodExt/nCellsMax, 1.0/nActive);
        if (!(h > hMin)) h = hMin;
    }
    if (!(h>0)) h = 1.0;
    hCell = h;
    if (epsNFracOfH > 0) epsN = std::max(epsN, epsNFracOfH*h);

    for (int d = 0; d < 3; ++d) {
        org[d] = lo[d];
        if (ext[d] > 0) {
            const double t = ext[d]/h + 1.0;
            nc[d]   = (t > 1e7) ? 10000000 : std::max(1, (int)t);
            invh[d] = nc[d]/ext[d];
        } else { nc[d] = 1; invh[d] = 0.0; }      // cf. 2.5
    }
    const long nCells = (long)nc[0]*nc[1]*nc[2];

    // 3. deux passes CSR ; l'ordre (j croissant, k croissant) fait le determinisme
    cellStart.assign(nCells + 1, 0);
    for (int pass = 0; pass < 2; ++pass) {
        for (size_t j = 0; j < F.size(); ++j) {
            if (!F[j]) continue;
            for (int k = 0; k < F[j]->nt; ++k) {
                int a[3], b[3];
                cellRange((*F[j])[k], a, b);          // bbox de l'element -> plage de cellules
                for (int z = a[2]; z <= b[2]; ++z)
                for (int y = a[1]; y <= b[1]; ++y)
                for (int x = a[0]; x <= b[0]; ++x) {
                    const long c = (long)x + nc[0]*((long)y + nc[1]*(long)z);
                    if (pass == 0) cellStart[c+1]++;
                    else { const int q = cellStart[c]++; fragOf[q] = (int)j; elemOf[q] = k; }
                }
            }
        }
        if (pass == 0) {
            for (long c = 0; c < nCells; ++c) cellStart[c+1] += cellStart[c];
            fragOf.resize(cellStart[nCells]); elemOf.resize(cellStart[nCells]);
        }
    }
    // la passe 2 a decale cellStart : le remettre en place
    for (long c = nCells; c > 0; --c) cellStart[c] = cellStart[c-1];
    cellStart[0] = 0;

    if (verbosity > 5) {
        const long nCellsTot = (long)nc[0]*nc[1]*nc[2];
        long nOcc = 0, mx = 0;
        for (long c = 0; c < nCellsTot; ++c) {
            const long e = cellStart[c+1] - cellStart[c];
            if (e > 0) { ++nOcc; mx = std::max(mx, e); }
        }
        cout << " -- FragLocator: dHat " << dH << " nt " << Ntot << " h " << hCell
            << " nc " << nc[0] << "x" << nc[1] << "x" << nc[2]
            << " cellules " << nCellsTot << " occupees " << nOcc
            << " balayage moyen " << (double)fragOf.size()/std::max(1L,nOcc)
            << " max " << mx << " epsN " << epsN << endl;
    }


}

template<class Mesh>
bool FragLocator<Mesh>::locate(const typename Mesh::Rd& x, int& j, int& k,
                               typename Mesh::Element::RdHat& xhat, double* d2out) const
{
    typedef typename Mesh::Element::RdHat RdHat;
    if (cellStart.size() <= 1) return false;
    int c[3];
    for (int d = 0; d < 3; ++d) {
        c[d] = (invh[d] > 0 && d < Mesh::Rd::d) ? (int)((x[d] - org[d]) * invh[d]) : 0;
        if (c[d] < 0) c[d] = 0;
        else if (c[d] >= nc[d]) c[d] = nc[d] - 1;
    }
    const long cc = (long)c[0] + nc[0]*((long)c[1] + nc[1]*(long)c[2]);

    // the best candidate: first an element which contains the point (all its barycentric coordinates >= -1e-10),
    // then the smallest distance to its plane; an element accepted only by the tolerance epsT (the point outside it)
    // comes after: on a surface mesh a point may be close to the plane of an element which is not its neighbour
    int    jb = -1, kb = -1, inb = 0;
    double d2b = 1e300;                 // sentinelle : un NaN ne peut jamais gagner
    RdHat  xb;
    for (int q = cellStart[cc]; q < cellStart[cc+1]; ++q) {
        const int jj = fragOf[q], kk = elemOf[q];
        RdHat  xh;
        double d2;
        if (!ElementLocator<Mesh>::refCoords((*(*frags)[jj])[kk], x, xh, epsT, epsN, d2))
            continue;
        double l0 = 1.0, lmin = 1.0;
        for (int d = 0; d < RdHat::d; ++d) { l0 -= xh[d]; lmin = std::min(lmin, xh[d]); }
        const int in = (std::min(lmin, l0) >= -1e-10) ? 1 : 0;
        if (in > inb || (in == inb && d2 < d2b)) { jb = jj; kb = kk; d2b = d2; xb = xh; inb = in; }
        if (in && d2 <= 0.0) break;     // optimal : aucun candidat ne peut faire mieux
    }
    if (jb < 0) return false;
    j = jb; k = kb; xhat = xb;
    if (d2out) *d2out = d2b;
    return true;
}


template<class Mesh>
static bool allDstVerticesInside(const GFESpace<Mesh>& dstVh, const FragLocator<Mesh>& L) {
    typename Mesh::Element::RdHat xh;
    int j = -1, k = -1;
    const Mesh& Th = dstVh.Th;
    for (int iv = 0; iv < Th.nv; ++iv){
        if (!L.locate(Th(iv), j, k , xh)) return false;
    }
    return true;
}

template<class Mesh1, class Mesh2>
void computeOverlapRankPairs(pcommworld comm, const DistributedMesh<Mesh1>& Dsrc, const DistributedMesh<Mesh2>& Ddst, KN<int>& sendToRanks, KN<int>& recvFromRanks, std::vector<BBox>& allSrc, std::vector<BBox>& allDst) {
    if (!sameComm(Dsrc.comm, Ddst.comm))
        distributedError(Dsrc.comm, "transfer between distributed meshes on different communicators "
                  "(they must have the same ranks in the same order)");
    const int nproc = commSize(comm);
    std::vector<BBox> both(2*nproc);
    const double h = std::max(localMaxEdgeLength(*Dsrc.LocalMesh), localMaxEdgeLength(*Ddst.LocalMesh));
    BBox mySrc = rawBoxOf(*Dsrc.LocalMesh); inflate(mySrc, h);
    BBox myDst = rawBoxOf(*Ddst.LocalMesh); inflate(myDst, h);
    BBox packed[2] = {mySrc, myDst};
    #ifdef PARALLELE
        MPI_Comm cw = ffComm(comm);
        MPI_Allgather(packed, 2*sizeof(BBox), MPI_BYTE, both.data(), 2*sizeof(BBox), MPI_BYTE, cw);
    #else
        both[0] = packed[0]; both[1] = packed[1];
    #endif

    allSrc.assign(nproc, BBox()); allDst.assign(nproc, BBox());
    for (int r = 0; r < nproc; ++r) {
        allSrc[r] = both[2*r]; allDst[r] = both[2*r+1];
    }

    std::vector<int> snd, rcv;
    for (int r = 0; r < nproc; ++r) {
        if (bboxOverlap(mySrc, allDst[r])) snd.push_back(r);
        if (bboxOverlap(allSrc[r], myDst)) rcv.push_back(r);
    }
    sendToRanks = KN<int>(snd.size());
    for (int i=0; i<(int)snd.size(); ++i) sendToRanks[i] = snd[i];
    recvFromRanks = KN<int>(rcv.size());
    for (int i=0; i<(int)rcv.size(); ++i) recvFromRanks[i] = rcv[i];
}

// Je suis destination : je construis MA carte et l'envoie a chaque rang qui m'enverra
// un fragment (recvFromRanks). Je suis source : je recois la carte de chaque rang a qui
// j'enverrai un fragment (sendToRanks). Les listes sont symetriques (test A).
template<class Mesh2>
static void exchangeOccupancy(pcommworld comm, const DistributedMesh<Mesh2>& Ddst,
                              const KN<int>& sendToRanks, const KN<int>& recvFromRanks,
                              const std::vector<BBox>& allDst, std::vector<OccGrid>& occOut)
{
    const int me = commRank(comm);
    OccGrid mine; mine.init(allDst[me], OCC_G);
    const Mesh2& Th = *Ddst.LocalMesh;
    for (int k = 0; k < Th.nt; ++k) { double lo[3], hi[3]; elementBox(Th[k], lo, hi); mine.mark(lo, hi); }

    occOut.assign(sendToRanks.n, OccGrid());
    for (int i = 0; i < sendToRanks.n; ++i) occOut[i].init(allDst[sendToRanks[i]], OCC_G);
#ifdef PARALLELE
    MPI_Comm cw = ffComm(comm);
    const int nS = sendToRanks.n, nR = recvFromRanks.n;
    std::vector<MPI_Request> rq(nS + nR);
    for (int i = 0; i < nS; ++i)                     // Irecv AVANT Isend
        MPI_Irecv(occOut[i].bits.data(), (int)occOut[i].bits.size(), MPI_UINT64_T,
                  sendToRanks[i], TAG_XFER_OCC, cw, &rq[i]);
    for (int j = 0; j < nR; ++j)
        MPI_Isend(mine.bits.data(), (int)mine.bits.size(), MPI_UINT64_T,
                  recvFromRanks[j], TAG_XFER_OCC, cw, &rq[nS + j]);
    if (!rq.empty()) MPI_Waitall((int)rq.size(), rq.data(), MPI_STATUSES_IGNORE);
#else
    for (int i = 0; i < sendToRanks.n; ++i) occOut[i] = mine;
#endif
}

template<class Mesh>
static Mesh* buildFragmentFor(const Mesh& Loc, const BBox& target, KN<int>& n2o, const KN<int>* usable = nullptr,
                              const OccGrid* occ = nullptr, double epsT = 0.0, double epsN = 0.0) {
  const int nv = Mesh::Element::nv;
  const int dHat = Mesh::Element::RdHat::d;
  KN<int> mask(Loc.nt, 0);
  int nkept = 0;

  for (int k = 0; k < Loc.nt; ++k) {
    if (usable && (*usable)[k] < 0) continue;
    bool keep;
    if (occ) {
      // boite de K gonflee de (dHat+1)*epsT*etendue + epsN : couvre toute la zone
      // ou locate() accepte un point dans K (lambda_i >= -epsT)
      double lo[3], hi[3];
      elementBox(Loc[k], lo, hi);
      for (int d = 0; d < 3; ++d) {
        const double m = (dHat + 1) * epsT * (hi[d] - lo[d]) + epsN;
        lo[d] -= m; hi[d] += m;
      }
      keep = occ->touches(lo, hi);
    } else {
      typename Mesh::Rd g;
      for (int i = 0; i < nv; ++i) g += Loc[k][i];
      g /= nv;
      keep = pointInBox(target, g);
    }
    if (keep) { mask[k] = 1; ++nkept; }
  }
  if (nkept == 0) { n2o = KN<int>(0); return nullptr; }

  Mesh* frag = truncmesh(Loc, 1, (int*)mask, false, 9999, 1e-7, 1L, true, false);
  ffassert(frag && frag->nt > 0);

  //frag->BuildGTree();
  n2o = n2oFromSplit(Loc, *frag, mask);
  return frag;
}

template<class Mesh, class R>
static KN<R> fragmentDofVector(const GFESpace<Mesh>& srcVh, const Mesh& frag, const KN<int>& n2o, FragInj* injOut = nullptr)
{
    ffassert(srcVh.TFE.N() == 1);            // espaces composites hors perimetre
    ffassert(srcVh.NbOfDF < INT_MAX);        // FragInj::src est en int
    GFESpace<Mesh> fragVh(frag, *srcVh.TFE[0]);
    KN<long> inj = restrictDOFPartial(fragVh, srcVh, n2o);
    const int nd = fragVh.NbOfDF;

    long nHoles = 0;
    for (int d = 0; d < nd; ++d) if (inj[d] < 0) ++nHoles;

    if (injOut) {
        injOut->nd = nd;
        injOut->src.resize(nd);
        for (int d = 0; d < nd; ++d) injOut->src[d] = (int)inj[d];   // -1 conserve
    }

    // Par construction (fragments = elements usable), nHoles == 0 : on n'envoie
    // alors AUCUN masque, le recepteur prend un poids 1. Le masque 0/1 n'est
    // construit que dans le cas degenere ou des DDL n'ont pas d'image.
    if (nHoles == 0) return KN<R>();
    KN<R> sub(nd);
    for (int d = 0; d < nd; ++d) sub[d] = (inj[d] < 0) ? R() : R(1.0);
    return sub;
}

#ifdef PARALLELE
template<class Mesh, class R, class OnFragment>
static void exchangeFragments(pcommworld comm,
                              const KN<int>& sendToRanks, const KN<int>& recvFromRanks,
                              const std::vector<Mesh*>& fragOut,      
                              const std::vector<KN<R> >& subOut,   
                              OnFragment&& onArrive, std::vector<Mesh*>* keepFrags = nullptr, std::vector<KN<R>>* keepDof = nullptr) // onArrive(int j, Mesh&, const KN<R>&)
{
    MPI_Comm cw = ffComm(comm);
    const int nS = sendToRanks.n, nR = recvFromRanks.n;
    ffassert(!keepFrags || keepDof);

    if (keepFrags) {
        keepFrags->assign(nR, nullptr);
        keepDof->assign(nR, KN<R>());
    }

    std::vector<long long> hdrIn(2*nR, 0), hdrOut(2*nS, 0);
    std::vector<Serialize*> ser(nS, nullptr);

    std::vector<MPI_Request> rqH(nR + nS);
    for (int j = 0; j < nR; ++j)
        MPI_Irecv(&hdrIn[2*j], 2, MPI_LONG_LONG, recvFromRanks[j], TAG_XFER_HDR, cw, &rqH[j]);

    for (int i = 0; i < nS; ++i) {
        if (fragOut[i]) {
            ser[i] = new Serialize(fragOut[i]->serialize());   // copie refcountee, pas cher
            hdrOut[2*i]   = (long long)ser[i]->size();
            hdrOut[2*i+1] = (long long)subOut[i].n;
            ffassert(hdrOut[2*i] < (long long)INT_MAX);        // un seul Isend, count en int
            ffassert(hdrOut[2*i+1] * (long long)sizeof(R) < (long long)INT_MAX);
        }
        MPI_Isend(&hdrOut[2*i], 2, MPI_LONG_LONG, sendToRanks[i], TAG_XFER_HDR, cw, &rqH[nR+i]);
    }
    MPI_Waitall(nR + nS, rqH.data(), MPI_STATUSES_IGNORE);

    std::vector<Serialize*> bufIn(nR, nullptr);
    std::vector<KN<R> >     dofIn(nR);          // construits par defaut : unset,
                                                // donc resize() alloue bien
    std::vector<int>        remaining(nR, 0);

    std::vector<MPI_Request> rqR;   rqR.reserve(2*nR);
    std::vector<int>         owner; owner.reserve(2*nR);
    std::vector<MPI_Request> rqS;   rqS.reserve(2*nS);

    // Tous les Irecv AVANT les Isend 
    for (int j = 0; j < nR; ++j) {
        if (hdrIn[2*j] == 0) continue;
        bufIn[j] = new Serialize((size_t)hdrIn[2*j], Fem2D::GenericMesh_magicmesh);
        dofIn[j].resize((long)hdrIn[2*j+1]);
        remaining[j] = 2;
        rqR.resize(rqR.size() + 2);
        owner.push_back(j);
        owner.push_back(j);
        MPI_Irecv((char*)*bufIn[j], (int)hdrIn[2*j], MPI_BYTE,
                  recvFromRanks[j], TAG_XFER_BODY, cw, &rqR[rqR.size()-2]);
        MPI_Irecv((R*)dofIn[j], (int)(hdrIn[2*j+1]*sizeof(R)), MPI_BYTE,
                  recvFromRanks[j], TAG_XFER_DOF, cw, &rqR[rqR.size()-1]);
    }
    for (int i = 0; i < nS; ++i) {
        if (!ser[i]) continue;
        rqS.resize(rqS.size() + 2);
        MPI_Isend((char*)*ser[i], (int)hdrOut[2*i], MPI_BYTE,
                  sendToRanks[i], TAG_XFER_BODY, cw, &rqS[rqS.size()-2]);
        MPI_Isend((R*)subOut[i], (int)(subOut[i].n*sizeof(R)), MPI_BYTE,
                  sendToRanks[i], TAG_XFER_DOF, cw, &rqS[rqS.size()-1]);
    }

    auto cleanup = [&]() {
        if (!rqR.empty()) MPI_Waitall((int)rqR.size(), rqR.data(), MPI_STATUSES_IGNORE);
        if(!rqS.empty()) MPI_Waitall((int)rqS.size(), rqS.data(), MPI_STATUSES_IGNORE);
        for (int i = 0; i < nS; ++i) { delete ser[i]; ser[i] = nullptr; }
        for (int j = 0; j < nR; ++j) { delete bufIn[j]; bufIn[j] = nullptr; }
    };

    // --- boucle d'arrivee : on interpole pendant que le reste arrive --------
    try {
        size_t done = 0;
        while (done < rqR.size()) {
            int t = MPI_UNDEFINED;
            MPI_Waitany((int)rqR.size(), rqR.data(), &t, MPI_STATUS_IGNORE);
            if (t == MPI_UNDEFINED) break;          // plus aucune requete active
            ++done;
            const int j = owner[t];
            if (--remaining[j] > 0) continue;       // l'autre moitie n'est pas arrivee

            Mesh* frag = new Mesh(*bufIn[j]);
            if (!keepFrags) frag->BuildGTree();
            delete bufIn[j];
            bufIn[j] = nullptr;

            if (!keepFrags) onArrive(j, *frag, dofIn[j]);

            if (keepFrags) {
                (*keepFrags)[j] = frag;
                (*keepDof)[j].resize(dofIn[j].n);
                (*keepDof)[j] = dofIn[j];
            }
            else { frag->destroy(); dofIn[j].resize(0); }
        }
    }
    catch(...) {
        cleanup();
        throw;
    }
    cleanup();
}
#else
template<class Mesh, class R, class OnFragment>
static void exchangeFragments(pcommworld,
                              const KN<int>& sendToRanks, const KN<int>& recvFromRanks,
                              const std::vector<Mesh*>& fragOut,
                              const std::vector<KN<R> >& subOut,
                              OnFragment&& onArrive, std::vector<Mesh*>* keepFrags = nullptr, std::vector<KN<R>>* keepDof = nullptr)
{
    ffassert(!keepFrags || keepDof);
    if (keepFrags) {
        keepFrags->assign(recvFromRanks.n, nullptr);
        keepDof->assign(recvFromRanks.n, KN<R>());
    }
    if (recvFromRanks.n && sendToRanks.n && fragOut[0]) {
        Serialize s = fragOut[0]->serialize();
        Mesh* frag = new Mesh(s);
        if (!keepFrags) frag->BuildGTree();
        if (!keepFrags) onArrive(0, *frag, subOut[0]);
        ffassert(!keepFrags || keepDof);
        if (keepFrags) {
            (*keepFrags)[0] = frag;
            (*keepDof)[0] = subOut[0];
        }
        else {
            frag->destroy();
        }
    }
}
#endif

#ifdef PARALLELE
template<class R>
static void exchangeDofOnly(pcommworld comm,
                            const KN<int>& sendToRanks, const KN<int>& recvFromRanks,
                            const std::vector<KN<R> >& subOut,
                            const std::vector<int>& ndSend,
                            const std::vector<int>& colOffset,
                            KN<R>& xcat)
{
    MPI_Comm cw = ffComm(comm);
    const int nS = sendToRanks.n, nR = recvFromRanks.n;
    ffassert((int)ndSend.size() == nS && (int)colOffset.size() == nR+1);
    xcat.resize(colOffset[nR]);

    std::vector<MPI_Request> rq;
    rq.reserve(nR + nS);                       // AUCUNE reallocation ensuite

    for (int j = 0; j < nR; ++j) {             // tous les Irecv AVANT les Isend
        const int nd = colOffset[j+1] - colOffset[j];
        if (nd == 0) continue;
        rq.resize(rq.size() + 1);
        MPI_Irecv((R*)xcat + colOffset[j], (int)(nd*sizeof(R)), MPI_BYTE,
                  recvFromRanks[j], TAG_XFER_DOF, cw, &rq[rq.size()-1]);
    }
    for (int i = 0; i < nS; ++i) {
        if (ndSend[i] == 0) continue;
        ffassert(subOut[i].n >= ndSend[i]);
        rq.resize(rq.size() + 1);
        MPI_Isend((R*)subOut[i], (int)(ndSend[i]*(long)sizeof(R)), MPI_BYTE,
                  sendToRanks[i], TAG_XFER_DOF, cw, &rq[rq.size()-1]);
    }
    if (!rq.empty()) MPI_Waitall((int)rq.size(), rq.data(), MPI_STATUSES_IGNORE);
}
#else
template<class R>
static void exchangeDofOnly(pcommworld, const KN<int>&, const KN<int>& recvFromRanks,
                            const std::vector<KN<R> >& subOut,
                            const std::vector<int>& ndSend,
                            const std::vector<int>& colOffset,
                            KN<R>& xcat)
{
    xcat.resize(colOffset.back());
    if (recvFromRanks.n && !subOut.empty() && ndSend[0] > 0 && colOffset[1] > 0)
        for (int c = 0; c < colOffset[1]; ++c) xcat[c] = subOut[0][c];
}
#endif

struct OccOptions { double epsT = 0.0, epsN = 0.0; };   // tolerances FINALES du plan

template<class Mesh1, class Mesh2, class OnFragment>
static void collectFragments(const DistributedMesh<Mesh1>& Dsrc,
                             const GFESpace<Mesh1>& srcVh,
                             const DistributedMesh<Mesh2>& Ddst,
                             KN<int>& sendToRanks, KN<int>& recvFromRanks,
                             OnFragment&& onArrive, KN<long>* sentCounts = nullptr, KN<long>* recvCounts = nullptr, std::vector<FragInj>* injOut = nullptr, std::vector<Mesh1*>* keepFrags = nullptr, std::vector<KN<double>>* keepDof = nullptr, const OccOptions* occOpt = nullptr)
{
    std::vector<BBox> allSrc, allDst;
    computeOverlapRankPairs(Dsrc.comm, Dsrc, Ddst, sendToRanks, recvFromRanks, allSrc, allDst);
    std::vector<OccGrid> occ;
    double occEpsT = 0.0, occEpsN = 0.0;
    if (occOpt) {
        exchangeOccupancy(Dsrc.comm, Ddst, sendToRanks, recvFromRanks, allDst, occ);
        // diagonale du domaine source global : majore celle des fragments recus,
        // donc 1e-12*L majore le plancher epsN de FragLocator::build
        double lo[3] = {1e300,1e300,1e300}, hi[3] = {-1e300,-1e300,-1e300};
        for (size_t r = 0; r < allSrc.size(); ++r) if (!allSrc[r].empty)
            for (int d = 0; d < 3; ++d) { lo[d] = std::min(lo[d], allSrc[r].pmin[d]); hi[d] = std::max(hi[d], allSrc[r].pmax[d]); }
        double L2 = 0.0; for (int d = 0; d < 3; ++d) if (hi[d] > lo[d]) L2 += (hi[d]-lo[d])*(hi[d]-lo[d]);
        occEpsT = std::max(occOpt->epsT, 1e-10);                 // = FragLocator::build:238
        occEpsN = std::max(occOpt->epsN, 1e-12*std::sqrt(L2));   // >= FragLocator::build:237
    }
    if (injOut) injOut->resize(sendToRanks.n);
    if (recvCounts) { recvCounts->resize(recvFromRanks.n); *recvCounts = 0L; }
    const Mesh1* srcGeom = Dsrc.CoverMesh ? Dsrc.CoverMesh : Dsrc.LocalMesh;
    KN<int> cover2local(srcGeom->nt, -1);
    if (Dsrc.CoverMesh){
        ffassert(Dsrc.localToCoverElement.n <= srcGeom->nt);
        for (int k = 0; k < Dsrc.localToCoverElement.n; ++k){
            ffassert(Dsrc.localToCoverElement[k] >= 0 && Dsrc.localToCoverElement[k] < srcGeom->nt);
            cover2local[Dsrc.localToCoverElement[k]] = k;
        }
    }
    else{
        for (int k = 0; k < srcGeom->nt; ++k) cover2local[k] = k;
    }

    KN<int> usable(cover2local);                 // copie : cover2local reste requis plus bas
    const bool haveOwn = (Dsrc.CoverMesh && Dsrc.coverPartition.n == srcGeom->nt);
    if (haveOwn) {
        const int me = Dsrc.rank;
        for (int k = 0; k < srcGeom->nt; ++k)
            if (Dsrc.coverPartition[k] != me) usable[k] = -1;
    }

    if (sentCounts) sentCounts->resize(sendToRanks.n);

    std::vector<Mesh1*> fragOut(sendToRanks.n, nullptr);
    std::vector<KN<double> > subOut(sendToRanks.n);
    for (int i = 0; i < sendToRanks.n; ++i) {
        KN<int> n2oCover;
        fragOut[i] = buildFragmentFor(*srcGeom, allDst[sendToRanks[i]], n2oCover, &usable,
                                      occOpt ? &occ[i] : nullptr, occEpsT, occEpsN);
        if (sentCounts) (*sentCounts)[i] = fragOut[i] ? fragOut[i]->nt : 0;
        if (fragOut[i]) {
            KN<int> n2oLocal(n2oCover.n);
            for (int kc = 0; kc < n2oCover.n; ++kc){
                n2oLocal[kc] = cover2local[n2oCover[kc]];
            }
            subOut[i] = fragmentDofVector<Mesh1, double>(srcVh, *fragOut[i], n2oLocal, injOut ? &(*injOut)[i] : nullptr);
        }
    }

    exchangeFragments(Dsrc.comm, sendToRanks, recvFromRanks, fragOut, subOut, onArrive, keepFrags, keepDof);

    for (int i = 0; i < sendToRanks.n; ++i)
        if (fragOut[i]) fragOut[i]->destroy();
}

static KN<int> dataInterpolate(int N) {
    KN<int> data(4 + N);
    data[0] = 0;
    data[1] = op_id;
    data[2] = 1;
    data[3] = 0;
    for (int c = 0; c < N; ++c) data[4 + c] = c; 
    return data;
}

struct SearchMethodGuard {
    long saved;
    SearchMethodGuard() : saved(searchMethod) { searchMethod = 0; }
    ~SearchMethodGuard() { searchMethod = saved; }
};

template<class R>
static void applyOp(const TransferOp& A, const KN_<R>& x, KN<R>& y) {
    const int nb = (int)A.rowId.size();
    for (int s = 0; s < nb; ++s) {
        R acc = R();
        for (int q = A.start[s]; q < A.start[s+1]; ++q) acc += A.val[q] * x[A.col[q]];
        y[A.rowId[s]] += acc;
    }
}

static void reportCoverage(const CoverStats& s, pcommworld comm, const char* where) {
    long glo[2] = { s.nEmpty, s.nPartial };
    double gmin = s.vmin;
    int rank = 0;
    #ifdef PARALLELE
    {
        long loc[2] = { s.nEmpty, s.nPartial };
        double vmin = s.vmin;
        MPI_Comm cw = ffComm(comm);
        MPI_Allreduce(loc,  glo,  2, MPI_LONG,   MPI_SUM, cw);
        MPI_Allreduce(&vmin,&gmin,1, MPI_DOUBLE, MPI_MIN, cw);
        MPI_Comm_rank(cw, &rank);
    }
    #endif
    if (rank != 0) return;
    static int warned = 0;
    if (glo[0] > 0 && warned < 3) {
        cerr << "Warning: " << where << " : " << glo[0]
             << " destination dof(s) are not covered by any source fragment"
                " and are set to zero (min cover = " << gmin << ")." << endl;
        if (++warned == 3) cerr << "Warning: further coverage warnings suppressed." << endl;
    }
    if (glo[1] > 0 && verbosity > 0)
        cout << " -- transferPlan: " << glo[1]
             << " destination dof(s) only partially covered (min cover = " << gmin << ")" << endl;
}

template<class Mesh>
static void buildFragmentOperators(const GFESpace<Mesh>& dstVh, const GFESpace<Mesh>& srcVh,
                                   const std::vector<Mesh*>& frags,
                                   const std::vector<KN<double> >& dofIn,
                                   const int* data,
                                   TransferOp& A, std::vector<int>& ndFrag, std::vector<int>& colOffset,
                                   KN<double>& cover, double epsNRequested = 0.0, double epsTRequested = 0.0, const FragLocator<Mesh>* preBuilt = nullptr,
                                   ExtrapRequest* xr = nullptr)
{
    typedef typename Mesh::Element          Element;
    typedef typename Element::RdHat         RdHat;
    typedef typename GFESpace<Mesh>::FElement FElement;

    const int nR = (int)frags.size();
    A = TransferOp();
    A.nrow = dstVh.NbOfDF;
    ndFrag.assign(nR, 0);
    cover.resize(dstVh.NbOfDF); cover = 0.0;

    ffassert(srcVh.TFE.N() == 1 && dstVh.TFE.N() == 1);
    const GTypeOfFE<Mesh>* tfeSrc = srcVh.TFE[0];

    FragLocator<Mesh> Lown;
    if (!preBuilt) Lown.build(frags, epsNRequested, epsTRequested);
    const FragLocator<Mesh>& L = preBuilt ? *preBuilt : Lown;

    std::vector<GFESpace<Mesh>*> fragVh(nR, nullptr);
    std::vector<char> owned(nR, 0);
    for (int j = 0; j < nR; ++j)
        if (frags[j]) {
            if (frags[j] == &srcVh.Th) {
                fragVh[j] = const_cast<GFESpace<Mesh>*>(&srcVh);
                owned[j]  = 0;
            } else {
                fragVh[j] = new GFESpace<Mesh>(*frags[j], *tfeSrc);
                owned[j]  = 1;
            }
            ndFrag[j] = fragVh[j]->NbOfDF;
        }

        colOffset.assign(nR + 1, 0);
    long totCol = 0;
    for (int j = 0; j < nR; ++j) { totCol += ndFrag[j]; ffassert(totCol < INT_MAX); colOffset[j+1] = (int)totCol; }
    A.ncol = colOffset[nR];

    // poids par fragment pour cover : masque 0/1, chi (np=1), ou nullptr = poids 1
    std::vector<const double*> wFrag(nR, nullptr);
    for (int j = 0; j < nR; ++j)
        if (dofIn[j].n > 0) { ffassert(dofIn[j].n >= (long)ndFrag[j]); wFrag[j] = &dofIn[j][0]; }
    
    struct Stage { int ldf; int col; double v; }; // ldf = DDL local de l'élément destination
    std::vector< Stage > stage, sorted;
    std::vector<int> cnt, fillAt;

    // parametres d'interpolation : cf. lgmat.cpp:891-896
    int op = data[1];
    const int* iU2V = data + 4;
    op = (op == 3) ? op_dz : op;
    const What_d whatd = (What_d)(1 << op);
    const double eps = 1.0e-10;

    const int nbdfVK = tfeSrc->NbDoF;
    const int NVh    = tfeSrc->N;
    const int sfb1   = NVh * last_operatortype * nbdfVK;

    // Estimation : une ligne recoit au plus les DDL scalaires de sa composante.
    // Exacte pour [Pk]^N ; sous-estimee pour [P2,P2,P1] (le vector grandit, resultat juste).
    // Les pages reservees jamais ecrites ne sont pas residentes (RSS).
    const long est = (long)dstVh.NbOfDF * std::max(1, nbdfVK / std::max(1, NVh));
    A.col.reserve(est); A.val.reserve(est);
    A.rowId.reserve(dstVh.NbOfDF); A.start.reserve(dstVh.NbOfDF + 1);
    A.start.push_back(0);

    InterpolationMatrix<RdHat> ipmat(dstVh);
    const int nbp = ipmat.np;

    KN<double> kv(sfb1 * nbp);
    double* v = kv;
    std::vector<int>   jf(nbp, -1), kf(nbp, -1);
    std::vector<char>  found(nbp, 0);
    std::vector<RdHat> xh(nbp);
    std::vector<int>   slotOf(nbp, -1);      // outside = "nearest": the point p of the element in xr->pts

    KN<bool> fait(dstVh.NbOfDF); fait = false;

    // Lagrange source and destination: cover = interpolation of the weights (the source basis functions sum to 1).
    // Otherwise (moments: H(div), H(curl) ...) the basis functions do not sum to 1: cover = mean over the rows of
    // the dof, weighted by |coefficient|, of the weight of each found point (mean over the source dof used there,
    // weighted by |basis function|), 0 for a point not found; exactly 1 when every point is found with weights 1
    const bool nodal = nodalFESpace(dstVh) && nodalFESpace(srcVh);
    std::vector<double> rowAbs, rowCov;

    for (int it = 0; it < dstVh.Th.nt; ++it) {
        FElement KU = dstVh[it];

        // si tous les DDL de l'element sont deja traites, aucune localisation
        bool todo = false;
        for (int df = 0; df < KU.NbDoF(); ++df) if (!fait[KU(df)]) { todo = true; break; }
        if (!todo) continue;

        ipmat.set(KU);
        const Element& TU = dstVh.Th[it];

        for (int p = 0; p < nbp; ++p) {
            int j = -1, k = -1;
            found[p] = L.locate(TU(ipmat.P[p]), j, k, xh[p]) ? 1 : 0;
            jf[p] = j; kf[p] = k;
            if (found[p]) {
                KNMK_<double> fb(v + p*sfb1, nbdfVK, NVh, last_operatortype);
                tfeSrc->FB(whatd, *frags[j], (*frags[j])[k], xh[p], fb);
            }
        }
        if (!nodal) { rowAbs.assign(KU.NbDoF(), 0.0); rowCov.assign(KU.NbDoF(), 0.0); }
        const size_t e0 = xr ? xr->ent.size() : 0;
        if (xr) std::fill(slotOf.begin(), slotOf.end(), -1);

        for (int i = 0; i < ipmat.ncoef; ++i) {
            const int dfu = KU(ipmat.dofe[i]);
            if (fait[dfu]) continue;
            const int p = ipmat.p[i];
            const int jU = ipmat.comp[i];
            const int jV = iU2V ? iU2V[jU] : jU;
            if (jV < 0 || jV >= NVh) continue;
            const double aipj = ipmat.coef[i];
            if (!nodal) rowAbs[ipmat.dofe[i]] += std::abs(aipj);
            if (!found[p]) {                         // remplace le test intV[p] (inside)
                if (xr) {                            // outside = "nearest": extrapolated later
                    if (slotOf[p] < 0) { slotOf[p] = (int)xr->pts.size(); xr->pts.push_back(asR3(TU(ipmat.P[p]))); }
                    xr->ent.push_back({dfu, slotOf[p], jV, ipmat.dofe[i], aipj, aipj});
                }
                continue;
            }
            const int j = jf[p], k = kf[p];
            FElement KV = (*fragVh[j])[k];
            KNMK_<double> fb(v + p*sfb1, nbdfVK, NVh, last_operatortype);
            KN_<double> fbj(fb('.', jV, op));
            double sa = 0.0, sw = 0.0;
            for (int idfv = 0; idfv < nbdfVK; ++idfv)
                if (std::abs(fbj[idfv]) > eps) {
                    const double w = wFrag[j] ? wFrag[j][KV(idfv)] : 1.0;
                    sa += std::abs(fbj[idfv]); sw += std::abs(fbj[idfv]) * w;
                    const double c = fbj[idfv] * aipj;
                    if (std::abs(c) > eps) {
                        stage.push_back({ipmat.dofe[i], colOffset[j] + KV(idfv), c});
                        if (nodal) cover[dfu] += c * w;
                    }
                }
            if (!nodal) rowCov[ipmat.dofe[i]] += std::abs(aipj) * (sa > 0.0 ? sw / sa : 1.0);
        }
        if (!nodal)
            for (int l = 0; l < KU.NbDoF(); ++l)
                if (!fait[KU(l)] && rowAbs[l] > 0.0) cover[KU(l)] = rowCov[l] / rowAbs[l];
        // the weight in cover of an extrapolated point (added if a source element is found): as a point found
        // with weights 1 (nodal: the coefficient, the source basis functions sum to 1)
        if (xr && !nodal)
            for (size_t e = e0; e < xr->ent.size(); ++e) {
                const int l = xr->ent[e].ldf;
                xr->ent[e].covw = rowAbs[l] > 0.0 ? std::abs(xr->ent[e].coef) / rowAbs[l] : 0.0;
            }

        // vidage du tampon : tri par comptage STABLE sur le DDL local, puis
        // une ligne CSR par DDL local touche (l'ordre interne de la ligne est conserve)
        if (!stage.empty()) {
            const int nl = KU.NbDoF();
            cnt.assign(nl + 1, 0);
            for (const Stage& e : stage) cnt[e.ldf + 1]++;
            for (int l = 0; l < nl; ++l) cnt[l + 1] += cnt[l];
            fillAt.assign(cnt.begin(), cnt.end() - 1);
            sorted.resize(stage.size());
            for (const Stage& e : stage) sorted[fillAt[e.ldf]++] = e;
            for (int l = 0; l < nl; ++l) {
                if (cnt[l + 1] == cnt[l]) continue;
                A.rowId.push_back(KU(l));
                for (int q = cnt[l]; q < cnt[l + 1]; ++q) {
                    A.col.push_back(sorted[q].col);
                    A.val.push_back(sorted[q].v);
                }
                A.start.push_back((int)A.col.size());
            }
            stage.clear();
        }
        // marquage INCONDITIONNEL de tous les DDL de l'element : cf.
        // lgmat.cpp:967-971. Ne marquer que les DDL resolus resoudrait
        // davantage de lignes et ferait bouger les comptes de couverture.
        for (int df = 0; df < KU.NbDoF(); ++df) fait[KU(df)] = true;
    }
    ffassert(A.col.size() < (size_t)INT_MAX); // start est en int
    for (int j = 0; j < nR; ++j) if (owned[j]) delete fragVh[j];
}

template<class Mesh>
static bool detectTolerances(const GFESpace<Mesh>& dstVh, const std::vector<Mesh*>& frags,
                             pcommworld comm, double& tolN, double& tolT)
{
    double dMax = 0.0, rel = 0.0, hRef = 0.0;
    long   nOK = 0;
    {
        FragLocator<Mesh> L;
        L.build(frags, 0.0, 0.0, 0.25);      // epsN = h/4, epsT au plancher
        hRef = L.hCell;
        if (hRef > 0) {
            const Mesh& Th = dstVh.Th;
            typename Mesh::Element::RdHat xh;
            int j = -1, k = -1;
            for (int iv = 0; iv < Th.nv; ++iv) {
                double d2 = 0.0;
                if (L.locate(Th(iv), j, k, xh, &d2)) { ++nOK; dMax = std::max(dMax, std::sqrt(d2)); }
            }
            rel = dMax/hRef;
        }
    }

    double loc[3] = { dMax, rel, hRef }, glo[3] = { loc[0], loc[1], loc[2] };
    long   lc = nOK, gc = nOK;
    #ifdef PARALLELE
    if (commSize(comm) > 1) {
        MPI_Comm cw = ffComm(comm);
        MPI_Allreduce(loc, glo, 3, MPI_DOUBLE, MPI_MAX, cw);
        MPI_Allreduce(&lc, &gc, 1, MPI_LONG, MPI_SUM, cw);
    }
    #endif
    hRef = glo[2];                            // hRef GLOBAL : la decision doit etre
    if (!(hRef > 0)) return false;    

    if (gc == 0) {                            // aucun echantillon : indecidable
        if (verbosity > 0 && commRank(comm) == 0)
            cerr << "Warning: transferPlan: tolerances non mesurables (aucun point"
                    " destination interieur a la source) ; tolN/tolT inchangees." << endl;
        return false;
    }
    const double dg = glo[0]; rel = glo[1];
    if (dg <= 1e-10*hRef) return true;        // conforme : les planchers de build() suffisent

    tolN = std::max(tolN, std::pow(2.0, std::ceil(std::log2(4.0*dg))));
    tolT = std::max(tolT, std::pow(2.0, std::ceil(std::log2(32.0*rel*rel))));
    if (verbosity > 0 && commRank(comm) == 0)
        cout << " -- transferPlan: ecart geometrique " << dg << " (h " << hRef
             << ", relatif " << rel << ", " << gc << " echantillons)"
             << " -> tolN " << tolN << " tolT " << tolT << endl;
    return true;
}

static void morseToTransferOp(const MatriceMorse<double>& M, TransferOp& A) {
    ffassert(M.fortran == 0 && M.half == 0);
    const int n = M.n; const long nz = (long)M.nnz;
    ffassert(nz < INT_MAX);
    std::vector<int> cnt(n + 1, 0);
    for (long k = 0; k < nz; ++k) cnt[M.i[k] + 1]++;
    for (int r = 0; r < n; ++r) cnt[r + 1] += cnt[r];
    std::vector<int> at(cnt.begin(), cnt.end() - 1);
    A = TransferOp(); A.nrow = n; A.ncol = M.m;
    A.col.resize(nz); A.val.resize(nz);
    for (long k = 0; k < nz; ++k) { const int q = at[M.i[k]]++; A.col[q] = M.j[k]; A.val[q] = M.aij[k]; }
    A.start.push_back(0);
    for (int r = 0; r < n; ++r)
        if (cnt[r + 1] > cnt[r]) { A.rowId.push_back(r); A.start.push_back(cnt[r + 1]); }
}

// outside = "nearest": for each point of xr (destination points found in no source fragment), the closest owned
// source element over all the processes (the smallest distance; ties: the smallest rank, then the smallest element
// number); its rank evaluates the source basis functions at the closest point of the element (the barycentric
// coordinates of the projection, as the sequential Find of a point outside the mesh; the elements for which the
// sequential evaluation gives 0 outside (zeroOutside) give 0). Stores in P the evaluation operators (source side), the operator of the
// extrapolated values (destination side), and adds their weights to cover. Collective on the communicator of Dsrc.
// The points are sent only to the ranks whose box of owned elements may contain the closest element (closer than
// the farthest point of the closest box).
template<class Mesh>
static void buildExtrapolation(TransferPlan<Mesh>& P, const DistributedMesh<Mesh>& Dsrc, const GFESpace<Mesh>& srcVh,
                               const ExtrapRequest& xr, KN<double>& cover)
{
    typedef typename Mesh::Element          Element;
    typedef typename Element::RdHat         RdHat;
    typedef typename GFESpace<Mesh>::FElement FElement;
    const double inf = std::numeric_limits<double>::infinity();
    pcommworld comm = Dsrc.comm;
    const int np = commSize(comm);
    const Mesh& Th = srcVh.Th;
    ffassert(srcVh.TFE.N() == 1);
    const GTypeOfFE<Mesh>* tfe = srcVh.TFE[0];
    const int N = tfe->N, nbdf = tfe->NbDoF;

    // 1. the owned elements of the local source mesh (as the fragments: no element twice with overlap)
    std::vector<char> own(Th.nt, 1);
    if (Dsrc.CoverMesh && Dsrc.coverPartition.n == Dsrc.CoverMesh->nt) {
        own.assign(Th.nt, 0);
        for (int k = 0; k < Dsrc.localToCoverElement.n && k < Th.nt; ++k) {
            const int kc = Dsrc.localToCoverElement[k];
            if (kc >= 0 && kc < Dsrc.coverPartition.n && Dsrc.coverPartition[kc] == Dsrc.rank) own[k] = 1;
        }
    }
    NearestLocator<Mesh> NL;
    NL.build(Th, own);
    BBox mine = {};
    mine.empty = true;
    for (int d = 0; d < 3; ++d) { mine.pmin[d] = 1e300; mine.pmax[d] = -1e300; }
    for (int k = 0; k < Th.nt; ++k)
        if (own[k]) {
            double a[3], b[3];
            elementBox(Th[k], a, b);
            mine.empty = false;
            for (int d = 0; d < 3; ++d) { mine.pmin[d] = std::min(mine.pmin[d], a[d]); mine.pmax[d] = std::max(mine.pmax[d], b[d]); }
        }
    std::vector<BBox> boxes(np);
#ifdef PARALLELE
    MPI_Allgather(&mine, (int)sizeof(BBox), MPI_BYTE, boxes.data(), (int)sizeof(BBox), MPI_BYTE, ffComm(comm));
#else
    boxes[0] = mine;
#endif

    // 2. the candidate ranks of each point
    const int ns = (int)xr.pts.size();
    std::vector<std::vector<int> > req(np);
    for (int sl = 0; sl < ns; ++sl) {
        const R3& X = xr.pts[sl];
        double U = inf;
        for (int r = 0; r < np; ++r) if (!boxes[r].empty) U = std::min(U, boxMaxDist2(boxes[r], X));
        for (int r = 0; r < np; ++r)
            if (!boxes[r].empty && boxMinDist2(boxes[r], X) <= U*(1 + 1e-10) + 1e-300) req[r].push_back(sl);
    }
    std::vector<int> sendCnt(np), recvCnt;
    for (int r = 0; r < np; ++r) sendCnt[r] = (int)req[r].size();
    allToAllCounts(comm, sendCnt, recvCnt);
    std::vector<int> to, from;
    std::vector<long> offTo(1, 0), offFrom(1, 0);
    for (int r = 0; r < np; ++r) {
        if (sendCnt[r]) { to.push_back(r); offTo.push_back(offTo.back() + sendCnt[r]); }
        if (recvCnt[r]) { from.push_back(r); offFrom.push_back(offFrom.back() + recvCnt[r]); }
    }

    // 3. the points to the candidates, which return the squared distance to their closest owned element
    std::vector<std::vector<double> > sPts(to.size());
    for (size_t i = 0; i < to.size(); ++i)
        for (int sl : req[to[i]]) { const R3& X = xr.pts[sl]; sPts[i].push_back(X.x); sPts[i].push_back(X.y); sPts[i].push_back(X.z); }
    std::vector<long> off3(offFrom);
    for (size_t j = 0; j < off3.size(); ++j) off3[j] *= 3;
    std::vector<double> rPts;
    exchangeKnown(comm, to, sPts, from, off3, rPts, TAG_XFER_XPTS);
    const long nIn = offFrom.back();
    std::vector<int> kIn(nIn, -1);
    std::vector<double> lIn(4*nIn, 0.0);
    std::vector<std::vector<double> > sDist(from.size());
    for (size_t j = 0; j < from.size(); ++j)
        for (long t = offFrom[j]; t < offFrom[j + 1]; ++t) {
            double d2 = inf;
            int k = -1;
            if (!NL.nearest(R3(rPts[3*t], rPts[3*t + 1], rPts[3*t + 2]), k, &lIn[4*t], d2)) { k = -1; d2 = inf; }
            kIn[t] = k;
            sDist[j].push_back(d2);
        }
    std::vector<double> rDist;
    exchangeKnown(comm, from, sDist, to, offTo, rDist, TAG_XFER_XDIST);

    // 4. the chosen rank of each point: the smallest distance, then the smallest rank
    std::vector<int> win(ns, -1);
    std::vector<double> bestd(ns, inf);
    for (size_t i = 0; i < to.size(); ++i)
        for (int t = 0; t < sendCnt[to[i]]; ++t) {
            const int sl = req[to[i]][t];
            const double d = rDist[offTo[i] + t];
            if (d < bestd[sl]) { bestd[sl] = d; win[sl] = to[i]; }
        }
    std::vector<std::vector<int> > sWin(to.size());
    for (size_t i = 0; i < to.size(); ++i)
        for (int sl : req[to[i]]) sWin[i].push_back(win[sl] == to[i] ? 1 : 0);
    std::vector<int> rWin;
    exchangeKnown(comm, to, sWin, from, offFrom, rWin, TAG_XFER_XWIN);

    // 5. source side: the evaluation operators of the points chosen here (rows: point * N + component)
    const int op = op_id;
    const What_d whatd = (What_d)(1 << op);
    const int sfb1 = N*last_operatortype*nbdf;
    KN<double> kv(sfb1);
    std::vector<int> xTo;
    P.xEval.clear();
    for (size_t j = 0; j < from.size(); ++j) {
        TransferOp A;
        int nw = 0;
        A.start.push_back(0);
        for (long t = offFrom[j]; t < offFrom[j + 1]; ++t) {
            if (!rWin[t]) continue;
            const int k = kIn[t];
            ffassert(k >= 0);
            if (!zeroOutside(*tfe)) {
                RdHat Phat;
                setHat(Phat, &lIn[4*t + 1]);        // (lambda_1, ..., lambda_dHat)
                KNMK_<double> fb((double*)kv, nbdf, N, last_operatortype);
                tfe->FB(whatd, Th, Th[k], Phat, fb);
                FElement KV = srcVh[k];
                for (int c = 0; c < N; ++c) {
                    KN_<double> fbc(fb('.', c, op));
                    bool any = false;
                    for (int idf = 0; idf < nbdf; ++idf)
                        if (fbc[idf] != 0.0) { A.col.push_back(KV(idf)); A.val.push_back(fbc[idf]); any = true; }
                    if (any) { A.rowId.push_back(nw*N + c); A.start.push_back((int)A.col.size()); }
                }
            }
            ++nw;
        }
        if (nw == 0) continue;
        A.nrow = nw*N; A.ncol = srcVh.NbOfDF;
        xTo.push_back(from[j]);
        P.xEval.push_back(A);
    }
    P.xSendTo.resize(xTo.size());
    for (int i = 0; i < (int)xTo.size(); ++i) P.xSendTo[i] = xTo[i];

    // 6. destination side: the values of rank xRecvFrom[j] in the order of the points (increasing slot)
    std::vector<int> nWon(np, 0), rankIdx(np, -1), xFrom;
    for (int sl = 0; sl < ns; ++sl) if (win[sl] >= 0) nWon[win[sl]]++;
    P.xOffset.assign(1, 0);
    for (int r = 0; r < np; ++r)
        if (nWon[r]) { rankIdx[r] = (int)xFrom.size(); xFrom.push_back(r); P.xOffset.push_back(P.xOffset.back() + nWon[r]*N); }
    P.xRecvFrom.resize(xFrom.size());
    for (int j = 0; j < (int)xFrom.size(); ++j) P.xRecvFrom[j] = xFrom[j];
    std::vector<int> base(ns, -1), fillAt(xFrom.size(), 0);
    long nX = 0;
    for (int sl = 0; sl < ns; ++sl)
        if (win[sl] >= 0) { const int j = rankIdx[win[sl]]; base[sl] = P.xOffset[j] + (fillAt[j]++)*N; ++nX; }
    P.nExtrap = nX;

    std::vector<int> cnt(cover.n + 1, 0);
    for (const ExtrapEntry& e : xr.ent) if (base[e.slot] >= 0) cnt[e.row + 1]++;
    for (int r = 0; r < cover.n; ++r) cnt[r + 1] += cnt[r];
    std::vector<int> at(cnt.begin(), cnt.end() - 1), col(cnt[cover.n]);
    std::vector<double> val(cnt[cover.n]);
    for (const ExtrapEntry& e : xr.ent)
        if (base[e.slot] >= 0) {
            const int q = at[e.row]++;
            col[q] = base[e.slot] + e.comp; val[q] = e.coef;
            cover[e.row] += e.covw;
        }
    TransferOp& X = P.xop;
    X = TransferOp(); X.nrow = cover.n; X.ncol = P.xOffset.back();
    X.col = col; X.val = val;
    X.start.push_back(0);
    for (int r = 0; r < cover.n; ++r)
        if (cnt[r + 1] > cnt[r]) { X.rowId.push_back(r); X.start.push_back(cnt[r + 1]); }

    long g = nX;
#ifdef PARALLELE
    MPI_Allreduce(&nX, &g, 1, MPI_LONG, MPI_SUM, ffComm(comm));
#endif
    if (verbosity > 1 && commRank(comm) == 0 && g > 0)
        cout << " -- transferPlan: " << g << " destination point(s) found in no source element: value at the closest"
                " point of the closest source element (outside = \"nearest\")" << endl;
}

// the extrapolated values (outside = "nearest"): dstU += xop * (values of the source function at the points)
template<class Mesh, class R>
static void applyExtrapolation(const TransferPlan<Mesh>& P, const KN<R>& srcU, KN<R>& dstU)
{
    std::vector<int> to(P.xSendTo.n), from(P.xRecvFrom.n);
    for (int i = 0; i < P.xSendTo.n; ++i) to[i] = P.xSendTo[i];
    for (int j = 0; j < P.xRecvFrom.n; ++j) from[j] = P.xRecvFrom[j];
    std::vector<std::vector<R> > snd(to.size());
    for (size_t i = 0; i < to.size(); ++i) {
        const TransferOp& A = P.xEval[i];
        snd[i].assign(A.nrow, R());
        for (size_t b = 0; b < A.rowId.size(); ++b) {
            R acc = R();
            for (int q = A.start[b]; q < A.start[b + 1]; ++q) acc += A.val[q] * srcU[A.col[q]];
            snd[i][A.rowId[b]] = acc;
        }
    }
    std::vector<long> off(P.xOffset.begin(), P.xOffset.end());
    if (off.empty()) off.assign(1, 0);
    std::vector<R> xv;
    exchangeKnown(P.comm, to, snd, from, off, xv, TAG_XFER_XVAL);
    const TransferOp& X = P.xop;
    for (size_t b = 0; b < X.rowId.size(); ++b) {
        R acc = R();
        for (int q = X.start[b]; q < X.start[b + 1]; ++q) acc += X.val[q] * xv[X.col[q]];
        dstU[X.rowId[b]] += acc;
    }
}

template<class Mesh>
static TransferPlan<Mesh>* buildTransferPlan(const DistributedMesh<Mesh>& Dsrc, const GFESpace<Mesh>& srcVh, const DistributedMesh<Mesh>& Ddst, const GFESpace<Mesh>& dstVh,
                                             int outside)
{

    ffassert(srcVh.N == dstVh.N);
    ffassert(srcVh.TFE.N() == 1 && dstVh.TFE.N() == 1);

    TransferPlan<Mesh>* P = new TransferPlan<Mesh>();
    P->Dsrc = &Dsrc; Dsrc.increment();
    P->Ddst = &Ddst; Ddst.increment();
    P->nSrcDof = srcVh.NbOfDF;
    P->nDstDof = dstVh.NbOfDF;
    P->comm = Dsrc.comm;
    P->outside = outside;

    KN<int> data = dataInterpolate(dstVh.N);

    if (&Dsrc == &Ddst && &srcVh.Th == &dstVh.Th) {
        MatriceMorse<double>* A = buildInterpolationMatrixT(dstVh, srcVh, (int*)data);
        morseToTransferOp(*A, P->op);
        delete A;
        P->ndFrag.assign(1, srcVh.NbOfDF);
        P->colOffset = {0, srcVh.NbOfDF};
        P->path = XFER_LOCAL;
        return P;
    }

    SearchMethodGuard sg;
    double tolN = std::max(0.0, transferTolN);
    double tolT = std::max(0.0, transferTolT);
    #ifdef PARALLELE
    if (commSize(Dsrc.comm) > 1) {
        MPI_Comm cw = ffComm(Dsrc.comm);
        double t[4] = {tolN, tolT, (double)outside, -(double)outside}, g[4];   // outside: max and min
        MPI_Allreduce(&t, g, 4, MPI_DOUBLE, MPI_MAX, cw);
        tolN = g[0];
        tolT = g[1];
        if (g[2] != -g[3]) {
            P->destroy();
            distributedError(Dsrc.comm, "transfer between distributed meshes: the option outside= differs between the processes");
        }
    }
    #endif
    const bool nearest = (outside == XOUT_NEAREST);
    ExtrapRequest xr;

    const bool autoTol = (tolN <= 0.0 && tolT <= 0.0);
    if (autoTol) {
        std::vector<Mesh*> oneT(1, const_cast<Mesh*>(&srcVh.Th));
        detectTolerances(dstVh, oneT, Dsrc.comm, tolN, tolT);
    }

    const int nproc = commSize(Dsrc.comm);
    if (nproc == 1) {
        P->chi = distributedPoU(Dsrc, srcVh);
        std::vector<Mesh*> one1(1, const_cast<Mesh*>(&srcVh.Th));
        std::vector<KN<double>> mask1(1);
        mask1[0].resize(srcVh.NbOfDF); mask1[0] = P->chi;
        buildFragmentOperators(dstVh, srcVh, one1, mask1, data, P->op, P->ndFrag, P->colOffset, P->cover, tolN, tolT,
                               (const FragLocator<Mesh>*)nullptr, nearest ? &xr : nullptr);
        if (nearest) { buildExtrapolation(*P, Dsrc, srcVh, xr, P->cover); P->hasExtrap = true; }
        reportCoverage(coverageOf(P->cover), P->comm, "interpolateD");
        P->path = XFER_SINGLE_RANK;
        return P;        
    }

    const BBox bs = rawBoxOf(srcVh.Th), bd = rawBoxOf(dstVh.Th);
    std::vector<Mesh*>       one(1, const_cast<Mesh*>(&srcVh.Th));
    std::vector<KN<double> > mask(1);
    FragLocator<Mesh>        Lv;
    bool haveLv  = false;
    int  localCand = 0;

    const bool codim = ((int)Mesh::Element::RdHat::d < (int)Mesh::Rd::d);
    if (boxContains(bs, bd)) {
        Lv.build(one, tolN, tolT); haveLv = true;
        bool cand;
        if (!codim && dstVh.TFE[0]->ndfonVertex == 0) cand = true;   // volume, aucun DDL sommet
        else cand = allDstVerticesInside(dstVh, Lv);
        localCand = cand ? 1 : 0;
    }


    int globalCand = localCand;
    #ifdef PARALLELE
    {
        MPI_Comm cw = ffComm(Dsrc.comm);
        MPI_Allreduce(&localCand, &globalCand, 1, MPI_INT, MPI_MIN, cw);
    }
    #endif

    TransferOp opTry;
    std::vector<int>     ndTry, offTry;
    KN<double>           coverTry;
    int globalOK = 0;
    if (globalCand) {
        mask[0].resize(srcVh.NbOfDF); mask[0] = 1.0;
        buildFragmentOperators(dstVh, srcVh, one, mask, data,
                               opTry, ndTry, offTry, coverTry,
                               tolN, tolT, haveLv ? &Lv : nullptr);
        const int localOK = coversAll(coverageOf(coverTry)) ? 1 : 0;
        globalOK = localOK;
        #ifdef PARALLELE
        {
            MPI_Comm cw = ffComm(Dsrc.comm);
            MPI_Allreduce(&localOK, &globalOK, 1, MPI_INT, MPI_MIN, cw);
        }
        #endif
    }


    if (globalOK) {
        P->op = std::move(opTry);
        P->ndFrag = ndTry;
        P->colOffset = offTry;
        P->path = XFER_LOCAL;
        P->chi.resize(0);
        P->cover.resize(0);
        return P;
    }
    opTry = TransferOp();

    std::vector<Mesh*>        keepFrags;
    std::vector<KN<double> >  keepDof;

    const bool useOcc = ((int)Mesh::Element::RdHat::d == (int)Mesh::Rd::d) && transferOccupancy;
    OccOptions oo; oo.epsT = tolT; oo.epsN = tolN;     // tolerances deja finales en volume
    collectFragments(Dsrc, srcVh, Ddst, P->sendToRanks, P->recvFromRanks,
                     [](int, const Mesh&, const KN<double>&) {},
                     nullptr, nullptr, &P->inj, &keepFrags, &keepDof, useOcc ? &oo : nullptr);

    if (autoTol) detectTolerances(dstVh, keepFrags, Dsrc.comm, tolN, tolT);
    // La marge du filtre d'occupation suppose des tolerances fixees AVANT la selection.
    // Vrai en volume (LocateByDim<3> rend dist2 = 0, detectTolerances ne change rien).
    ffassert(!useOcc || (tolT == oo.epsT && tolN == oo.epsN));
    try {
        buildFragmentOperators(dstVh, srcVh, keepFrags, keepDof, data,
                               P->op, P->ndFrag, P->colOffset, P->cover,
                               tolN, tolT, (const FragLocator<Mesh>*)nullptr, nearest ? &xr : nullptr);
    }
    catch (...) {
        for (size_t j = 0; j < keepFrags.size(); ++j)
            if (keepFrags[j]) keepFrags[j]->destroy();
        throw;
    }
    for (size_t j = 0; j < keepFrags.size(); ++j)
        if (keepFrags[j]) keepFrags[j]->destroy();

    if (P->op.col.capacity() > P->op.col.size() + P->op.col.size()/10) {
        std::vector<int>(P->op.col).swap(P->op.col);
        std::vector<double>(P->op.val).swap(P->op.val);
    }
    ffassert((int)P->colOffset.size() == P->recvFromRanks.n+1);
    ffassert((int)P->ndFrag.size() == P->recvFromRanks.n);

    if (nearest) { buildExtrapolation(*P, Dsrc, srcVh, xr, P->cover); P->hasExtrap = true; }
    reportCoverage(coverageOf(P->cover), P->comm, "transferPlan");
    P->path = XFER_GENERAL;
    return P;
}

template<class Mesh, class R>
static void applyTransferPlan(const TransferPlan<Mesh>& P, const KN<R>& srcU, KN<R>& dstU)
{
    ffassert(srcU.n == P.nSrcDof && dstU.n == P.nDstDof);
    dstU = R();

    if (P.path == XFER_LOCAL) {                     // ni chi ni renormalisation
        applyOp(P.op, srcU, dstU);
        return;
    }

    if (P.path == XFER_SINGLE_RANK) {
        KN<R> scaledU(srcU.n);
        for (int d = 0; d < srcU.n; ++d) scaledU[d] = srcU[d] * P.chi[d];
        applyOp(P.op, scaledU, dstU); 
    } else {
        std::vector<KN<R> > subOut(P.sendToRanks.n);
        std::vector<int> ndSend(P.sendToRanks.n, 0);
        ffassert((int)P.inj.size() == P.sendToRanks.n);
        for (int i = 0; i < P.sendToRanks.n; ++i) {
            const FragInj& J = P.inj[i];
            ndSend[i] = J.nd;
            subOut[i].resize(J.nd);
            for (int d = 0; d < J.nd; ++d) {
                const int s = J.src[d];
                subOut[i][d] = (s >= 0) ? srcU[s] : R();
            }
        }
        KN<R> xcat;
        exchangeDofOnly(P.comm, P.sendToRanks, P.recvFromRanks, subOut, ndSend, P.colOffset, xcat);
        applyOp(P.op, xcat, dstU);
    }
    if (P.hasExtrap) applyExtrapolation(P, srcU, dstU);     // outside = "nearest"

    for (int i = 0; i < dstU.n; ++i)
        if (std::abs(P.cover[i]) > COVER_EMPTY_TOL) dstU[i] /= P.cover[i];
}

template<class Mesh, class T>
static void exchangeRawOnPlan(const TransferPlan<Mesh>& P, const KN<T>& srcValues, T fillHoles, KN<T>& xcat) {
    ffassert(srcValues.n == P.nSrcDof);
    ffassert(P.path == XFER_GENERAL);

    std::vector<KN<T>> subOut(P.sendToRanks.n);
    std::vector<int> ndSend(P.sendToRanks.n,0);
    ffassert((int)P.inj.size() == P.sendToRanks.n);
    for (int i = 0; i < P.sendToRanks.n; ++i) {
        const FragInj& J = P.inj[i];
        ndSend[i] = J.nd;
        subOut[i].resize(J.nd);
        for (int d = 0; d < J.nd; ++d) {
            const int s = J.src[d];
            subOut[i][d] = (s >= 0) ? srcValues[s] : fillHoles;
        }
    }
    exchangeDofOnly(P.comm, P.sendToRanks, P.recvFromRanks, subOut, ndSend, P.colOffset, xcat);
}

namespace {
    struct XTrip {int i; long g; double v; };
    inline bool xtripLess(const XTrip& a, const XTrip& b) {
        return a.i != b.i ? a.i < b.i : a.g < b.g;
    }
}

// outside = "nearest": the coefficients of the extrapolated values in the global source numbering, added to T
// (rows: destination dof). Collective (the plan's extrapolation pattern).
struct XGlobCoef { long g; double c; };
template<class Mesh>
static void extrapolationTriplets(const TransferPlan<Mesh>& P, const KN<long>& srcNumbering, std::vector<XTrip>& T) {
    std::vector<int> to(P.xSendTo.n), from(P.xRecvFrom.n);
    for (int i = 0; i < P.xSendTo.n; ++i) to[i] = P.xSendTo[i];
    for (int j = 0; j < P.xRecvFrom.n; ++j) from[j] = P.xRecvFrom[j];
    std::vector<std::vector<int> > sCnt(to.size());
    std::vector<std::vector<XGlobCoef> > sEnt(to.size());
    for (size_t i = 0; i < to.size(); ++i) {
        const TransferOp& A = P.xEval[i];
        sCnt[i].assign(A.nrow, 0);
        for (size_t b = 0; b < A.rowId.size(); ++b) {     // rowId increasing
            sCnt[i][A.rowId[b]] = A.start[b + 1] - A.start[b];
            for (int q = A.start[b]; q < A.start[b + 1]; ++q) sEnt[i].push_back({srcNumbering[A.col[q]], A.val[q]});
        }
    }
    std::vector<long> off(P.xOffset.begin(), P.xOffset.end());
    if (off.empty()) off.assign(1, 0);
    std::vector<int> rCnt;
    exchangeKnown(P.comm, to, sCnt, from, off, rCnt, TAG_XFER_XMCNT);
    std::vector<long> vStart(rCnt.size() + 1, 0), offE(from.size() + 1, 0);
    for (size_t v = 0; v < rCnt.size(); ++v) vStart[v + 1] = vStart[v] + rCnt[v];
    for (size_t j = 0; j < from.size(); ++j) offE[j + 1] = vStart[off[j + 1]];
    std::vector<XGlobCoef> rEnt;
    exchangeKnown(P.comm, to, sEnt, from, offE, rEnt, TAG_XFER_XMENT);
    const TransferOp& X = P.xop;
    for (size_t b = 0; b < X.rowId.size(); ++b)
        for (int q = X.start[b]; q < X.start[b + 1]; ++q) {
            const int v = X.col[q];
            for (long e = vStart[v]; e < vStart[v + 1]; ++e) {
                XTrip t; t.i = X.rowId[b]; t.g = rEnt[e].g; t.v = X.val[q]*rEnt[e].c;
                T.push_back(t);
            }
        }
}

template<class Mesh>
static MatriceMorse<double>* assembleTransferMatrix(const TransferPlan<Mesh>& P, const KN<long>& srcNumbering, KN<long>& colGlobal) {
    ffassert(srcNumbering.n == P.nSrcDof);
    const bool weighted = (P.path != XFER_LOCAL);

    std::vector<XTrip> T;
    KN<long> globCat;
    if (P.path == XFER_GENERAL) exchangeRawOnPlan(P, srcNumbering, -1L, globCat);
    const TransferOp& Op = P.op;
    T.reserve(Op.col.size());
    for (size_t s = 0; s < Op.rowId.size(); ++s)
        for (int q = Op.start[s]; q < Op.start[s+1]; ++q) {
            const int c = Op.col[q];
            long g; double w;
            if (P.path == XFER_GENERAL) { g = globCat[c]; w = 1.0; if (g < 0) continue; }   // trou : poids nul
            else { g = srcNumbering[c]; w = weighted ? P.chi[c] : 1.0; if (w == 0.0) continue; }
            XTrip t; t.i = Op.rowId[s]; t.g = g; t.v = Op.val[q] * w;
            T.push_back(t);
        }
    if (P.hasExtrap) extrapolationTriplets(P, srcNumbering, T);     // outside = "nearest"

    std::sort(T.begin(), T.end(), xtripLess);

    size_t nw = 0;
    for (size_t r = 0; r < T.size(); ) { // avancement par s en fin de corps
        size_t s = r; double acc = 0.0;
        while (s < T.size() && T[s].i == T[r].i && T[s].g == T[r].g) { acc += T[s].v; ++s; }
        T[nw].i = T[r].i; T[nw].g = T[r].g; T[nw].v = acc; ++nw;
        r = s;
    }
    T.resize(nw);

    if (weighted) {
        size_t keep = 0;
        for (size_t k = 0; k < T.size(); ++k) {
            const double cv = P.cover[T[k].i];
            if (std::abs(cv) <= COVER_EMPTY_TOL) continue;
            T[keep] = T[k]; T[keep].v /= cv; ++keep;
        }
        T.resize(keep);
    }

    std::map<long, int> pos;
    for (int d = 0; d < P.nSrcDof; ++d) pos[srcNumbering[d]] = d;

    std::vector<long> extra;
    for (size_t k = 0; k < T.size(); ++k) {
        if (pos.find(T[k].g) == pos.end()) {
            pos[T[k].g] = P.nSrcDof + (int)extra.size();
            extra.push_back(T[k].g);
        }
    }

    const long m = (long)P.nSrcDof + (long)extra.size();
    colGlobal.resize(m);
    for (int d = 0; d < P.nSrcDof; ++d)          colGlobal[d] = srcNumbering[d];
    for (size_t e = 0; e < extra.size(); ++e)    colGlobal[(long)P.nSrcDof + (long)e] = extra[e];

    MatriceMorse<double>* A = new MatriceMorse<double>(P.nDstDof, (int)m, 0, 0);
    for (size_t k = 0; k < T.size(); ++k)
        (*A)(T[k].i, pos[T[k].g]) += T[k].v;
    return A;
}


template<class Mesh, class R>
static int interpolateDistributed(const DistributedMesh<Mesh>& Dsrc,
                                   const GFESpace<Mesh>& srcVh, const KN<R>& srcU,
                                   const DistributedMesh<Mesh>& Ddst,
                                   const GFESpace<Mesh>& dstVh, KN<R>& dstU, int outside)
{
    ffassert(srcVh.N == dstVh.N);
    ffassert(srcVh.TFE.N() == 1 && dstVh.TFE.N() == 1);
    ffassert(srcU.n == srcVh.NbOfDF);
    ffassert(dstU.n == dstVh.NbOfDF);

    TransferPlan<Mesh>* P = buildTransferPlan(Dsrc, srcVh, Ddst, dstVh, outside);
    applyTransferPlan(*P, srcU, dstU);
    const int path = P->path;
    P->destroy();
    return path;
}


template<class Mesh>
long transferFragmentCounts(const DistributedMesh<Mesh>** const & Dsrc,
                            const DistributedMesh<Mesh>** const & Ddst,
                            KN<long>* const & nEnvoyes, KN<long>* const & nRecus)
{
    throwassert(Dsrc && *Dsrc && Ddst && *Ddst && nEnvoyes && nRecus);
    const DistributedMesh<Mesh>& A = **Dsrc;
    const DistributedMesh<Mesh>& B = **Ddst;

    GFESpace<Mesh> srcVh(*A.LocalMesh, DataFE<Mesh>::P1);

    KN<int> snd, rcv;
    const bool volume = ((int)Mesh::Element::RdHat::d == (int)Mesh::Rd::d);
    OccOptions oo; oo.epsT = std::max(0.0, transferTolT); oo.epsN = std::max(0.0, transferTolN);
    collectFragments(A, srcVh, B, snd, rcv, [&](int j, const Mesh& frag, const KN<double>&) { (*nRecus)[j] = frag.nt; },
                     nEnvoyes, nRecus, nullptr, static_cast<std::vector<Mesh*>*>(nullptr), nullptr,
                     (volume && transferOccupancy) ? &oo : nullptr);
    return 0L;
}


template<class Mesh>
long overlapRankPairs(const DistributedMesh<Mesh>** const & Dsrc, const DistributedMesh<Mesh>** const & Ddst, KN<long>* const & sendToRanks, KN<long>* const & recvFromRanks) {
    throwassert(Dsrc && *Dsrc && Ddst && *Ddst);
    KN<int> snd, rcv;
    std::vector<BBox> a, b;
    computeOverlapRankPairs((**Dsrc).comm, **Dsrc, **Ddst, snd, rcv, a, b);
    sendToRanks->resize(snd.n);
    for (int i = 0; i < snd.n; ++i) (*sendToRanks)[i] = snd[i]; 
    recvFromRanks->resize(rcv.n);
    for (int i = 0; i < rcv.n; ++i) (*recvFromRanks)[i] = rcv[i];
    return 0L;
}

template<class Mesh>
long transferP1(const DistributedMesh<Mesh>** const & Dsrc, KN<double>* const & uSrc,
                const DistributedMesh<Mesh>** const & Ddst, KN<double>* const & uDst)
{
    throwassert(Dsrc && *Dsrc && Ddst && *Ddst && uSrc && uDst);
    GFESpace<Mesh> srcVh(*(**Dsrc).LocalMesh, DataFE<Mesh>::P1);
    GFESpace<Mesh> dstVh(*(**Ddst).LocalMesh, DataFE<Mesh>::P1);
    ffassert(uSrc->n == srcVh.NbOfDF);
    uDst->resize(dstVh.NbOfDF);            // resize, pas operator= : cf. le bug du jalon 2
    int xfer = interpolateDistributed(**Dsrc, srcVh, *uSrc, **Ddst, dstVh, *uDst, (int)transferOutsideMode);
    return (long)xfer;
}

template<class Mesh, class R>
static int interpolateFE(const GFESpace<Mesh>& srcVh, const KN<R>& uSrc, const GFESpace<Mesh>& dstVh, KN<R>& uDst, int outside){
    const DistributedMesh<Mesh>& Ds = dist(srcVh).DTh();
    const DistributedMesh<Mesh>& Dd = dist(dstVh).DTh();
    if (!sameComm(Ds.comm, Dd.comm))
        distributedError(Ds.comm, "transfer between distributed meshes on different communicators "
                  "(they must have the same ranks in the same order)");
    ffassert(uSrc.n == srcVh.NbOfDF && uDst.n == dstVh.NbOfDF);
    return interpolateDistributed(Ds, srcVh, uSrc, Dd, dstVh, uDst, outside);
}

template<class Mesh, class R>
long interpolateD(v_dfes<Mesh>** const & ppSrc, KN<R>* const & uSrc,
                  v_dfes<Mesh>** const & ppDst, KN<R>* const & uDst, int outside)
{
    throwassert(ppSrc && *ppSrc && ppDst && *ppDst && uSrc && uDst);
    v_dfes<Mesh>* pSrc = *ppSrc;
    v_dfes<Mesh>* pDst = *ppDst;
    const GFESpace<Mesh>* Vs = *pSrc; const GFESpace<Mesh>* Vd = *pDst;
    throwassert(Vs && Vd);

    int xfer = interpolateFE(*Vs, *uSrc, *Vd, *uDst, outside);
    return (long)xfer;
}

template<class Mesh>
const TransferPlan<Mesh>* makeTransferPlan(v_dfes<Mesh>** const& ppSrc,
                                           v_dfes<Mesh>** const& ppDst, int outside)
{
    throwassert(ppSrc && *ppSrc && ppDst && *ppDst);
    v_dfes<Mesh>* pSrc = *ppSrc;
    v_dfes<Mesh>* pDst = *ppDst;
    const GFESpace<Mesh>* Vs = *pSrc;      // operator FESpace*
    const GFESpace<Mesh>* Vd = *pDst;
    throwassert(Vs && Vd);
    const DistributedMesh<Mesh>& Ds = dist(*Vs).DTh();
    const DistributedMesh<Mesh>& Dd = dist(*Vd).DTh();

    if (!sameComm(Ds.comm, Dd.comm))
        distributedError(Ds.comm, "transfer between distributed meshes on different communicators "
                  "(they must have the same ranks in the same order)");
    return buildTransferPlan(Ds, *Vs, Dd, *Vd, outside);
}

template<class Mesh, class R>
long interpolateDPlan(const TransferPlan<Mesh>** const& ppP,
                      KN<R>* const& uSrc, KN<R>* const& uDst)
{
    throwassert(ppP && *ppP && uSrc && uDst);
    const TransferPlan<Mesh>& P = **ppP;
    int bad = (uSrc->n != P.nSrcDof || uDst->n != P.nDstDof) ? 1 : 0;
    if (agreeOnStatus(bad, P.comm)) {
        distributedError(P.comm, "interpolateD(plan, u[], v[]) : outdated plan — "
                  "the FE spaces have changed size since transferPlan()");
    }
    applyTransferPlan(P, *uSrc, *uDst);
    return (long)P.path;
}

template<class Mesh>
long probeRawTransfer(const TransferPlan<Mesh>** const& ppP,
                      KN<long>* const& srcNumbering,
                      KN<long>* const& out)
{
    throwassert(ppP && *ppP && srcNumbering && out);
    const TransferPlan<Mesh>& P = **ppP;
    out->resize(5); *out = 0L; (*out)[3] = LONG_MAX; (*out)[4] = -1L;
    if (P.path != XFER_GENERAL) return (long)P.path;

    KN<long> globCat;
    exchangeRawOnPlan(P, *srcNumbering, -1L, globCat);
    for (long c = 0; c < globCat.n; ++c) {
        const long g = globCat[c];
        (*out)[0]++;
        if (g < 0) { (*out)[1]++; continue; }
        (*out)[3] = std::min((*out)[3], g);
        (*out)[4] = std::max((*out)[4], g);
    }
    return (long)P.path;
}

template<class Mesh>
long transferCoverage(const TransferPlan<Mesh>** const& ppP, KN<double>* const& out) {
    throwassert(ppP && *ppP && out);
    const TransferPlan<Mesh>& P = **ppP;
    out->resize(4);
    if (P.path == XFER_LOCAL) {
        (*out)[0] = 0; (*out)[1] = 0; (*out)[2] = 1.0; (*out)[3] = P.nDstDof;
        return (long)P.path;
    }
    const CoverStats s = coverageOf(P.cover);
    (*out)[0] = (double)s.nEmpty;
    (*out)[1] = (double)s.nPartial;
    (*out)[2] = s.vmin;
    (*out)[3] = (double)s.nRows;
    return (long)P.path;
}

template<class Mesh>
long interpolateMat(const TransferPlan<Mesh>** const & ppP, KN<long>* const& srcNumbering, Matrice_Creuse<double>* const& out, KN<double>* const& colNumbering) {
    throwassert(ppP && *ppP && srcNumbering && out && colNumbering);
    const TransferPlan<Mesh>& P = **ppP;
    int bad = (srcNumbering->n != P.nSrcDof) ? 1 : 0;
    if (agreeOnStatus(bad, P.comm)) {
        distributedError(P.comm, "interpolateMat(plan, srcNumbering[], A, colNumbering[]) : outdated plan — the source FE space has changed size since transferPlan()");
    }
    KN<long> colGlobal;
    MatriceMorse<double>* A = assembleTransferMatrix(P, *srcNumbering, colGlobal);
    out->A.master(A);

    colNumbering->resize(colGlobal.n);
    for (long k = 0; k <colGlobal.n; ++k) (*colNumbering)[k] = (double)colGlobal[k];
    return (long)P.path;
}

// interpolateMat on a temporary plan (see DistributedMesh.hpp): the matrix of Mat P = interpolateD(Uh, Vh)
template<class Mesh>
MatriceMorse<double>* interpolationMatrixD(const GFESpace<Mesh>& srcVh, const GFESpace<Mesh>& dstVh,
                                           const KN<long>& srcNumbering, KN<long>& colGlobal, const char* outside) {
    FF_DIST_FORWARD(FFH_interpolationMatrixD + ffDistMeshIndex<Mesh>(), interpolationMatrixD<Mesh>,
                    srcVh, dstVh, srcNumbering, colGlobal, outside);
    const int mode = outside ? parseTransferOutside(outside) : (int)transferOutsideMode;
    const DistributedMesh<Mesh>& Ds = dist(srcVh).DTh();
    const DistributedMesh<Mesh>& Dd = dist(dstVh).DTh();
    if (!sameComm(Ds.comm, Dd.comm))
        distributedError(Ds.comm, "interpolateD(Uh, Vh): distributed meshes on different communicators "
                  "(they must have the same ranks in the same order)");
    int bad = (srcVh.N != dstVh.N) ? 1 : (srcNumbering.n != srcVh.NbOfDF) ? 2 : 0;
    bad = agreeOnStatus(bad, Ds.comm);
    if (bad == 1) distributedError(Ds.comm, "interpolateD(Uh, Vh): the two fespaces have different numbers of components");
    if (bad) distributedError(Ds.comm, "interpolateD(Uh, Vh): the global numbering does not match the source fespace");
    TransferPlan<Mesh>* P = buildTransferPlan(Ds, srcVh, Dd, dstVh, mode);
    MatriceMorse<double>* A = nullptr;
    try { A = assembleTransferMatrix(*P, srcNumbering, colGlobal); }
    catch (...) { P->destroy(); throw; }
    P->destroy();
    return A;
}

template MatriceMorse<double>* interpolationMatrixD<Mesh3>(const GFESpace<Mesh3>&, const GFESpace<Mesh3>&, const KN<long>&, KN<long>&, const char*);
template MatriceMorse<double>* interpolationMatrixD<MeshS>(const GFESpace<MeshS>&, const GFESpace<MeshS>&, const KN<long>&, KN<long>&, const char*);
template MatriceMorse<double>* interpolationMatrixD<MeshL>(const GFESpace<MeshL>&, const GFESpace<MeshL>&, const KN<long>&, KN<long>&, const char*);
template MatriceMorse<double>* interpolationMatrixD<Mesh2>(const GFESpace<Mesh2>&, const GFESpace<Mesh2>&, const KN<long>&, KN<long>&, const char*);

template<class Mesh>
static bool sameDistributedSpace(const v_dfes<Mesh>* a, const GFESpace<Mesh>& Va, const v_dfes<Mesh>* b, const GFESpace<Mesh>& Vb) {
    if (&Va==&Vb) return true;
    return (&dist(Va).DTh() == &dist(Vb).DTh() && a->nbcperiodic == 0 && b->nbcperiodic == 0
            && Va.TFE.N() == 1 && Vb.TFE.N() == 1 && Va.TFE[0] == Vb.TFE[0]);
}

template<class Mesh, class R>
static void assignFEDistributed(FEbase<R, v_dfes<Mesh>>* dst, FEbase<R, v_dfes<Mesh>>* src){
    if (dst == src) {
        GFESpace<Mesh>* cur = **src->pVh; // current space rebuilt if Dmesh has changed
        if (!src->x( ) || (GFESpace<Mesh>*)src->Vh == cur) return; // already up to date or nothing to transfer
    }

    v_dfes<Mesh>* pS = *src->pVh; v_dfes<Mesh>* pD = *dst->pVh;
    ffassert(pS && pD);
    GFESpace<Mesh>* fS = *pS;
    ffassert(fS);
    pcommworld comm = dist(*fS).DTh().comm;

    if (pS->N != pD->N) distributedError(comm, "u = v: incompatible number of components");

    KN<R>* xs = src->x();
    if (!xs) {
        const GFESpace<Mesh>* V = src->newVh();
        *src = xs = new KN<R>(V->NbOfDF);
        *xs = R();
    }
    const GFESpace<Mesh>& VhS = (src->Vh) ? *src->Vh : *src->newVh();
    const GFESpace<Mesh>& VhD = *dst->newVh();
    int bad = (xs->N() != VhS.NbOfDF) ? 1 : 0;
    if (agreeOnStatus(bad, comm)) distributedError(comm, "u = v: inconsistent source FE function (values do not match its own fespace)");

    if (sameDistributedSpace(pS, VhS, pD, VhD)) {
        *dst = new KN<R>(*xs);
        return;
    }

    KN<R>* y = new KN<R>(VhD.NbOfDF);
    try { interpolateFE(VhS, *xs, VhD, *y, (int)transferOutsideMode); }
    catch (...) { delete y; throw; }
    *dst = y;
    return;
}

// c = c: a distributed FE function still on the previous mesh of its Dmesh variable (DTh = distribute(...) since its
// last assignment) transferred to the current one; nothing if it is up to date. Collective. Also used by the
// collective operations (int(DTh), varf -> Mat or rhs, formulas on DTh) for the functions found late (lgmesh3.cpp)
template<class Mesh, class R>
void refreshFEDistributed(FEbase<R, v_dfes<Mesh>>* fe) {
    typedef void (*Self)(FEbase<R, v_dfes<Mesh>>*);
    FF_DIST_FORWARD_T(FFH_refreshFEDistributed + 2*ffDistMeshIndex<Mesh>() + ffDistRIndex<R>(), Self, fe);
    assignFEDistributed<Mesh, R>(fe, fe);
}
template void refreshFEDistributed<Mesh3, double >(FEbase<double,  v_dfes<Mesh3>>*);
template void refreshFEDistributed<Mesh3, Complex>(FEbase<Complex, v_dfes<Mesh3>>*);
template void refreshFEDistributed<MeshS, double >(FEbase<double,  v_dfes<MeshS>>*);
template void refreshFEDistributed<MeshS, Complex>(FEbase<Complex, v_dfes<MeshS>>*);
template void refreshFEDistributed<MeshL, double >(FEbase<double,  v_dfes<MeshL>>*);
template void refreshFEDistributed<MeshL, Complex>(FEbase<Complex, v_dfes<MeshL>>*);
template void refreshFEDistributed<Mesh2, double >(FEbase<double,  v_dfes<Mesh2>>*);
template void refreshFEDistributed<Mesh2, Complex>(FEbase<Complex, v_dfes<Mesh2>>*);

// The finite element of the component c of Vh (scalar: one component), nullptr if it is not a scalar element
template<class Mesh>
static const GTypeOfFE<Mesh>* componentFE(const GFESpace<Mesh>& Vh, int c) {
    if (Vh.TFE.N() == Vh.N) return Vh.TFE[c]->N == 1 ? Vh.TFE[c] : nullptr;
    if (Vh.TFE.N() != 1) return nullptr;
    const GTypeOfFE<Mesh>* t = Vh.TFE[0];
    const int b = t->dim_which_sub_fem[c];
    const GTypeOfFE<Mesh>* sub = t->Sub_ToFE[b];
    return (sub && sub->N == 1) ? sub : nullptr;
}

// yD = the FE function xD of VhD (nullptr: zero) with its component cD replaced by the component cS of the FE function
// xS of VhS; VhS and VhD on the same local mesh: as the formula [..., 1.*uS, ...] (the component cS evaluated in the
// same triangle at the interpolation points of VhD), the other components unchanged (their own interpolation)
template<class Mesh, class R>
static void localComponent(const GFESpace<Mesh>& VhS, const KN<R>& xS, int cS, const GFESpace<Mesh>& VhD, const KN<R>* xD,
                           int cD, KN<R>& yD) {
    typedef typename Mesh::RdHat RdHat;
    ffassert(&VhS.Th == &VhD.Th && VhS.NbOfElements == VhD.NbOfElements);
    InterpolationMatrix<RdHat> ipmat(VhD);
    KNM<R> Vp(VhD.maxNbPtforInterpolation, VhD.N);
    KN<R> Vdf(VhD.MaxNbDFPerElement);
    yD.resize(VhD.NbOfDF);
    for (int t = 0; t < VhD.NbOfElements; ++t) {
        GFElement<Mesh> KD(VhD[t]), KS(VhS[t]);
        ipmat.set(KD);
        for (int p = 0; p < ipmat.np; ++p)
            for (int j = 0; j < VhD.N; ++j)
                Vp(p, j) = j == cD ? KS(ipmat.P[p], xS, cS, op_id) : xD ? KD(ipmat.P[p], *xD, j, op_id) : R();
        KD.Pi_h(Vp, Vdf, ipmat);
        for (int df = 0; df < KD.NbDoF(); ++df) yD[KD(df)] = Vdf[df];
    }
}

// b = a with a component of a vector FE function on one side (Wh1 a = T; a = u1; [u1, ...] of Wh, T its 4th
// component): the component, as the formula a = 1.*T: on the same Dmesh the local interpolation of this component;
// on another Dmesh the transfer of this component (through scalar spaces of its finite element on the two Dmesh)
template<class Mesh, class R>
static void assignComponentDistributed(FEbase<R, v_dfes<Mesh>>* dst, int cD, FEbase<R, v_dfes<Mesh>>* src, int cS) {
    GFESpace<Mesh>* fS = **src->pVh;
    ffassert(fS);
    pcommworld comm = dist(*fS).DTh().comm;
    refreshFEDistributed<Mesh, R>(src);    // a source still on the previous mesh of its Dmesh: c = c first
    const GFESpace<Mesh>& VhS = *src->newVh();
    const GFESpace<Mesh>& VhD = *dst->newVh();
    const KN<R>* xS0 = src->x();
    KN<R> zero;
    if (!xS0) { zero.resize(VhS.NbOfDF); zero = R(); xS0 = &zero; }
    const KN<R>& xS = *xS0;
    // the current values of the destination (the other components), if it is already on VhD
    const KN<R>* xD = (dst->x() && dst->Vh == &VhD && dst->x()->N() == VhD.NbOfDF) ? dst->x() : nullptr;
    int bad = (cS < 0 || cS >= VhS.N || cD < 0 || cD >= VhD.N) ? 1 : (xS.N() != VhS.NbOfDF) ? 2 : 0;
    bad = agreeOnStatus(bad, comm);
    if (bad == 1) distributedError(comm, "b = a: component out of range");
    if (bad) distributedError(comm, "b = a: inconsistent source FE function (values do not match its own fespace)");
    KN<R>* y = new KN<R>(VhD.NbOfDF);
    try {
        const DistributedMesh<Mesh>& DS = dist(VhS).DTh();
        const DistributedMesh<Mesh>& DD = dist(VhD).DTh();
        if (&DS == &DD) localComponent<Mesh, R>(VhS, xS, cS, VhD, xD, cD, *y);
        else {
            const GTypeOfFE<Mesh>* tfe = componentFE(VhD, cD);
            if (agreeOnStatus(tfe ? 0 : 1, comm))
                distributedError(comm, "b = a between two Dmesh: the component of the destination is not a scalar finite element");
            DGFESpace<Mesh> TS(DS, *tfe), TD(DD, *tfe);   // the scalar spaces of this element on the two Dmesh
            KN<R> xT(TS.NbOfDF), xU(TD.NbOfDF);
            localComponent<Mesh, R>(VhS, xS, cS, TS, nullptr, 0, xT);
            interpolateFE(TS, xT, TD, xU, (int)transferOutsideMode);
            localComponent<Mesh, R>(TD, xU, 0, VhD, xD, cD, *y);
        }
    }
    catch (...) { delete y; throw; }
    *dst = y;
}

template<class Mesh, class R>
static std::pair<FEbase<R, v_dfes<Mesh>>*, int>
setFEDistributed(const std::pair<FEbase<R, v_dfes<Mesh>>*, int>& dst, const std::pair<FEbase<R, v_dfes<Mesh>>*, int>& src) {
    if ((*src.first->pVh)->N != 1 || (*dst.first->pVh)->N != 1)// a component of a vector FE function: as b = 1.*a
        assignComponentDistributed<Mesh, R>(dst.first, dst.second, src.first, src.second);
    else
        assignFEDistributed<Mesh, R>(dst.first, src.first);
    return dst;
}

template<class Mesh, class R>
static FEbase<R, v_dfes<Mesh>>** initFEDistributed(FEbase<R, v_dfes<Mesh>>** const& p, v_dfes<Mesh>** const& a, const std::pair<FEbase<R, v_dfes<Mesh>>*, int>& src) {
    *p = new FEbase<R, v_dfes<Mesh>>(a);
    setFEDistributed<Mesh, R>(std::make_pair(*p, 0), src);
    return p;
}

template<class Mesh, class R>
class E_assignFEDistributed : public E_F0mps {
    typedef FEbase<R, v_dfes<Mesh>> FE;
    Expression dst, src;
public:
    E_assignFEDistributed(Expression d, Expression s) : dst(d), src(s) {}

    AnyType operator()(Stack s) const { 
        FE* d = *GetAny<FE**>((*dst)(s));
        FE* r = *GetAny<FE**>((*src)(s));
        assignFEDistributed<Mesh, R>(d, r); 
        return Nothing;
    }
    operator aType() const { return atype<void>(); }
};

template<class Mesh, class R>
Expression newAssignFEDistributed(Expression dst, Expression src) {
    typedef Expression (*Self)(Expression, Expression);
    FF_DIST_FORWARD_T(FFH_newAssignFEDistributed + 2*ffDistMeshIndex<Mesh>() + ffDistRIndex<R>(), Self, dst, src);
    return new E_assignFEDistributed<Mesh, R>(dst, src);
}

template Expression newAssignFEDistributed<Mesh3, double >(Expression, Expression);
template Expression newAssignFEDistributed<Mesh3, Complex>(Expression, Expression);
template Expression newAssignFEDistributed<MeshS, double >(Expression, Expression);
template Expression newAssignFEDistributed<MeshS, Complex>(Expression, Expression);
template Expression newAssignFEDistributed<MeshL, double >(Expression, Expression);
template Expression newAssignFEDistributed<MeshL, Complex>(Expression, Expression);
template Expression newAssignFEDistributed<Mesh2, double >(Expression, Expression);
template Expression newAssignFEDistributed<Mesh2, Complex>(Expression, Expression);



// transferOutside("zero" | "nearest"): the default of the option outside= of the transfers between distributed
// fespaces (also used by u2 = u1, which has no named parameter); returns the previous value
static string* setTransferOutside(Stack stack, string* const& v) {
    ffassert(v);
    const long prev = transferOutsideMode;
    transferOutsideMode = parseTransferOutside(*v);
    return Add2StackOfPtr2Free(stack, newstring(transferOutsideName(prev)));
}

// the value of the named parameter outside= (nullptr: the default set by transferOutside)
static int outsideArg(Expression e, Stack stack) {
    if (!e) return (int)transferOutsideMode;
    string* v = GetAny<string*>((*e)(stack));
    ffassert(v);
    return parseTransferOutside(*v);
}

// transferPlan(Uh, Vh, outside = "zero" | "nearest")
template<class Mesh>
class TransferPlanOp : public OneOperator {
public:
    typedef const TransferPlan<Mesh>* TP;
    typedef v_dfes<Mesh>** PF;
    class Op : public E_F0mps {
    public:
        Expression a, b;
        static const int n_name_param = 1;
        static basicAC_F0::name_and_type name_param[];
        Expression nargs[n_name_param];
        Op(const basicAC_F0& args, Expression aa, Expression bb) : a(aa), b(bb) { args.SetNameParam(n_name_param, name_param, nargs); }
        AnyType operator()(Stack s) const {
            const int mode = outsideArg(nargs[0], s);
            PF pa = GetAny<PF>((*a)(s));
            PF pb = GetAny<PF>((*b)(s));
            return SetAny<TP>(Add2StackOfPtr2FreeRC(s, makeTransferPlan<Mesh>(pa, pb, mode)));
        }
        operator aType() const { return atype<TP>(); }
    };
    TransferPlanOp() : OneOperator(atype<TP>(), atype<PF>(), atype<PF>()) {}
    E_F0* code(const basicAC_F0& args) const { return new Op(args, t[0]->CastTo(args[0]), t[1]->CastTo(args[1])); }
};
template<class Mesh>
basicAC_F0::name_and_type TransferPlanOp<Mesh>::Op::name_param[] = {{"outside", &typeid(string*)}};

// interpolateD(Uh, u[], Vh, v[], outside = "zero" | "nearest")
template<class Mesh, class R>
class InterpolateDOp : public OneOperator {
public:
    typedef v_dfes<Mesh>** PF;
    class Op : public E_F0mps {
    public:
        Expression a, u, b, v;
        static const int n_name_param = 1;
        static basicAC_F0::name_and_type name_param[];
        Expression nargs[n_name_param];
        Op(const basicAC_F0& args, Expression aa, Expression uu, Expression bb, Expression vv)
            : a(aa), u(uu), b(bb), v(vv) { args.SetNameParam(n_name_param, name_param, nargs); }
        AnyType operator()(Stack s) const {
            const int mode = outsideArg(nargs[0], s);
            PF pa = GetAny<PF>((*a)(s));
            KN<R>* pu = GetAny<KN<R>*>((*u)(s));
            PF pb = GetAny<PF>((*b)(s));
            KN<R>* pv = GetAny<KN<R>*>((*v)(s));
            return SetAny<long>(interpolateD<Mesh, R>(pa, pu, pb, pv, mode));
        }
        operator aType() const { return atype<long>(); }
    };
    InterpolateDOp() : OneOperator(atype<long>(), atype<PF>(), atype<KN<R>*>(), atype<PF>(), atype<KN<R>*>()) {}
    E_F0* code(const basicAC_F0& args) const {
        return new Op(args, t[0]->CastTo(args[0]), t[1]->CastTo(args[1]), t[2]->CastTo(args[2]), t[3]->CastTo(args[3]));
    }
};
template<class Mesh, class R>
basicAC_F0::name_and_type InterpolateDOp<Mesh, R>::Op::name_param[] = {{"outside", &typeid(string*)}};

static void registerTransferGlobals() {
        static bool done = false;
        if (done) return;
        done = true;
        Global.New("transferTolN", CPValue<double>(transferTolN));
        Global.New("transferTolT", CPValue<double>(transferTolT));
        Global.New("transferOccupancy", CPValue<long>(transferOccupancy));
        Global.Add("transferOutside", "(", new OneOperator1s_<string*, string*>(setTransferOutside));
    }

template<class Mesh>
void registerTransferInterpolateOps() {
    FF_DIST_FORWARD(FFH_registerTransferInterpolateOps + ffDistMeshIndex<Mesh>(), registerTransferInterpolateOps<Mesh>);
    registerTransferGlobals();
    typedef const DistributedMesh<Mesh>** DMP;
    Global.Add("overlapRankPairs", "(",
        new OneOperator4_<long, DMP, DMP, KN<long>*, KN<long>*>(overlapRankPairs<Mesh>));
    Global.Add("transferFragmentCounts", "(",
        new OneOperator4_<long, DMP, DMP, KN<long>*, KN<long>*>(transferFragmentCounts<Mesh>));
    Global.Add("transferP1", "(",
        new OneOperator4_<long, DMP, KN<double>*, DMP, KN<double>*>(transferP1<Mesh>));
    Global.Add("interpolateD", "(", new InterpolateDOp<Mesh, double>);
    Global.Add("interpolateD", "(", new InterpolateDOp<Mesh, Complex>);

    typedef const TransferPlan<Mesh>*  TP;
    typedef const TransferPlan<Mesh>** TPP;

    TheOperators->Add("<-", new OneOperator2_<TP*, TP*, TP>(&set_copy_incr));
    TheOperators->Add("=",  new OneOperator2 <TP*, TP*, TP>(&set_eqdestroy_incr));

    Global.Add("transferPlan", "(", new TransferPlanOp<Mesh>);

    Global.Add("interpolateD", "(",
        new OneOperator3_<long, TPP, KN<double>*,  KN<double>* >(interpolateDPlan<Mesh,double>));
    Global.Add("interpolateD", "(",
        new OneOperator3_<long, TPP, KN<Complex>*, KN<Complex>*>(interpolateDPlan<Mesh,Complex>));

    Global.Add("probeRawTransfer", "(",
        new OneOperator3_<long, TPP, KN<long>*, KN<long>*>(probeRawTransfer<Mesh>));

    Global.Add("transferCoverage", "(",
        new OneOperator2_<long, TPP, KN<double>*>(transferCoverage<Mesh>));

    Global.Add("interpolateMat", "(",
        new OneOperator4_<long, TPP, KN<long>*, Matrice_Creuse<double>*, KN<double>*>(
            interpolateMat<Mesh>));

    typedef FEbase<double, v_dfes<Mesh>>* pdfRbase; typedef std::pair<pdfRbase, int> pdfR;
    typedef FEbase<Complex, v_dfes<Mesh>>* pdfCbase; typedef std::pair<pdfCbase, int> pdfC;

    TheOperators->Add("=",
        new OneOperator2_<pdfR, pdfR, pdfR>(setFEDistributed<Mesh, double>),
        new OneOperator2_<pdfC, pdfC, pdfC>(setFEDistributed<Mesh, Complex>));
    TheOperators->Add("<-",
        new OneOperator3_<pdfRbase*, pdfRbase*, v_dfes<Mesh>**, pdfR>(initFEDistributed<Mesh, double>),
        new OneOperator3_<pdfCbase*, pdfCbase*, v_dfes<Mesh>**, pdfC>(initFEDistributed<Mesh, Complex>));
}

template void registerTransferInterpolateOps<Mesh3>();
template void registerTransferInterpolateOps<MeshS>();
template void registerTransferInterpolateOps<MeshL>();
template void registerTransferInterpolateOps<Mesh2>();

#if defined(FF_DIST_HOOKS) && defined(PARALLELE)
// FreeFem++-mpi.exe: store the MPI versions of this file in the hook table of libff.dll
// (see FF_DIST_HOOKS in DistributedMesh.hpp), at static initialization, before main.
template<class Mesh> static void ffDistRegisterTransfer() {
  const int m = ffDistMeshIndex<Mesh>();
  ffDistSet(FFH_registerTransferInterpolateOps + m, &registerTransferInterpolateOps<Mesh>);
  ffDistSet(FFH_newAssignFEDistributed + 2*m + ffDistRIndex<double>(), &newAssignFEDistributed<Mesh, double>);
  ffDistSet(FFH_newAssignFEDistributed + 2*m + ffDistRIndex<Complex>(), &newAssignFEDistributed<Mesh, Complex>);
  ffDistSet(FFH_interpolationMatrixD + m, &interpolationMatrixD<Mesh>);
  ffDistSet(FFH_refreshFEDistributed + 2*m + ffDistRIndex<double>(), &refreshFEDistributed<Mesh, double>);
  ffDistSet(FFH_refreshFEDistributed + 2*m + ffDistRIndex<Complex>(), &refreshFEDistributed<Mesh, Complex>);
}
static struct FFDistRegisterTransferInterpolate {
  FFDistRegisterTransferInterpolate() {
    ffDistRegisterTransfer<Mesh3>();
    ffDistRegisterTransfer<MeshS>();
    ffDistRegisterTransfer<MeshL>();
    ffDistRegisterTransfer<Mesh2>();
  }
} ffDistRegisterTransferInterpolate;
#endif
