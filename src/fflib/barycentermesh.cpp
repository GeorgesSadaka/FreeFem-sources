/****************************************************************************/
/* This file is part of FreeFEM.                                            */
/*                                                                          */
/* FreeFEM is free software: you can redistribute it and/or modify          */
/* it under the terms of the GNU Lesser General Public License as           */
/* published by the Free Software Foundation, either version 3 of           */
/* the License, or (at your option) any later version.                      */
/*                                                                          */
/* FreeFEM is distributed in the hope that it will be useful,               */
/* but WITHOUT ANY WARRANTY; without even the implied warranty of           */
/* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            */
/* GNU Lesser General Public License for more details.                      */
/*                                                                          */
/* You should have received a copy of the GNU Lesser General Public License */
/* along with FreeFEM. If not, see <http://www.gnu.org/licenses/>.          */
/****************************************************************************/
// barycentermesh: the mesh of the barycenters of the cells of a mesh (meshL, mesh, mesh3, meshS), for the coupling of
// the finite volumes (P0 on Th) and of the finite elements (P1 on Th1 = barycentermesh(Th)); splitpbface (mesh3): no
// tetrahedron with 2 faces on the border. In the kernel of FreeFEM (Load_Init_barycentermesh, called by msh3_Load_Init);
// the Delaunay triangulation in 3D: TetGen, in the plugin tetgen (loaded by barycentermesh when it is needed)

#include "ff++.hpp"
#include "AFunction_ext.hpp"
#include "AFunction.hpp"
#include "lgmesh3.hpp"
#include "fvdualmesh.hpp"    // the two classes of 2D meshes in the same templates (Mesh2dNbe, Mesh2dBe, Mesh2dAdj, Mesh2dNew)
#include <algorithm>
#include <array>
#include <climits>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

typedef double R;

namespace Fem2D {// the Delaunay triangulation of buildmesh (src/femlib/mshptg.cpp)
int mshptg8_(double *cr, double *h, long *c, long *nu, long *nbs, long nbsmx, long *tri, long *arete, long nba,
             long *sd, long nbsd, long *reft, long *nbt, double coef, double puis, long *err);
}

// P out of Th: Th.Find first (fast), but its answer "outside" is not sure on a mesh which is not convex (a mesh with
// a hole, the frame of cells along the periodic sides of a process: the walk stops on a border), so "outside" is
// checked on all the triangles of Th (as PointInMesh3 in 3d)
static bool OutOfMesh2(const Mesh2 &Th, const R2 &P)
{
    R2 Phat;
    bool outside;
    Th.Find(P, Phat, outside);
    if (!outside) return false;
    for (int k = 0; k < Th.nt; ++k)
    {
        const R2 A = Th[k][0], B = Th[k][1], C = Th[k][2];
        const double d = det(A, B, C), eps = 1e-10*fabs(d);
        if (det(P, B, C) >= -eps && det(A, P, C) >= -eps && det(A, B, P) >= -eps) return false;
    }
    return true;
}

// barycentermesh(Th): the mesh Th1 whose vertices are the barycenters of the triangles of Th (the vertex i of Th1:
// the barycenter of the triangle i of Th), for the coupling of the finite volumes (P0 on Th) and of the finite elements
// (P1 on Th1) of freevol_bbm2d.edp: the values of a P0 function of Th are the values of a P1 function of Th1, in the
// same order. The Delaunay triangulation of the barycenters and of the vertices of the border of Th, the edges of the
// border of Th kept (mshptg, as buildmesh), then only the triangles with their 3 vertices among the barycenters (the
// triangles with a vertex on the border removed: OrderVF + trunc); the triangles of Th1: label 0. The labels of the
// border of Th1 (trunc(..., flabel=labelP0)): labelP0, P0 on Th, = the label of the border edge of Th for the cells
// with an edge on the border and for their neighbours (the cells on the border last); the label of an edge of the
// border of Th1 = labelP0 at its middle; the middle in a cell without label (not on the border, not a neighbour):
// the label of the nearest edge of the border of Th.
// The internal border edges of Th (2 triangles) are not on the border: Th1 goes through them.
// A barycenter in no triangle of Th1 (a triangle of Th with 2 edges on the border, a mesh after adaptmesh): the
// vertices of the border of its Delaunay triangles are removed from the points and the triangulation is done again;
// error if it is still in no triangle
static const Mesh2 *BarycenterMesh(const Mesh2 *const &pTh)
{
    const Mesh2 &Th = *pTh;
    const int Thneb = Mesh2dNbe(Th);
    const int nt = Th.nt;
    // the edges of the border of Th: not the internal border edges (an edge of 2 triangles: an interface between 2
    // regions, an old interface between the processes in a local mesh of a domain decomposition)
    vector<int> tb;
    for (int i = 0; i < Thneb; ++i)
    {
        int e, k = Th.BoundaryElement(i, e), ee = e, kk = Mesh2dAdj(Th, k, ee);
        if (kk == k || kk < 0) tb.push_back(i);
    }
    // the points: the barycenters (0..nt-1), then the vertices of the border of Th still in the triangulation
    vector<bool> isb(Th.nv, false), active(Th.nv, true);
    for (int i : tb) for (int j = 0; j < 2; ++j) isb[Th(Mesh2dBe(Th, i)[j])] = true;
    long *nu = 0;
    vector<int> kept;
    for (int iter = 0; ; ++iter)
    {
        KN<int> bv(Th.nv); bv = -1;
        vector<int> bpt;
        for (int v = 0; v < Th.nv; ++v) if (isb[v] && active[v]) { bv[v] = nt + bpt.size(); bpt.push_back(v); }
        long nbs = nt + bpt.size(), nba = 0;
        double *cr = new double[2*nbs + 2], *h = new double[nbs];
        for (int k = 0; k < nt; ++k) { R2 G = (R2(Th[k][0]) + R2(Th[k][1]) + R2(Th[k][2]))/3.; cr[2*k] = G.x; cr[2*k+1] = G.y; }
        for (size_t q = 0; q < bpt.size(); ++q) { cr[2*(nt+q)] = Th(bpt[q]).x; cr[2*(nt+q)+1] = Th(bpt[q]).y; }
        for (long i = 0; i < nbs; ++i) h[i] = 1;
        long *arete = new long[2*Thneb + 2];// the edges of the border of Th (kept in the triangulation)
        for (int i : tb)
        {
            const int a = bv[Th(Mesh2dBe(Th, i)[0])], b = bv[Th(Mesh2dBe(Th, i)[1])];
            if (a >= 0 && b >= 0) { arete[2*nba] = a + 1; arete[2*nba+1] = b + 1; nba++; }
        }
        long nbtmax = 2*nbs, nbsd = -1, nbt = 0, err = 0;
        long *sd = new long[2]; sd[0] = -1; sd[1] = 0;
        long *c = new long[2*nbs], *tri = new long[4*nbs + 2], *reft = new long[nbtmax];
        delete [] nu;
        nu = new long[6*nbtmax];
        mshptg8_(cr, h, c, nu, &nbs, nbs, tri, arete, nba, sd, nbsd, reft, &nbt, .25, .75, &err);
        delete [] cr; delete [] h; delete [] arete; delete [] sd; delete [] c; delete [] tri; delete [] reft;
        if (err || nbt == 0) { delete [] nu; ExecError("barycentermesh: the Delaunay triangulation failed (mshptg)"); }
        // the triangles of Th1: the 3 vertices among the barycenters, the barycenter of the triangle in Th
        kept.clear();
        KN<int> used(nt); used = 0;
        for (long i = 0; i < nbt; ++i)
        {
            int a = nu[3*i] - 1, b = nu[3*i+1] - 1, d = nu[3*i+2] - 1;
            if (a >= nt || b >= nt || d >= nt) continue;// a vertex on the border of Th
            R2 Ga = (R2(Th[a][0]) + R2(Th[a][1]) + R2(Th[a][2]))/3., Gb = (R2(Th[b][0]) + R2(Th[b][1]) + R2(Th[b][2]))/3.,
               Gd = (R2(Th[d][0]) + R2(Th[d][1]) + R2(Th[d][2]))/3., G = (Ga + Gb + Gd)/3.;
            if (OutOfMesh2(Th, G)) continue;// out of Th (Th not convex)
            kept.push_back(i);
            used[a]++; used[b]++; used[d]++;
        }
        // a barycenter in no triangle (all its triangles with a vertex of the border: a triangle of Th with 2 edges
        // on the border, a mesh after adaptmesh, ...): these vertices of the border are removed from the points and
        // the triangulation is done again
        int nlost = 0, first = -1, nrem = 0;
        for (int k = 0; k < nt; ++k) if (used[k] == 0) { nlost++; if (first < 0) first = k; }
        if (nlost == 0) break;
        for (long i = 0; i < nbt; ++i)
        {
            const int q[3] = {int(nu[3*i] - 1), int(nu[3*i+1] - 1), int(nu[3*i+2] - 1)};
            bool lost = false;
            for (int j = 0; j < 3; ++j) if (q[j] < nt && used[q[j]] == 0) lost = true;
            if (!lost) continue;
            for (int j = 0; j < 3; ++j) if (q[j] >= nt && active[bpt[q[j] - nt]]) { active[bpt[q[j] - nt]] = false; nrem++; }
        }
        if (verbosity > 1)
            cout << "  barycentermesh: " << nlost << " barycenters in no triangle, " << nrem << " vertices of the border removed from the triangulation" << endl;
        if (nrem == 0 || iter > 50)
        {
            R2 G = (R2(Th[first][0]) + R2(Th[first][1]) + R2(Th[first][2]))/3.;
            delete [] nu;
            cerr << "  barycentermesh: the barycenter (" << G.x << ", " << G.y << ") of the triangle " << first
                 << " of Th is in no triangle of Th1" << endl;
            ExecError("barycentermesh: a barycenter in no triangle (a triangle of Th with 2 edges on the border? buildmesh(..., splitpbedge=1))");
        }
    }
    // labelP0: the labels of the border of Th on the cells on the border and on their neighbours
    const long nolabel = LONG_MIN;
    KN<long> labelP0(nt); labelP0 = nolabel;
    for (int i : tb)
    {
        int e, k = Th.BoundaryElement(i, e);
        for (int j = 0; j < 3; ++j) { int jj = j, kk = Mesh2dAdj(Th, k, jj); if (kk >= 0) labelP0[kk] = Mesh2dBe(Th, i).lab; }
    }
    for (int i : tb) { int e, k = Th.BoundaryElement(i, e); labelP0[k] = Mesh2dBe(Th, i).lab; }
    // the mesh: the vertices (the barycenters, in the order of the triangles of Th), the triangles, the border (the
    // edges of one triangle, oriented as in the triangle)
    vector<R2> v(nt);
    vector<long> vlab(nt, 0L), t, tlab, be, belab;
    for (int k = 0; k < nt; ++k) v[k] = (R2(Th[k][0]) + R2(Th[k][1]) + R2(Th[k][2]))/3.;
    int nt1 = kept.size();
    map< pair<int,int>, int > edges;// the number of triangles of each edge
    map< pair<int,int>, pair<int,int> > oriented;// the edge oriented as in its (last) triangle
    for (int q = 0; q < nt1; ++q)
    {
        long i = kept[q];
        int iv[3] = {int(nu[3*i] - 1), int(nu[3*i+1] - 1), int(nu[3*i+2] - 1)};
        for (int e = 0; e < 3; ++e) t.push_back(iv[e]);
        tlab.push_back(0);
        for (int e = 0; e < 3; ++e)
        {
            int a = iv[(e+1)%3], b = iv[(e+2)%3];
            pair<int,int> ab = make_pair(min(a,b), max(a,b));
            edges[ab]++; oriented[ab] = make_pair(a, b);
        }
    }
    delete [] nu;
    int nbe1 = 0;
    for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end(); ++e)
        if (e->second == 1)
        {
            int a = oriented[e->first].first, b = oriented[e->first].second;
            R2 M = (v[a] + v[b])/2., Phat;// the middle of the edge
            bool outside;
            const Mesh2::Element *K = Th.Find(M, Phat, outside);
            long lab = labelP0[Th(K)];
            if (lab == nolabel)// the label of the nearest edge of the border of Th
            {
                double dmin = 1e300;
                for (int i : tb)
                {
                    R2 A(Mesh2dBe(Th, i)[0]), AB(A, Mesh2dBe(Th, i)[1]), AM(A, M);
                    double s = max(0., min(1., (AM, AB)/(AB, AB)));
                    R2 D = AM - s*AB;
                    double d = (D, D);
                    if (d < dmin) { dmin = d; lab = Mesh2dBe(Th, i).lab; }
                }
            }
            be.push_back(a); be.push_back(b); belab.push_back(lab);
            nbe1++;
        }
    Mesh2 *pTh1 = Mesh2dNew((const Mesh2 *) 0, v, vlab, t, tlab, be, belab);
    if (verbosity > 1) cout << "  barycentermesh: " << nt << " vertices, " << nt1 << " triangles, " << nbe1 << " border edges" << endl;
    return pTh1;
}

// ---------------------------------------------------------------------------------------------------------------------
// barycentermesh(Th, addborder=1): the same mesh with the border of Th: the vertices are the barycenters of the triangles
//   of Th (0..nt-1: the vertex i is still the barycenter of the triangle i), then the vertices of the border of Th
//   (nt, nt+1, ...), the triangles of the Delaunay triangulation which keeps the edges of the border of Th (in Th:
//   Th not convex), so Th1 covers Th and its border is the border of Th, with its labels. For the finite elements
//   with conditions on the true border (a wall: u = 0 at the vertices of the wall, not at the barycenters of the
//   cells of the border); the vertices of the border belong to no cell (no mass in a lumped mass matrix of the cells).
static const Mesh2 *BarycenterMeshBorder(const Mesh2 *const &pTh)
{
    const Mesh2 &Th = *pTh;
    const int Thneb = Mesh2dNbe(Th);
    const int nt = Th.nt;
    vector<int> tb;// the edges of the border of Th (not the internal border edges)
    for (int i = 0; i < Thneb; ++i)
    {
        int e, k = Th.BoundaryElement(i, e), ee = e, kk = Mesh2dAdj(Th, k, ee);
        if (kk == k || kk < 0) tb.push_back(i);
    }
    vector<bool> isb(Th.nv, false);
    for (int i : tb) for (int j = 0; j < 2; ++j) isb[Th(Mesh2dBe(Th, i)[j])] = true;
    KN<int> bv(Th.nv); bv = -1;
    vector<int> bpt;
    for (int v = 0; v < Th.nv; ++v) if (isb[v]) { bv[v] = nt + bpt.size(); bpt.push_back(v); }
    long nbs = nt + bpt.size(), nba = 0;
    vector<R2> P(nbs);
    for (int k = 0; k < nt; ++k) P[k] = (R2(Th[k][0]) + R2(Th[k][1]) + R2(Th[k][2]))/3.;
    for (size_t q = 0; q < bpt.size(); ++q) P[nt+q] = R2(Th(bpt[q]).x, Th(bpt[q]).y);
    double *cr = new double[2*nbs + 2], *h = new double[nbs];
    for (long i = 0; i < nbs; ++i) { cr[2*i] = P[i].x; cr[2*i+1] = P[i].y; h[i] = 1; }
    long *arete = new long[2*Thneb + 2];// the edges of the border of Th (kept in the triangulation)
    for (int i : tb) { arete[2*nba] = bv[Th(Mesh2dBe(Th, i)[0])] + 1; arete[2*nba+1] = bv[Th(Mesh2dBe(Th, i)[1])] + 1; nba++; }
    long nbtmax = 2*nbs, nbsd = -1, nbt = 0, err = 0;
    long *sd = new long[2]; sd[0] = -1; sd[1] = 0;
    long *c = new long[2*nbs], *tri = new long[4*nbs + 2], *reft = new long[nbtmax], *nu = new long[6*nbtmax];
    mshptg8_(cr, h, c, nu, &nbs, nbs, tri, arete, nba, sd, nbsd, reft, &nbt, .25, .75, &err);
    delete [] cr; delete [] h; delete [] arete; delete [] sd; delete [] c; delete [] tri; delete [] reft;
    if (err || nbt == 0) { delete [] nu; ExecError("barycentermesh: the Delaunay triangulation failed (mshptg)"); }
    vector<long> kept;// the triangles in Th
    KN<int> used(nt); used = 0;
    map< pair<int,int>, int > edges;// the number of kept triangles of each edge
    for (long i = 0; i < nbt; ++i)
    {
        const int q[3] = {int(nu[3*i] - 1), int(nu[3*i+1] - 1), int(nu[3*i+2] - 1)};
        R2 G = (P[q[0]] + P[q[1]] + P[q[2]])/3.;
        if (OutOfMesh2(Th, G)) continue;// out of Th (Th not convex)
        {// flat: 3 aligned vertices of the border (a straight part of the border made of several edges, ex. a border
         // between processes along the diagonals of a structured mesh), out of Th (its center on the border); the
         // vertices of the mesh are aligned up to the rounding of the mesh generator only, the Delaunay triangulation
         // then makes slivers, some of them inverted: flat if its height is less than 1e-6 times its longest edge
            const double ar = det(P[q[0]], P[q[1]], P[q[2]]);
            const R2 E0 = P[q[1]] - P[q[0]], E1 = P[q[2]] - P[q[0]];
            const R2 E2 = P[q[2]] - P[q[1]];
            if (fabs(ar) <= 1e-6*max(max((E0,E0),(E1,E1)),(E2,E2))) continue;
        }
        kept.push_back(i);
        for (int j = 0; j < 3; ++j)
        {
            if (q[j] < nt) used[q[j]]++;
            const int a = q[(j+1)%3], b = q[(j+2)%3];
            edges[make_pair(min(a,b), max(a,b))]++;
        }
    }
    for (int k = 0; k < nt; ++k)
        if (used[k] == 0) { delete [] nu; ExecError("barycentermesh (addborder=1): a barycenter in no triangle of Th1"); }
    const vector<R2> &v = P;
    vector<long> vlab(nbs), t, be, belab;
    for (long i = 0; i < nbs; ++i) vlab[i] = i < nt ? 0 : Th(bpt[i-nt]).lab;
    const int nt1 = kept.size();
    vector<long> tlab(nt1, 0L);
    for (int q = 0; q < nt1; ++q) for (int j = 0; j < 3; ++j) t.push_back(nu[3*kept[q]+j] - 1);
    delete [] nu;
    // the border: the edges of the border of Th (each one in one triangle of Th1), no other edge in one triangle
    int n1 = 0;
    for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end(); ++e) if (e->second == 1) n1++;
    int nbe1 = 0;
    for (int i : tb)
    {
        const int a = bv[Th(Mesh2dBe(Th, i)[0])], b = bv[Th(Mesh2dBe(Th, i)[1])];
        map< pair<int,int>, int >::const_iterator e = edges.find(make_pair(min(a,b), max(a,b)));
        if (e == edges.end() || e->second != 1) ExecError("barycentermesh (addborder=1): an edge of the border of Th is not an edge of Th1");
        be.push_back(a); be.push_back(b); belab.push_back(Mesh2dBe(Th, i).lab);
        nbe1++;
    }
    if (n1 != nbe1)
    {// the edges in one triangle which are not on the border of Th (the first ones), to find the reason
        set< pair<int,int> > sb;
        for (int i : tb) { const int a = bv[Th(Mesh2dBe(Th, i)[0])], b = bv[Th(Mesh2dBe(Th, i)[1])]; sb.insert(make_pair(min(a,b), max(a,b))); }
        int nshown = 0;
        for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end() && nshown < 8; ++e)
            if (e->second == 1 && !sb.count(e->first))
            {
                const int a = e->first.first, b = e->first.second;
                cerr.precision(17);
                cerr << "  barycentermesh: the edge (" << v[a].x << ", " << v[a].y << ")" << (a < nt ? " [barycenter]" : " [border]")
                     << " - (" << v[b].x << ", " << v[b].y << ")" << (b < nt ? " [barycenter]" : " [border]")
                     << " is in one triangle of Th1 only" << endl;
                nshown++;
            }
        cerr << "  barycentermesh: " << n1 << " edges in one triangle, " << nbe1 << " edges on the border of Th, " << nt1
             << " triangles kept of " << nbt << endl;
        ExecError("barycentermesh (addborder=1): Th1 does not cover Th (edges in one triangle which are not on the border)");
    }
    Mesh2 *pTh1 = Mesh2dNew((const Mesh2 *) 0, v, vlab, t, tlab, be, belab);
    if (verbosity > 1) cout << "  barycentermesh (addborder=1): " << nbs << " vertices (" << nt << " barycenters), " << nt1 << " triangles, " << nbe1 << " border edges" << endl;
    return pTh1;
}

// barycentermesh(Th3), splitpbface(Th3): the 3D versions
// mesh3 Th1 = barycentermesh(Th);
//   the vertex i of Th1 = the barycenter of the tetrahedron i of Th: the values of a P0 function of Th are the values
//   of a P1 function of Th1, in the same order (the coupling finite volumes P0 on Th / finite elements P1 on Th1, as
//   barycentermesh(Th) in 2D). The tetrahedra of Th1: label 0; the border of Th1: the label of the nearest border
//   triangle of Th.
//   2 constructions:
//   1) the dual cells (the connectivity of Th, no Delaunay triangulation): exact on the structured meshes (cube),
//      where the barycenters are on common spheres (flat tetrahedra with a Delaunay triangulation); kept if every
//      dual cell is cut in tetrahedra of positive volume;
//   2) otherwise (the meshes without structure: dual cells not convex): the Delaunay triangulation (TetGen) of the
//      barycenters and of the vertices of the border of Th, then only the tetrahedra with their 4 vertices among the
//      barycenters, in Th (Th not convex) and not flat; done again without the vertices of the border around a
//      barycenter in no tetrahedron. TetGen is not in the kernel: the plugin tetgen is loaded by barycentermesh.
//   barycentermesh(Th, method): 0 (default) and 2: 2) (it does not depend on the numbering of Th), 1: only 1)
//   A barycenter in no tetrahedron of Th1: error.
// mesh3 Th = splitpbface(Th);  no tetrahedron with 2 faces on the border (the 3D version of buildmesh(...,
//   splitpbedge=1)): each tetrahedron with 2 faces or more on the border is cut in 4 by its barycenter; the condition
//   on Th for barycentermesh (a warning otherwise)

// the Delaunay triangulation of np points (xyz: 3*np coordinates) -> the 4 vertices of each tetrahedron in tets, the
// number of points of the triangulation returned; given by the plugin tetgen when it is loaded (TetGen is not in the
// kernel)
int (*ffDelaunay3d)(int np, const double *xyz, std::vector<int> &tets) = 0;
void ffSetDelaunay3d(int (*f)(int, const double *, std::vector<int> &)) { ffDelaunay3d = f; }
extern bool load(string ss);// src/fflib/load.cpp

// the label of a triangle of the border of Th1 (the barycenters k of 3 tetrahedra of Th, its center M): the label of
// the nearest border triangle of Th, among the ones of the vertices of these 3 tetrahedra (all of them if none)
static long NearestBorderLabel(const Mesh3 &Th, const vector< vector<int> > &bf, const int *k, const R3 &M)
{
    double dmin = 1e300; long lab = 0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
        {
            const vector<int> &F = bf[Th(k[i], j)];
            for (size_t q = 0; q < F.size(); ++q)
            {
                const Mesh3::BorderElement &B = Th.be(F[q]);
                R3 D = (R3(B[0]) + R3(B[1]) + R3(B[2]))/3. - M;
                double d = (D, D);
                if (d < dmin) { dmin = d; lab = B.lab; }
            }
        }
    if (dmin < 1e300) return lab;
    for (int i = 0; i < Th.nbe; ++i)
    {
        const Mesh3::BorderElement &B = Th.be(i);
        R3 D = (R3(B[0]) + R3(B[1]) + R3(B[2]))/3. - M;
        double d = (D, D);
        if (d < dmin) { dmin = d; lab = B.lab; }
    }
    return lab;
}

// a polygon of barycenters (the points poly of G, around the axis e: the edge of Th, or the normal to the border) cut
// in triangles, seen in projection along e: from one vertex (the largest smallest area, all > 0), otherwise ear by ear
// (the largest ear without other vertex inside); the result depends only on the polygon (the same in the 2 dual cells)
static void CutPolygon(const vector<R3> &G, vector<int> poly, R3 e, vector< std::array<int, 3> > &out)
{
    typedef std::array<int, 3> Tri;
    const int m = poly.size();
    if (m < 3) return;
    std::rotate(poly.begin(), std::min_element(poly.begin(), poly.end()), poly.end());
    auto area = [&](int a, int b, int c) { return (((G[b] - G[a])^(G[c] - G[a])), e); };
    double tot = 0;
    for (int i = 1; i + 1 < m; ++i) tot += area(poly[0], poly[i], poly[i+1]);
    if (tot < 0) { e = -e; tot = -tot; }
    const double eps = 1e-10*tot;
    int sb = -1; double abest = eps;
    for (int st = 0; st < m; ++st)
    {
        double amin = 1e300;
        for (int i = 1; i + 1 < m; ++i) amin = min(amin, area(poly[st], poly[(st+i)%m], poly[(st+i+1)%m]));
        if (amin > abest*(1 + 1e-8)) { abest = amin; sb = st; }
    }
    if (sb >= 0)
    {
        for (int i = 1; i + 1 < m; ++i) { Tri T = {{poly[sb], poly[(sb+i)%m], poly[(sb+i+1)%m]}}; out.push_back(T); }
        return;
    }
    vector<int> P(poly);
    while (P.size() > 3)
    {
        const int n = P.size();
        int ib = -1; double ab = -1e300;
        for (int pass = 0; pass < 2 && ib < 0; ++pass)// the second pass: any ear (no valid one)
            for (int i = 0; i < n; ++i)
            {
                const int a = P[(i+n-1)%n], b = P[i], c = P[(i+1)%n];
                double ar = area(a, b, c);
                bool ok = pass == 1 || ar > eps;
                for (int j = 0; j < n && ok && pass == 0; ++j)
                {
                    const int w = P[j];
                    if (w == a || w == b || w == c) continue;
                    if (area(a, b, w) > eps && area(b, c, w) > eps && area(c, a, w) > eps) ok = false;
                }
                if (ok && ar > ab) { ab = ar; ib = i; }
            }
        Tri T = {{P[(ib+n-1)%n], P[ib], P[(ib+1)%n]}};
        out.push_back(T);
        P.erase(P.begin() + ib);
    }
    Tri T = {{P[0], P[1], P[2]}};
    out.push_back(T);
}

// 1) the dual cells: the dual cell of each vertex a of Th
//   - an edge (a,b) of Th: the ring of the tetrahedra around it, their barycenters = a polygon, a face of the dual
//     cells of a and of b, cut in triangles (CutPolygon, the same triangles in the 2 cells);
//   - a vertex a on the border: the dual cell is closed by the polygon of the barycenters of the tetrahedra of the
//     border triangles around a (the border of Th1, the label of the nearest of these border triangles);
//   - the dual cell of a (a closed surface of triangles): cut in tetrahedra from one of its vertices (the vertex with
//     the largest smallest tetrahedron).
// 0: not clean (a dual cell not star-shaped from one of its vertices, a flat tetrahedron, a barycenter in no
// tetrahedron)
static Mesh3 *DualCellsBarycenterMesh3(const Mesh3 &Th)
{
    const int nt = Th.nt, nv = Th.nv;
    typedef std::array<int, 3> Tri;
    vector<R3> G(nt);// the barycenters
    for (int k = 0; k < nt; ++k) G[k] = (R3(Th[k][0]) + R3(Th[k][1]) + R3(Th[k][2]) + R3(Th[k][3]))/4.;
    vector< vector<Tri> > cell(nv);// the triangles of the surface of the dual cell of each vertex of Th
    // 1. the polygons of the edges of Th
    static const int nvedge[6][2] = {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
    set< pair<int,int> > seen;
    for (int k = 0; k < nt; ++k)
        for (int e = 0; e < 6; ++e)
        {
            const int a = Th(k, nvedge[e][0]), b = Th(k, nvedge[e][1]);
            if (!seen.insert(make_pair(min(a,b), max(a,b))).second) continue;
            // the 2 tetrahedra adjacent to cur by the 2 faces containing the edge (a,b) (-1: the border)
            auto nbrs = [&](int cur, int *n) {
                int q = 0;
                for (int l = 0; l < 4; ++l)
                    if (Th(cur, l) != a && Th(cur, l) != b) { int f = l, kk = Th.ElementAdj(cur, f); n[q++] = (kk >= 0 && kk != cur) ? kk : -1; }
            };
            int n[2], start = k;
            bool open = false;
            nbrs(k, n);
            if (n[0] < 0) open = true;
            else
            {// back to the border (open ring) or to k (closed ring)
                int p = k, c = n[0];
                for (int it = 0; it < nt && c != k; ++it)
                {
                    int m[2]; nbrs(c, m);
                    int nx = (m[0] == p) ? m[1] : m[0];
                    if (nx < 0) { start = c; open = true; break; }
                    p = c; c = nx;
                }
            }
            vector<int> ring(1, start);
            for (int prev = -1, cur = start; (int) ring.size() <= nt;)
            {
                int m[2]; nbrs(cur, m);
                int nx = (prev < 0) ? ((open && m[0] < 0) ? m[1] : m[0]) : ((m[0] == prev) ? m[1] : m[0]);
                if (nx < 0 || nx == start) break;
                ring.push_back(nx); prev = cur; cur = nx;
            }
            if (ring.size() < 3) continue;
            vector<Tri> PT;
            CutPolygon(G, ring, R3(Th(a), Th(b)), PT);
            for (size_t i = 0; i < PT.size(); ++i) { cell[a].push_back(PT[i]); cell[b].push_back(PT[i]); }
        }
    // 2. the vertices of the border: the polygon of the barycenters of the tetrahedra of the border triangles around
    map<Tri, long> caplab;// the label of the triangles of the border of Th1
    vector<bool> onborder(nv, false);
    {
        vector< vector<int> > bf(nv);// the border triangles of each vertex
        for (int i = 0; i < Th.nbe; ++i) for (int j = 0; j < 3; ++j) { bf[Th(Th.be(i)[j])].push_back(i); onborder[Th(Th.be(i)[j])] = true; }
        for (int a = 0; a < nv; ++a)
        {
            const vector<int> &F = bf[a];
            if (F.size() < 3) continue;
            // the border triangles around a, in order (2 consecutive triangles share an edge)
            vector<int> order(1, 0);
            vector<bool> done(F.size(), false); done[0] = true;
            int last = -1;// the vertex of the edge (a,last) to cross
            for (int j = 0; j < 3; ++j) { int w = Th(Th.be(F[0])[j]); if (w != a) last = w; }
            bool ok = true;
            while (order.size() < F.size() && ok)
            {
                ok = false;
                for (size_t q = 0; q < F.size() && !ok; ++q)
                {
                    if (done[q]) continue;
                    int w[3] = {(int) Th(Th.be(F[q])[0]), (int) Th(Th.be(F[q])[1]), (int) Th(Th.be(F[q])[2])};
                    for (int j = 0; j < 3; ++j)
                        if (w[j] == last)
                        {
                            for (int l = 0; l < 3; ++l) if (w[l] != a && w[l] != last) { last = w[l]; break; }
                            order.push_back(q); done[q] = true; ok = true; break;
                        }
                }
            }
            if (!ok) continue;// not a simple fan of border triangles
            vector<int> poly;
            for (size_t q = 0; q < order.size(); ++q)
            {
                int f, k = Th.BoundaryElement(F[order[q]], f);
                if (poly.empty() || poly.back() != k) poly.push_back(k);
            }
            while (poly.size() > 1 && poly.back() == poly.front()) poly.pop_back();
            if (poly.size() < 3) continue;
            R3 nrm(0., 0., 0.);// the normal to the border at a
            for (size_t q = 0; q < F.size(); ++q) { const Mesh3::BorderElement &B = Th.be(F[q]); nrm += (R3(B[0], B[1])^R3(B[0], B[2])); }
            vector<Tri> PT;
            CutPolygon(G, poly, nrm, PT);
            for (size_t i = 0; i < PT.size(); ++i)
            {
                Tri T = PT[i];
                cell[a].push_back(T);
                R3 M = (G[T[0]] + G[T[1]] + G[T[2]])/3.;
                double dmin = 1e300; long lab = 0;
                for (size_t q = 0; q < F.size(); ++q)
                {
                    const Mesh3::BorderElement &B = Th.be(F[q]);
                    R3 D = (R3(B[0]) + R3(B[1]) + R3(B[2]))/3. - M;
                    double d = (D, D);
                    if (d < dmin) { dmin = d; lab = B.lab; }
                }
                Tri key = T; sort(key.begin(), key.end());
                caplab[key] = lab;
            }
        }
    }
    // 3. the dual cells cut in tetrahedra
    vector< std::array<int, 4> > tets;
    set<Tri> skipped;// the triangles of the dual cells skipped
    KN<int> used(nt); used = 0;
    long nopen = 0, nflat = 0, nbad = 0, ncells = 0;
    for (int a = 0; a < nv; ++a)
    {
        const vector<Tri> &S = cell[a];
        if (S.size() < 4)
        {
            for (size_t i = 0; i < S.size(); ++i) { Tri key = S[i]; sort(key.begin(), key.end()); skipped.insert(key); }
            continue;
        }
        map< pair<int,int>, int > ne;// a closed surface: each edge in 2 triangles
        for (size_t i = 0; i < S.size(); ++i)
            for (int j = 0; j < 3; ++j) { int p = S[i][j], q = S[i][(j+1)%3]; ne[make_pair(min(p,q), max(p,q))]++; }
        bool closed = true;
        for (map< pair<int,int>, int >::const_iterator e = ne.begin(); e != ne.end(); ++e) if (e->second != 2) closed = false;
        if (!closed)
        {// skipped: its triangles are on the border of Th1
            nopen++;
            for (size_t i = 0; i < S.size(); ++i) { Tri key = S[i]; sort(key.begin(), key.end()); skipped.insert(key); }
            continue;
        }
        ncells++;
        set<int> verts;
        R3 C(0., 0., 0.);
        for (size_t i = 0; i < S.size(); ++i) for (int j = 0; j < 3; ++j) verts.insert(S[i][j]);
        for (set<int>::const_iterator p = verts.begin(); p != verts.end(); ++p) C += G[*p];
        C /= double(verts.size());
        // the orientation of the triangles: the same on the whole surface (2 triangles of an edge: the edge in the 2
        // directions), then outward (the volume of the cell > 0)
        vector<double> sgn(S.size(), 0.);
        {
            map< pair<int,int>, vector<int> > te;// the triangles of each edge
            for (size_t i = 0; i < S.size(); ++i)
                for (int j = 0; j < 3; ++j) { int p = S[i][j], q = S[i][(j+1)%3]; te[make_pair(min(p,q), max(p,q))].push_back(i); }
            vector<int> stack(1, 0);
            sgn[0] = 1.;
            while (!stack.empty())
            {
                int i = stack.back(); stack.pop_back();
                for (int j = 0; j < 3; ++j)
                {
                    int p = S[i][j], q = S[i][(j+1)%3];
                    const vector<int> &T2 = te[make_pair(min(p,q), max(p,q))];
                    int o = (T2[0] == i) ? T2[1] : T2[0];
                    if (sgn[o] != 0.) continue;
                    bool same = false;// the edge (p,q) in the same direction in the triangle o ?
                    for (int l = 0; l < 3; ++l) if (S[o][l] == p && S[o][(l+1)%3] == q) same = true;
                    sgn[o] = same ? -sgn[i] : sgn[i];
                    stack.push_back(o);
                }
            }
        }
        double vol = 0;
        for (size_t i = 0; i < S.size(); ++i) vol += sgn[i]*det(C, G[S[i][0]], G[S[i][1]], G[S[i][2]]);
        if (vol < 0) { vol = -vol; for (size_t i = 0; i < S.size(); ++i) sgn[i] = -sgn[i]; }
        int best = -1; double vbest = -1e300;
        for (set<int>::const_iterator p = verts.begin(); p != verts.end(); ++p)
        {
            double m = 1e300;
            for (size_t i = 0; i < S.size(); ++i)
            {
                if (S[i][0] == *p || S[i][1] == *p || S[i][2] == *p) continue;
                m = min(m, sgn[i]*det(G[*p], G[S[i][0]], G[S[i][1]], G[S[i][2]]));
            }
            if (m > vbest) { vbest = m; best = *p; }
        }
        if (vbest <= 1e-10*vol) nbad++;// not star-shaped from one of its vertices: the Delaunay version
        for (size_t i = 0; i < S.size(); ++i)
        {
            if (S[i][0] == best || S[i][1] == best || S[i][2] == best) continue;
            double d = det(G[best], G[S[i][0]], G[S[i][1]], G[S[i][2]]);
            if (sgn[i]*d <= 1e-10*vol) { nflat++; continue; }
            std::array<int, 4> T = {{best, S[i][0], S[i][1], S[i][2]}};
            if (d < 0) swap(T[1], T[2]);
            tets.push_back(T);
            for (int j = 0; j < 4; ++j) used[T[j]]++;
        }
    }
    bool clean = nbad == 0 && nflat == 0;
    for (int k = 0; k < nt && clean; ++k) if (used[k] == 0) clean = false;// a barycenter in no tetrahedron
    if (verbosity > 1)
        cout << "  barycentermesh (3d, dual cells): " << nt << " vertices, " << tets.size() << " tetrahedra, " << ncells
             << " dual cells, " << nopen << " not closed (skipped), " << nbad << " not star-shaped, " << nflat
             << " flat or reversed tetrahedra" << (clean ? "" : " -> the Delaunay version") << endl;
    if (!clean) return 0;
    // 4. the mesh: the border = the faces of one tetrahedron
    static const int nvface[4][3] = {{3,2,1}, {0,2,3}, {3,1,0}, {0,1,2}};
    map< Tri, pair<int, Tri> > faces;
    for (size_t i = 0; i < tets.size(); ++i)
        for (int f = 0; f < 4; ++f)
        {
            Tri T = {{tets[i][nvface[f][0]], tets[i][nvface[f][1]], tets[i][nvface[f][2]]}}, key = T;
            sort(key.begin(), key.end());
            pair<int, Tri> &F = faces[key];
            F.first++; F.second = T;
        }
    // a face of one tetrahedron: on the border of Th1 if it is a triangle of the polygons of the border or of a dual
    // cell skipped; the other ones (inside, near a flat rest dropped) are not border triangles
    int nbe1 = 0;
    for (map< Tri, pair<int, Tri> >::iterator F = faces.begin(); F != faces.end(); ++F)
        if (F->second.first == 1)
        {
            if (caplab.count(F->first) || skipped.count(F->first)) nbe1++;
            else F->second.first = -1;// inside
        }
    Vertex3 *v = new Vertex3[nt];
    for (int k = 0; k < nt; ++k) { v[k].x = G[k].x; v[k].y = G[k].y; v[k].z = G[k].z; v[k].lab = 0; }
    Tet *t = new Tet[tets.size()];
    for (size_t i = 0; i < tets.size(); ++i) { int iv[4] = {tets[i][0], tets[i][1], tets[i][2], tets[i][3]}; t[i].set(v, iv, 0); }
    Triangle3 *b = new Triangle3[nbe1];
    nbe1 = 0;
    for (map< Tri, pair<int, Tri> >::const_iterator F = faces.begin(); F != faces.end(); ++F)
    {
        if (F->second.first != 1) continue;
        long lab = 0;
        map<Tri, long>::const_iterator c = caplab.find(F->first);
        if (c != caplab.end()) lab = c->second;
        else
        {// not a triangle of the polygons of the border: the label of the nearest border triangle of Th
            R3 M = (G[F->first[0]] + G[F->first[1]] + G[F->first[2]])/3.;
            double dmin = 1e300;
            for (int i = 0; i < Th.nbe; ++i)
            {
                const Mesh3::BorderElement &B = Th.be(i);
                R3 D = (R3(B[0]) + R3(B[1]) + R3(B[2]))/3. - M;
                double d = (D, D);
                if (d < dmin) { dmin = d; lab = B.lab; }
            }
        }
        int iv[3] = {F->second.second[0], F->second.second[1], F->second.second[2]};
        b[nbe1++].set(v, iv, lab);
    }
    return new Mesh3(nt, (int) tets.size(), nbe1, v, t, b);
}


// the flat tetrahedra of a Delaunay triangulation (4 points on a circle: a flat quadrilateral with its 2 diagonals,
// |det| <= vflat) removed by edge removal: the ring of the tetrahedra around one of the 2 diagonals (u,w), a polygon
// r_0..r_m-1 around it, is replaced by the tetrahedra (triangle, u) and (triangle, w) of a triangulation of this
// polygon from one of its vertices; done if the new tetrahedra fill the same volume (the sum of the volumes kept) with
// less flat tetrahedra, or as many but never met (the flat tetrahedron moves). A simple removal breaks the continuity of the P1 functions (the 2 sides with different diagonals).
// The flat tetrahedra not removed this way (the ring not closed: near the border, ...) are moved to rest
static void RemoveFlatTets(const vector<R3> &G, vector< std::array<int, 4> > &T, double vflat,
                           vector< std::array<int, 4> > &rest, long &nflip)
{
    typedef std::array<int, 4> Tet4;
    auto vol = [&](const Tet4 &K) { return fabs(det(G[K[0]], G[K[1]], G[K[2]], G[K[3]])); };
    // flat: |det| <= vflat hmax^2 (hmax the longest edge, vflat = 1e-12 L: the rounding errors), a test which depends
    // only on the tetrahedron (not on the mean volume of the mesh: the same on 2 processes)
    auto isflat = [&](const Tet4 &K) {
        double h2 = 0;
        for (int j = 0; j < 4; ++j) for (int l = j + 1; l < 4; ++l) { R3 D = G[K[l]] - G[K[j]]; h2 = max(h2, (D, D)); }
        return vol(K) <= vflat*h2;
    };
    static const int pairs[3][4] = {{0,1,2,3}, {0,2,1,3}, {0,3,1,2}};
    set<Tet4> seen;// the flat tetrahedra already met (more than 4 points on a circle: a flat tetrahedron may only move)
    for (size_t i = 0; i < T.size();)
    {
        if (!isflat(T[i])) { ++i; continue; }
        const Tet4 K = T[i];
        { Tet4 key = K; sort(key.begin(), key.end()); seen.insert(key); }
        bool done = false;
        // the 2 diagonals of the flat quadrilateral: the 2 opposite edges which cross
        R3 n(0., 0., 0.);
        for (int j = 1; j < 4; ++j) for (int l = j + 1; l < 4; ++l)
        { R3 c = (G[K[j]] - G[K[0]])^(G[K[l]] - G[K[0]]); if ((c, c) > (n, n)) n = c; }
        for (int p = 0; p < 3 && !done; ++p)
        {
            const int A = K[pairs[p][0]], B = K[pairs[p][1]], C = K[pairs[p][2]], D = K[pairs[p][3]];
            auto side = [&](int P, int Q, int R) { return (((G[Q] - G[P])^(G[R] - G[P])), n); };
            if (!(side(A, B, C)*side(A, B, D) < 0 && side(C, D, A)*side(C, D, B) < 0)) continue;
            for (int q = 0; q < 2 && !done; ++q)
            {
                const int u = q ? C : A, w = q ? D : B;// the edge to remove
                vector<int> ring;// the tetrahedra around (u,w)
                vector< pair<int,int> > oth;// their 2 other vertices
                for (size_t k = 0; k < T.size(); ++k)
                {
                    int o[2], no = 0, nuw = 0;
                    for (int j = 0; j < 4; ++j) { if (T[k][j] == u || T[k][j] == w) nuw++; else if (no < 2) o[no++] = T[k][j]; }
                    if (nuw == 2) { ring.push_back(k); oth.push_back(make_pair(o[0], o[1])); }
                }
                const int m = ring.size();
                if (m < 3) continue;
                // the polygon: the tetrahedra in order around the edge, closed
                vector<int> poly; vector<bool> used(m, false);
                poly.push_back(oth[0].first); poly.push_back(oth[0].second); used[0] = true;
                bool ok = true;
                for (int step = 1; step < m && ok; ++step)
                {
                    ok = false;
                    for (int k = 0; k < m && !ok; ++k)
                    {
                        if (used[k]) continue;
                        int nx = -1;
                        if (oth[k].first == poly.back()) nx = oth[k].second; else if (oth[k].second == poly.back()) nx = oth[k].first;
                        if (nx < 0) continue;
                        used[k] = true; ok = true;
                        if (step < m - 1) poly.push_back(nx); else ok = (nx == poly[0]);
                    }
                }
                if (!ok || (int) poly.size() != m) continue;
                double vold = 0;
                int nfold = 0;// the flat tetrahedra of the ring
                for (int k = 0; k < m; ++k) { double v = vol(T[ring[k]]); vold += v; if (isflat(T[ring[k]])) nfold++; }
                // the best triangulation of the polygon from one vertex: less flat tetrahedra, or as many but new
                // ones (more than 4 points on a circle: the flat tetrahedron moves, to be removed from its new
                // place), then the largest smallest volume
                int sb = -1, nfbest = nfold + 1; double vbest = 0;
                for (int st = 0; st < m; ++st)
                {
                    double vmin = 1e300, vnew = 0;
                    int nf = 0;
                    for (int j = 1; j + 1 < m; ++j)
                        for (int e = 0; e < 2; ++e)
                        {
                            Tet4 N = {{poly[st], poly[(st+j)%m], poly[(st+j+1)%m], e ? w : u}};
                            double v = vol(N);
                            vnew += v;
                            if (isflat(N)) { nf++; sort(N.begin(), N.end()); if (seen.count(N)) nf = m + m; } else vmin = min(vmin, v);
                        }
                    if (fabs(vnew - vold) > 1e-8*vold || nf > nfold) continue;
                    if (nf < nfbest || (nf == nfbest && vmin > vbest)) { nfbest = nf; vbest = vmin; sb = st; }
                }
                if (sb < 0) continue;
                vector<Tet4> N2;
                for (size_t k = 0; k < T.size(); ++k) if (std::find(ring.begin(), ring.end(), (int) k) == ring.end()) N2.push_back(T[k]);
                for (int j = 1; j + 1 < m; ++j)
                    for (int e = 0; e < 2; ++e)
                    {
                        Tet4 N = {{poly[sb], poly[(sb+j)%m], poly[(sb+j+1)%m], e ? w : u}};
                        if (det(G[N[0]], G[N[1]], G[N[2]], G[N[3]]) < 0) swap(N[1], N[2]);
                        N2.push_back(N);
                    }
                T.swap(N2);
                nflip++; done = true;
            }
        }
        if (done) { i = 0; continue; }// the numbers of the tetrahedra changed
        rest.push_back(K);
        T.erase(T.begin() + i);
    }
}

// the Delaunay triangulation made independent of the numbering and of the order of the points: where 5 points or
// more are on the same empty sphere (the barycenters of a structured part of Th), the Delaunay triangulation is not
// unique: TetGen cuts the Delaunay polyhedron (the convex hull of these points) in one way or another, with flat
// tetrahedra (4 points on a circle). Here each such polyhedron is cut again by a rule which depends only on the
// coordinates of its points (a pulling triangulation): v0 = its smallest vertex (x, then y, then z), each face (a
// convex polygon) which does not contain v0 is cut in triangles from its own smallest vertex, and each triangle
// gives a tetrahedron with v0. A face between 2 polyhedra is cut in the same way from both sides (also a face which
// contains v0: it is cut from v0, its smallest vertex): the result is conforming, without flat tetrahedron, and the
// same on 2 processes which see these points with other numbers.
//   the points are the same numbers on all the processes (the barycenters are computed from the vertices of the
//   tetrahedron in a fixed order) and TetGen is called without tolerance: the Delaunay triangulation is unique except
//   in these polyhedra (the vertices of mmg3d, known at about 1e-9 of the size of the mesh, give points nearly on a
//   sphere: one triangulation, with thin tetrahedra which are kept)
//   the polyhedra: the fat tetrahedra (|det| >= 1e-4 hmax^3: their 4 points give their sphere) with a common vertex
//   and the same sphere (the 4 points of one at less than 1e-11 L of the sphere of the other, L the size of the
//   bounding box: the rounding errors); a tetrahedron is flat if |det| <= 1e-12 L hmax^2; the thin and flat
//   tetrahedra (4 points on a circle, in a polyhedron or in a face between 2 polyhedra) with their 4 points in a
//   polyhedron are replaced with it; the points of a polyhedron are taken in their order (x, y, z), not in the one
//   of their numbers
//   ncl: the polyhedra cut again, nfail: the ones left as they were (the new tetrahedra do not fill the same volume,
//   more than 64 points)
static void CanonicalCospherical(int np, const double *xyz, vector<int> &dt, long &ncl, long &nfail,
                                 const set<int> *skipg = 0, vector<int> *outg = 0)
{
    typedef std::array<int, 4> Tet4;
    auto P = [&](int i) { return R3(xyz[3*i], xyz[3*i+1], xyz[3*i+2]); };
    const int nT = dt.size()/4;
    ncl = nfail = 0;
    if (!nT) return;
    R3 bmin = P(0), bmax = P(0);
    for (int i = 1; i < np; ++i)
    {
        R3 Q = P(i);
        bmin.x = min(bmin.x, Q.x); bmin.y = min(bmin.y, Q.y); bmin.z = min(bmin.z, Q.z);
        bmax.x = max(bmax.x, Q.x); bmax.y = max(bmax.y, Q.y); bmax.z = max(bmax.z, Q.z);
    }
    const double L = max(max(bmax.x - bmin.x, bmax.y - bmin.y), bmax.z - bmin.z), tolS = 1e-11*L;
    // the order of the points: x, then y, then z (the coordinates as they are: the same numbers on all the processes)
    auto lessP = [&](int i, int j) {
        for (int c = 0; c < 3; ++c) { const double d = xyz[3*i+c] - xyz[3*j+c]; if (d < 0) return true; if (d > 0) return false; }
        return false;
    };
    // the 4 points of each tetrahedron in this order: the computations below do not depend on the order given by TetGen
    for (int i = 0; i < nT; ++i) std::sort(&dt[4*i], &dt[4*i] + 4, lessP);
    vector<char> good(nT, 0), fat(nT, 0);// not flat; fat: |det| >= 1e-4 hmax^3 (its 4 points give its sphere)
    vector<R3> cc(nT);
    vector<double> rr(nT, 0.), vol(nT, 0.);
    for (int i = 0; i < nT; ++i)
    {
        const int *q = &dt[4*i];
        const R3 p0 = P(q[0]), a = P(q[1]) - p0, b = P(q[2]) - p0, c = P(q[3]) - p0, bc = P(q[3]) - P(q[2]), ab = b - a, ac = c - a;
        const double d = (a, (b^c));
        const double h2 = max(max(max((a, a), (b, b)), max((c, c), (bc, bc))), max((ab, ab), (ac, ac)));
        vol[i] = fabs(d);
        if (fabs(d) <= 1e-12*L*h2) continue;// flat: the rounding errors of the coordinates (1e-16 L) times hmax^2
        if (fabs(d) >= 1e-4*h2*sqrt(h2)) fat[i] = 1;
        good[i] = 1;
        R3 o = ((b^c)*(a, a) + (c^a)*(b, b) + (a^b)*(c, c))/(2.*d);
        cc[i] = p0 + o; rr[i] = sqrt((o, o));
    }
    // the tetrahedra with the same circumscribed sphere
    vector<int> uf(nT);
    for (int i = 0; i < nT; ++i) uf[i] = i;
    std::function<int(int)> root = [&](int i) { while (uf[i] != i) { uf[i] = uf[uf[i]]; i = uf[i]; } return i; };
    vector< vector<int> > vt(np);// the tetrahedra of each point
    {// 2 tetrahedra with a common vertex: the same sphere if the 4 points of one are on the sphere of the other (at
     // less than tolS: the distance of a point to the sphere of a tetrahedron close to it is known with the rounding
     // errors only, even if the center is far, not the distance between 2 centers)
        // only between fat tetrahedra: a thin one (4 points nearly on a circle, in a face between 2 polyhedra) is on
        // the spheres of the 2 polyhedra and would join them
        for (int i = 0; i < nT; ++i) for (int j = 0; j < 4; ++j) vt[dt[4*i+j]].push_back(i);
        auto onsphere = [&](int i, int j) {// the points of j on the sphere of i
            for (int l = 0; l < 4; ++l) { R3 D = P(dt[4*j+l]) - cc[i]; if (fabs(sqrt((D, D)) - rr[i]) > tolS) return false; }
            return true;
        };
        for (int i = 0; i < nT; ++i)
        {
            if (!fat[i]) continue;
            for (int l = 0; l < 4; ++l)
            {
                const vector<int> &N = vt[dt[4*i+l]];
                for (size_t q = 0; q < N.size(); ++q)
                {
                    const int j = N[q];
                    if (j <= i || !fat[j]) continue;
                    int ri = root(i), rj = root(j);
                    if (ri == rj) continue;
                    if (onsphere(i, j) || onsphere(j, i)) uf[ri] = rj;
                }
            }
        }
    }
    map< int, vector<int> > groups;
    for (int i = 0; i < nT; ++i) if (fat[i]) groups[root(i)].push_back(i);
    vector<Tet4> out;
    vector<int> outgrp;// the group of each new tetrahedron
    vector<char> keep(nT, 1);// the tetrahedra of TetGen kept as they are
    for (map< int, vector<int> >::const_iterator g = groups.begin(); g != groups.end(); ++g)
    {
        const vector<int> &M = g->second;
        if (M.size() < 2) continue;
        if (skipg && skipg->count(g->first)) continue;// kept as TetGen cut it (asked by the caller)
        vector<int> V;
        double vold = 0;
        for (size_t i = 0; i < M.size(); ++i) { vold += vol[M[i]]; for (int j = 0; j < 4; ++j) V.push_back(dt[4*M[i]+j]); }
        sort(V.begin(), V.end()); V.erase(unique(V.begin(), V.end()), V.end());
        const int n = V.size();
        // the thin and flat tetrahedra with their 4 points in the polyhedron: in it too (replaced with the fat ones)
        vector<int> X;
        for (int i = 0; i < n; ++i)
        {
            const vector<int> &N = vt[V[i]];
            for (size_t q = 0; q < N.size(); ++q)
            {
                const int t = N[q];
                if (fat[t]) continue;
                bool all = true;
                for (int j = 0; j < 4 && all; ++j) if (!std::binary_search(V.begin(), V.end(), dt[4*t+j])) all = false;
                if (all) X.push_back(t);
            }
        }
        sort(X.begin(), X.end()); X.erase(unique(X.begin(), X.end()), X.end());
        for (size_t i = 0; i < X.size(); ++i) vold += vol[X[i]];
        bool ok = n > 4 && n <= 64;
        vector<Tet4> N;
        vector<int> W(V);// the points in their order (x, y, z): the faces and the triangles do not depend on the numbering
        sort(W.begin(), W.end(), lessP);
        if (ok)
        {
            double rcl = 0;// the radius of the sphere
            for (size_t i = 0; i < M.size() && rcl == 0; ++i) rcl = rr[M[i]];
            const double tolp = 1e-7*rcl;
            const int v0 = 0;// the smallest point
            // the faces of the convex hull: the planes of 3 points with all the other points on one side
            vector<unsigned long long> faces;
            vector<R3> fnrm;
            for (int i = 0; i < n && ok; ++i) for (int j = i + 1; j < n && ok; ++j) for (int k = j + 1; k < n && ok; ++k)
            {
                const unsigned long long m3 = (1ULL << i) | (1ULL << j) | (1ULL << k);
                bool known = false;
                for (size_t f = 0; f < faces.size() && !known; ++f) if ((faces[f] & m3) == m3) known = true;
                if (known) continue;
                R3 nr = (P(W[j]) - P(W[i]))^(P(W[k]) - P(W[i]));
                const double len = sqrt((nr, nr));
                if (len <= 0) continue;
                nr = nr/len;
                unsigned long long mask = m3;
                int npos = 0, nneg = 0;
                for (int l = 0; l < n; ++l)
                {
                    if (l == i || l == j || l == k) continue;
                    const double d = (nr, P(W[l]) - P(W[i]));
                    if (d > tolp) npos++; else if (d < -tolp) nneg++; else mask |= (1ULL << l);
                }
                if (npos && nneg) continue;// not a face
                if (!npos && !nneg) { ok = false; break; }// all the points in a plane
                faces.push_back(mask); fnrm.push_back(nr);
            }
            double vnew = 0;
            for (size_t f = 0; f < faces.size() && ok; ++f)
            {
                if (faces[f] & (1ULL << v0)) continue;
                vector<int> F;
                for (int l = 0; l < n; ++l) if (faces[f] & (1ULL << l)) F.push_back(l);
                const int m = F.size();
                // the polygon in order around its center
                R3 C(0., 0., 0.);
                for (int l = 0; l < m; ++l) C += P(W[F[l]]);
                C = C/double(m);
                R3 e1 = P(W[F[0]]) - C;
                e1 = e1/sqrt((e1, e1));
                const R3 e2 = fnrm[f]^e1;
                vector< pair<double, int> > ang(m);
                for (int l = 0; l < m; ++l) { R3 D = P(W[F[l]]) - C; ang[l] = make_pair(atan2((D, e2), (D, e1)), F[l]); }
                sort(ang.begin(), ang.end());
                int f0 = 0;
                for (int l = 1; l < m; ++l) if (lessP(W[ang[l].second], W[ang[f0].second])) f0 = l;
                for (int l = 1; l + 1 < m; ++l)
                {
                    Tet4 T = {{W[v0], W[ang[f0].second], W[ang[(f0+l)%m].second], W[ang[(f0+l+1)%m].second]}};
                    double d = det(P(T[0]), P(T[1]), P(T[2]), P(T[3]));
                    if (d < 0) { swap(T[1], T[2]); d = -d; }
                    vnew += d;
                    N.push_back(T);
                }
            }
            if (ok && fabs(vnew - vold) > 1e-6*vold) ok = false;
        }
        if (!ok) { if (n > 4) nfail++; continue; }
        ncl++;
        for (size_t i = 0; i < M.size(); ++i) keep[M[i]] = 0;
        for (size_t i = 0; i < X.size(); ++i) keep[X[i]] = 0;
        for (size_t i = 0; i < N.size(); ++i) { out.push_back(N[i]); outgrp.push_back(g->first); }
    }
    vector<int> dt2;
    dt2.reserve(dt.size());
    if (outg) outg->clear();
    for (int i = 0; i < nT; ++i) if (keep[i]) { for (int j = 0; j < 4; ++j) dt2.push_back(dt[4*i+j]); if (outg) outg->push_back(-1); }
    for (size_t i = 0; i < out.size(); ++i) { for (int j = 0; j < 4; ++j) dt2.push_back(out[i][j]); if (outg) outg->push_back(outgrp[i]); }
    dt.swap(dt2);
}

// is the point Q in the mesh Th (in one of its tetrahedra, up to 1e-10 in barycentric coordinates) ? the tetrahedra of
// each cell of a regular grid (built at the first call), then the 4 barycentric coordinates: the answer does not
// depend on the numbering (Th.Find walks from a tetrahedron to the next one and may say "outside" for a point inside)
struct PointInMesh3
{
    const Mesh3 &Th;
    R3 lo, hi;
    int n[3];
    double h[3];
    vector< vector<int> > cells;
    bool built;
    PointInMesh3(const Mesh3 &T) : Th(T), built(false) {}
    void build()
    {
        built = true;
        lo = hi = R3(Th(0));
        for (int i = 1; i < Th.nv; ++i)
        {
            const R3 Q = Th(i);
            lo.x = min(lo.x, Q.x); lo.y = min(lo.y, Q.y); lo.z = min(lo.z, Q.z);
            hi.x = max(hi.x, Q.x); hi.y = max(hi.y, Q.y); hi.z = max(hi.z, Q.z);
        }
        const double d[3] = {hi.x - lo.x, hi.y - lo.y, hi.z - lo.z}, dm = max(max(d[0], d[1]), d[2]);
        const double hc = dm/max(1., pow(double(Th.nt), 1./3.));// about one tetrahedron per cell on a cubic domain
        for (int c = 0; c < 3; ++c) { n[c] = max(1, min(200, int(d[c]/hc))); h[c] = max(d[c], 1e-30*dm + 1e-300)/n[c]; }
        cells.resize(size_t(n[0])*n[1]*n[2]);
        for (int k = 0; k < Th.nt; ++k)
        {
            int a[3], b[3];
            for (int c = 0; c < 3; ++c)
            {
                double mn = 1e300, mx = -1e300;
                for (int j = 0; j < 4; ++j) { const R3 Q = Th[k][j]; const double v = c == 0 ? Q.x : (c == 1 ? Q.y : Q.z); mn = min(mn, v); mx = max(mx, v); }
                const double l0 = c == 0 ? lo.x : (c == 1 ? lo.y : lo.z);
                a[c] = max(0, min(n[c] - 1, int((mn - l0)/h[c] - 1e-6))); b[c] = max(0, min(n[c] - 1, int((mx - l0)/h[c] + 1e-6)));
            }
            for (int i = a[0]; i <= b[0]; ++i) for (int j = a[1]; j <= b[1]; ++j) for (int l = a[2]; l <= b[2]; ++l)
                cells[(size_t(i)*n[1] + j)*n[2] + l].push_back(k);
        }
    }
    bool inside(const R3 &Q)
    {
        if (!built) build();
        const double q[3] = {Q.x, Q.y, Q.z}, l0[3] = {lo.x, lo.y, lo.z};
        int ic[3];
        for (int c = 0; c < 3; ++c)
        {
            const double t = (q[c] - l0[c])/h[c];
            if (t < -1e-6 || t > n[c] + 1e-6) return false;
            ic[c] = max(0, min(n[c] - 1, int(t)));
        }
        const vector<int> &C = cells[(size_t(ic[0])*n[1] + ic[1])*n[2] + ic[2]];
        for (size_t i = 0; i < C.size(); ++i)
        {
            const int k = C[i];
            const R3 A = Th[k][0], B = Th[k][1], Cc = Th[k][2], D = Th[k][3];
            const double v = det(A, B, Cc, D), eps = -1e-10*fabs(v);
            const double l[4] = {det(Q, B, Cc, D), det(A, Q, Cc, D), det(A, B, Q, D), det(A, B, Cc, Q)};
            bool in = true;
            for (int j = 0; j < 4 && in; ++j) if ((v > 0 ? l[j] : -l[j]) < eps) in = false;
            if (in) return true;
        }
        return false;
    }
};

// 2) the Delaunay triangulation (TetGen, by the plugin tetgen: ffDelaunay3d) of the barycenters (0..nt-1) and of the
// vertices of the border of Th, made independent of the numbering (CanonicalCospherical: the points on a same sphere,
// no flat tetrahedron left); kept: the tetrahedra with their 4 vertices among the barycenters, their center in Th (Th
// not convex). A flat tetrahedron still there (none in the tests) is removed by edge removal (RemoveFlatTets). A
// barycenter in no tetrahedron: the vertices of the border of its Delaunay tetrahedra are removed from the points and
// the triangulation is done again. The border: the faces of one tetrahedron (not the ones of a flat tetrahedron
// removed, inside)
static Mesh3 *DelaunayBarycenterMesh3(const Mesh3 &Th)
{
    const int nt = Th.nt, nv = Th.nv;
    typedef std::array<int, 3> Tri;
    vector<R3> G(nt);
    for (int k = 0; k < nt; ++k)
    {// the 4 vertices added in a fixed order (x, then y, then z): the same numbers whatever the numbering of Th
        R3 q[4] = {R3(Th[k][0]), R3(Th[k][1]), R3(Th[k][2]), R3(Th[k][3])};
        std::sort(q, q + 4, [](const R3 &A, const R3 &B) { return A.x != B.x ? A.x < B.x : (A.y != B.y ? A.y < B.y : A.z < B.z); });
        G[k] = ((q[0] + q[1]) + (q[2] + q[3]))/4.;
    }
    vector< vector<int> > bf(nv);// the border triangles of each vertex
    KN<int> bv(nv); bv = -1;
    int nb = 0;
    for (int i = 0; i < Th.nbe; ++i)
        for (int j = 0; j < 3; ++j) { int w = Th(Th.be(i)[j]); bf[w].push_back(i); if (bv[w] < 0) bv[w] = nt + nb++; }
    static const int nvface[4][3] = {{3,2,1}, {0,2,3}, {3,1,0}, {0,1,2}};
    static const int nvedge[6][2] = {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
    vector<bool> active(nv, true);// the vertices of the border of Th in the triangulation
    PointInMesh3 pim(Th);
    vector< std::array<int, 4> > tets;
    vector< std::array<int, 4> > flat;// the flat tetrahedra removed
    int nremoved = 0;
    for (int iter = 0; ; ++iter)
    {
        vector<int> bpt;// the vertices of the border in the triangulation: the points nt, nt+1, ...
        for (int w = 0; w < nv; ++w) if (bv[w] >= 0 && active[w]) bpt.push_back(w);
        const int np = nt + bpt.size();
        vector<double> xyz(3*np);
        for (int k = 0; k < nt; ++k) { xyz[3*k] = G[k].x; xyz[3*k+1] = G[k].y; xyz[3*k+2] = G[k].z; }
        for (size_t q = 0; q < bpt.size(); ++q)
        { const int p = nt + q, w = bpt[q]; xyz[3*p] = Th(w).x; xyz[3*p+1] = Th(w).y; xyz[3*p+2] = Th(w).z; }
        vector<int> dt;// the 4 vertices of the tetrahedra
        if (ffDelaunay3d(np, &xyz[0], dt) != np)
            ExecError("barycentermesh: the Delaunay triangulation (TetGen) changed the points");
        long ncl = 0, nclfail = 0;
        CanonicalCospherical(np, &xyz[0], dt, ncl, nclfail);// independent of the numbering, no flat tetrahedron
        if (nclfail && verbosity)
            cout << "  barycentermesh: warning, " << nclfail << " polyhedra of points on a sphere left as TetGen cut them (Th1"
                 << " may depend on the numbering there)" << endl;
        const int ndt = dt.size()/4;
        // the tetrahedra between barycenters, in Th (the center and the middles of the 6 edges in Th: Th not convex)
        vector< std::array<int, 4> > cand;
        vector<double> vol;
        double vsum = 0;
        for (int i = 0; i < ndt; ++i)
        {
            const int *q = &dt[4*i];
            if (q[0] >= nt || q[1] >= nt || q[2] >= nt || q[3] >= nt) continue;// a vertex on the border of Th
            R3 Phat;
            bool outside;
            // Th.Find first (fast); "outside" is checked without it (PointInMesh3)
            auto out = [&](const R3 &Q) { Th.Find(Q, Phat, outside); if (outside) outside = !pim.inside(Q); return outside; };
            out((G[q[0]] + G[q[1]] + G[q[2]] + G[q[3]])/4.);
            for (int e = 0; e < 6 && !outside; ++e) out((G[q[nvedge[e][0]]] + G[q[nvedge[e][1]]])/2.);
            if (outside) continue;
            std::array<int, 4> T = {{q[0], q[1], q[2], q[3]}};
            double d = det(G[T[0]], G[T[1]], G[T[2]], G[T[3]]);
            if (d < 0) { swap(T[1], T[2]); d = -d; }
            cand.push_back(T); vol.push_back(d); vsum += d;
        }
        tets = cand; flat.clear();
        KN<int> used(nt); used = 0;
        double vflat = 0;// 1e-12 L, L the size of the bounding box of the points (as CanonicalCospherical)
        {
            double lo[3] = {xyz[0], xyz[1], xyz[2]}, hi[3] = {xyz[0], xyz[1], xyz[2]};
            for (int p = 1; p < np; ++p) for (int c = 0; c < 3; ++c) { lo[c] = min(lo[c], xyz[3*p+c]); hi[c] = max(hi[c], xyz[3*p+c]); }
            vflat = 1e-12*max(max(hi[0] - lo[0], hi[1] - lo[1]), hi[2] - lo[2]);
        }
        long nflip = 0;
        RemoveFlatTets(G, tets, vflat, flat, nflip);
        for (size_t i = 0; i < tets.size(); ++i) for (int j = 0; j < 4; ++j) used[tets[i][j]]++;
        // a barycenter in no tetrahedron (all its tetrahedra with a vertex of the border): these vertices of the
        // border removed from the triangulation, which is done again
        int nlost = 0, first = -1, nrem = 0;
        for (int k = 0; k < nt; ++k) if (used[k] == 0) { nlost++; if (first < 0) first = k; }
        if (nlost)
            for (int i = 0; i < ndt; ++i)
            {
                const int *q = &dt[4*i];
                bool lost = false;
                for (int j = 0; j < 4; ++j) if (q[j] < nt && used[q[j]] == 0) lost = true;
                if (!lost) continue;
                for (int j = 0; j < 4; ++j) if (q[j] >= nt && active[bpt[q[j] - nt]]) { active[bpt[q[j] - nt]] = false; nrem++; }
            }
        nremoved += nrem;
        if (verbosity > 1)
            cout << "  barycentermesh (3d, Delaunay " << iter << "): " << nt << " vertices, " << tets.size() << " tetrahedra, "
                 << ncl << " polyhedra of points on a sphere cut again (" << nclfail << " not), "
                 << nflip << " flat tetrahedra removed by edge removal, " << flat.size() << " simply removed, " << bpt.size()
                 << " vertices of the border, "
                 << nlost << " barycenters in no tetrahedron" << endl;
        if (nlost == 0) break;
        if (nrem == 0 || iter > 50)
        {
            cerr << "  barycentermesh: the barycenter (" << G[first].x << ", " << G[first].y << ", " << G[first].z
                 << ") of the tetrahedron " << first << " of Th is in no tetrahedron of Th1 (" << nlost << " barycenters)" << endl;
            ExecError("barycentermesh: a barycenter in no tetrahedron of Th1");
        }
    }
    map< Tri, pair<int, Tri> > faces;
    for (size_t i = 0; i < tets.size(); ++i)
        for (int f = 0; f < 4; ++f)
        {
            Tri T = {{tets[i][nvface[f][0]], tets[i][nvface[f][1]], tets[i][nvface[f][2]]}}, key = T;
            sort(key.begin(), key.end());
            pair<int, Tri> &F = faces[key];
            F.first++; F.second = T;
        }
    // a flat tetrahedron removed between 4 tetrahedra kept: its 4 faces are inside Th1, not on the border
    int ninside = 0;
    for (size_t i = 0; i < flat.size(); ++i)
    {
        Tri key[4];
        bool inside = true;
        for (int f = 0; f < 4; ++f)
        {
            Tri T = {{flat[i][nvface[f][0]], flat[i][nvface[f][1]], flat[i][nvface[f][2]]}};
            sort(T.begin(), T.end()); key[f] = T;
            map< Tri, pair<int, Tri> >::const_iterator F = faces.find(T);
            if (F == faces.end() || F->second.first != 1) inside = false;
        }
        if (inside) { ninside++; for (int f = 0; f < 4; ++f) faces[key[f]].first = -1; }
    }
    if (ninside && verbosity)
        cout << "  barycentermesh: warning, " << ninside << " flat tetrahedra inside Th1 simply removed (the P1 functions"
             << " are not continuous across them)" << endl;
    int nbe1 = 0;
    for (map< Tri, pair<int, Tri> >::iterator F = faces.begin(); F != faces.end(); ++F) if (F->second.first == 1) nbe1++;
    Vertex3 *v = new Vertex3[nt];
    for (int k = 0; k < nt; ++k) { v[k].x = G[k].x; v[k].y = G[k].y; v[k].z = G[k].z; v[k].lab = 0; }
    Tet *t = new Tet[tets.size()];
    for (size_t i = 0; i < tets.size(); ++i) { int iv[4] = {tets[i][0], tets[i][1], tets[i][2], tets[i][3]}; t[i].set(v, iv, 0); }
    Triangle3 *b = new Triangle3[nbe1];
    nbe1 = 0;
    for (map< Tri, pair<int, Tri> >::const_iterator F = faces.begin(); F != faces.end(); ++F)
    {
        if (F->second.first != 1) continue;
        int k3[3] = {F->first[0], F->first[1], F->first[2]};
        long lab = NearestBorderLabel(Th, bf, k3, (G[k3[0]] + G[k3[1]] + G[k3[2]])/3.);
        int iv[3] = {F->second.second[0], F->second.second[1], F->second.second[2]};
        b[nbe1++].set(v, iv, lab);
    }
    return new Mesh3(nt, (int) tets.size(), nbe1, v, t, b);
}

// the Delaunay version with the border of Th (barycentermesh(Th), addborder=1, the default): the points are the
// barycenters (0..nt-1) and the vertices of the border of Th (nt, ...: in the order of their numbers in Th); all the
// tetrahedra of the Delaunay triangulation in Th (their center in Th) which are not flat (4 points of the border in a
// plane) are kept, so Th1 covers Th; the border of Th1: the faces of one tetrahedron, with the label of the nearest
// border triangle of Th (the border of Th is not imposed to TetGen: on a plane part of the border the triangles can be
// cut by the other diagonal, on a curved part Th1 follows the border vertices)
static Mesh3 *DelaunayBarycenterMesh3Border(const Mesh3 &Th)
{
    const int nt = Th.nt, nv = Th.nv;
    typedef std::array<int, 3> Tri;
    vector<R3> P(nt);
    for (int k = 0; k < nt; ++k)
    {// the 4 vertices added in a fixed order (x, then y, then z): the same numbers whatever the numbering of Th
        R3 q[4] = {R3(Th[k][0]), R3(Th[k][1]), R3(Th[k][2]), R3(Th[k][3])};
        std::sort(q, q + 4, [](const R3 &A, const R3 &B) { return A.x != B.x ? A.x < B.x : (A.y != B.y ? A.y < B.y : A.z < B.z); });
        P[k] = ((q[0] + q[1]) + (q[2] + q[3]))/4.;
    }
    vector<bool> isb(nv, false);
    for (int i = 0; i < Th.nbe; ++i) for (int j = 0; j < 3; ++j) isb[Th(Th.be(i)[j])] = true;
    vector<int> bpt;
    for (int w = 0; w < nv; ++w) if (isb[w]) { bpt.push_back(w); P.push_back(R3(Th(w).x, Th(w).y, Th(w).z)); }
    const int np = P.size();
    vector<double> xyz(3*np);
    for (int p = 0; p < np; ++p) { xyz[3*p] = P[p].x; xyz[3*p+1] = P[p].y; xyz[3*p+2] = P[p].z; }
    vector<int> dt;
    if (ffDelaunay3d(np, &xyz[0], dt) != np)
        ExecError("barycentermesh: the Delaunay triangulation (TetGen) changed the points");
    long ncl = 0, nclfail = 0;
    {// the canonical cut of the polyhedra of points on a sphere (CanonicalCospherical), conforming: a polyhedron whose
     // new cut does not fit its neighbours (a face of the new tetrahedra in one tetrahedron only, not on the border
     // of the convex hull: a neighbour which is not cut again, the same plane face cut by the other diagonal) is kept
     // as TetGen cut it, and the canonical step is done again, until every face fits (TetGen gives a conforming
     // triangulation): no hole in Th1
        const vector<int> dt0 = dt;
        set<int> skipg;
        static const int fv[4][3] = {{3,2,1}, {0,2,3}, {3,1,0}, {0,1,2}};
        for (int iter = 0; iter < 20; ++iter)
        {
            dt = dt0;
            vector<int> og;
            CanonicalCospherical(np, &xyz[0], dt, ncl, nclfail, &skipg, &og);
            map< std::array<int,3>, int > fc;
            const int nd = dt.size()/4;
            for (int t = 0; t < nd; ++t) for (int ff = 0; ff < 4; ++ff) {
                std::array<int,3> K = {{dt[4*t+fv[ff][0]], dt[4*t+fv[ff][1]], dt[4*t+fv[ff][2]]}}; sort(K.begin(), K.end()); fc[K]++; }
            size_t nskip = skipg.size();
            for (int t = 0; t < nd; ++t)
            {
                if (og[t] < 0) continue;
                for (int ff = 0; ff < 4; ++ff)
                {
                    std::array<int,3> K = {{dt[4*t+fv[ff][0]], dt[4*t+fv[ff][1]], dt[4*t+fv[ff][2]]}}; sort(K.begin(), K.end());
                    if (fc[K] != 1 || (K[0] >= nt && K[1] >= nt && K[2] >= nt)) continue;// fits, or on the border
                    skipg.insert(og[t]);
                }
            }
            // a face of the tetrahedra kept by TetGen next to a new cut: the polyhedron of the other side
            if (skipg.size() == nskip)
            {
                bool bad = false;
                for (auto &F : fc) if (F.second == 1 && F.first[0] < nt) { bad = true; break; }
                if (!bad) break;
                // the faces in one tetrahedron of TetGen: the polyhedra with a point of such a face kept as TetGen cut them
                set<int> pts;
                for (auto &F : fc) if (F.second == 1 && F.first[0] < nt) for (int j = 0; j < 3; ++j) pts.insert(F.first[j]);
                for (int t = 0; t < nd; ++t) if (og[t] >= 0) for (int j = 0; j < 4; ++j) if (pts.count(dt[4*t+j])) skipg.insert(og[t]);
                if (skipg.size() == nskip) break;
            }
            if (iter == 19 && verbosity) cout << "  barycentermesh: warning, the canonical cut does not fit after 20 passes" << endl;
        }
        if (skipg.size() && verbosity > 1) cout << "  barycentermesh: " << skipg.size() << " polyhedra of points on a sphere kept as TetGen cut them (to fit their neighbours)" << endl;
    }
    if (nclfail && verbosity)
        cout << "  barycentermesh: warning, " << nclfail << " polyhedra of points on a sphere left as TetGen cut them" << endl;
    double L = 0;
    {
        double lo[3] = {xyz[0], xyz[1], xyz[2]}, hi[3] = {xyz[0], xyz[1], xyz[2]};
        for (int p = 1; p < np; ++p) for (int c = 0; c < 3; ++c) { lo[c] = min(lo[c], xyz[3*p+c]); hi[c] = max(hi[c], xyz[3*p+c]); }
        L = max(max(hi[0] - lo[0], hi[1] - lo[1]), hi[2] - lo[2]);
    }
    static const int nvface[4][3] = {{3,2,1}, {0,2,3}, {3,1,0}, {0,1,2}};
    static const int nvedge[6][2] = {{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}};
    PointInMesh3 pim(Th);
    vector< std::array<int, 4> > tets;
    KN<int> used(nt); used = 0;
    const int ndt = dt.size()/4;
    int nflat = 0;
    for (int i = 0; i < ndt; ++i)
    {
        std::array<int, 4> T = {{dt[4*i], dt[4*i+1], dt[4*i+2], dt[4*i+3]}};
        double d = det(P[T[0]], P[T[1]], P[T[2]], P[T[3]]), hmax = 0;
        for (int e = 0; e < 6; ++e) { R3 E = P[T[nvedge[e][0]]] - P[T[nvedge[e][1]]]; hmax = max(hmax, sqrt((E, E))); }
        const bool flat = fabs(d) <= 1e-12*L*hmax*hmax;
        if (flat && T[0] >= nt && T[1] >= nt && T[2] >= nt && T[3] >= nt) { nflat++; continue; }// 4 points of the border in a plane
        if (d < 0) swap(T[1], T[2]);
        R3 C = (P[T[0]] + P[T[1]] + P[T[2]] + P[T[3]])/4., Phat;
        bool outside;
        Th.Find(C, Phat, outside);
        if (outside && !pim.inside(C)) continue;// out of Th (Th not convex)
        tets.push_back(T);
    }
    {// a flat tetrahedron with a barycenter (4 points on a circle inside Th, a structured part of the mesh): removed by
     // edge removal (RemoveFlatTets), not simply removed (a hole in Th1)
        vector< std::array<int, 4> > rest;
        long nflipi = 0;
        RemoveFlatTets(P, tets, 1e-12*L, rest, nflipi);
        if (rest.size() && verbosity)
            cout << "  barycentermesh: warning, " << rest.size() << " flat tetrahedra inside Th1 simply removed" << endl;
    }
    for (size_t i = 0; i < tets.size(); ++i) for (int j = 0; j < 4; ++j) if (tets[i][j] < nt) used[tets[i][j]]++;
    for (int k = 0; k < nt; ++k)
        if (used[k] == 0) ExecError("barycentermesh: a barycenter in no tetrahedron of Th1");
    {// the border of Th1 with the edges of the border of Th: on a plane part of the border, 4 border vertices on a
     // circle (a square of a structured mesh) can be cut by the other diagonal than in Th, and not by the same one on
     // 2 opposite sides (periodic finite elements on Th1 need the same triangles). An edge (a, b) of the border of
     // Th1 which is not an edge of the border of Th, between the border triangles (a, b, c) and (a, b, d) with (c, d)
     // an edge of the border of Th: the tetrahedra around (a, b) (their other vertices: the ring c, x1, ..., xm, d)
     // are replaced by the tetrahedra (a, c, xi, xi+1) and (b, c, xi, xi+1) (edge removal), if they fill the same
     // volume
        vector<int> bidx(nv, -1);
        for (size_t q = 0; q < bpt.size(); ++q) bidx[bpt[q]] = nt + q;
        set< pair<int,int> > thedges;
        for (int i = 0; i < Th.nbe; ++i)
            for (int j = 0; j < 3; ++j)
            {
                int p = bidx[Th(Th.be(i)[j])], q = bidx[Th(Th.be(i)[(j+1)%3])];
                thedges.insert(make_pair(min(p,q), max(p,q)));
            }
        map< Tri, int > fcount;
        for (size_t i = 0; i < tets.size(); ++i)
            for (int ff = 0; ff < 4; ++ff)
            {
                Tri key = {{tets[i][nvface[ff][0]], tets[i][nvface[ff][1]], tets[i][nvface[ff][2]]}};
                sort(key.begin(), key.end());
                fcount[key]++;
            }
        map< pair<int,int>, vector<int> > hull;// the opposite vertices of each edge of the border of Th1
        for (map< Tri, int >::const_iterator F = fcount.begin(); F != fcount.end(); ++F)
        {
            if (F->second != 1) continue;
            const Tri &K = F->first;
            if (K[0] < nt) continue;// sorted: 3 vertices of the border
            for (int j = 0; j < 3; ++j)
            {
                int p = K[j], q = K[(j+1)%3], o = K[(j+2)%3];
                hull[make_pair(min(p,q), max(p,q))].push_back(o);
            }
        }
        vector< vector<int> > vt(np);// the tetrahedra of each vertex
        for (size_t i = 0; i < tets.size(); ++i) for (int j = 0; j < 4; ++j) vt[tets[i][j]].push_back(i);
        vector<bool> dead(tets.size(), false);
        int nflipb = 0;
        for (map< pair<int,int>, vector<int> >::const_iterator E = hull.begin(); E != hull.end(); ++E)
        {
            if (E->second.size() != 2 || thedges.count(E->first)) continue;
            const int a = E->first.first, bb = E->first.second, c = E->second[0], d = E->second[1];
            if (!thedges.count(make_pair(min(c,d), max(c,d)))) continue;
            vector<int> fan;// the tetrahedra around the edge (a, b)
            for (size_t q = 0; q < vt[a].size(); ++q)
            {
                const int i = vt[a][q];
                if (dead[i]) continue;
                bool hasb = false;
                for (int j = 0; j < 4; ++j) if (tets[i][j] == bb) hasb = true;
                if (hasb) fan.push_back(i);
            }
            // the ring c, x1, ..., xm, d: the 2 other vertices of each tetrahedron, chained from c
            vector<int> ring(1, c);
            vector<bool> done(fan.size(), false);
            bool ok = true;
            for (size_t step = 0; step < fan.size() && ok; ++step)
            {
                int found = -1, nx = -1;
                for (size_t q = 0; q < fan.size() && found < 0; ++q)
                {
                    if (done[q]) continue;
                    int o[2], no = 0;
                    for (int j = 0; j < 4; ++j) if (tets[fan[q]][j] != a && tets[fan[q]][j] != bb && no < 2) o[no++] = tets[fan[q]][j];
                    if (no != 2) continue;
                    if (o[0] == ring.back()) { found = q; nx = o[1]; }
                    else if (o[1] == ring.back()) { found = q; nx = o[0]; }
                }
                if (found < 0) { ok = false; break; }
                done[found] = true;
                ring.push_back(nx);
            }
            if (!ok || ring.back() != d || ring.size() != fan.size() + 1) continue;
            double vold = 0, vnew = 0;
            for (size_t q = 0; q < fan.size(); ++q)
                vold += fabs(det(P[tets[fan[q]][0]], P[tets[fan[q]][1]], P[tets[fan[q]][2]], P[tets[fan[q]][3]]));
            vector< std::array<int, 4> > nw;
            for (size_t i = 1; i + 1 < ring.size() && ok; ++i)
                for (int side = 0; side < 2; ++side)
                {
                    std::array<int, 4> T = {{side ? bb : a, c, ring[i], ring[i+1]}};
                    double dv = det(P[T[0]], P[T[1]], P[T[2]], P[T[3]]);
                    if (fabs(dv) <= 1e-12*L*L*L) { ok = false; break; }
                    if (dv < 0) swap(T[1], T[2]);
                    vnew += fabs(dv);
                    nw.push_back(T);
                }
            if (!ok || fabs(vnew - vold) > 1e-9*vold) continue;// the new tetrahedra do not fill the same volume
            for (size_t q = 0; q < fan.size(); ++q) dead[fan[q]] = true;
            for (size_t q = 0; q < nw.size(); ++q)
            {
                for (int j = 0; j < 4; ++j) vt[nw[q][j]].push_back(tets.size());
                tets.push_back(nw[q]);
                dead.push_back(false);
            }
            nflipb++;
        }
        if (nflipb)
        {
            vector< std::array<int, 4> > alive;
            for (size_t i = 0; i < tets.size(); ++i) if (!dead[i]) alive.push_back(tets[i]);
            tets.swap(alive);
            if (verbosity > 1) cout << "  barycentermesh: " << nflipb << " edges of the border of Th1 changed for the ones of the border of Th" << endl;
        }
    }
    map< Tri, pair<int, Tri> > faces;
    for (size_t i = 0; i < tets.size(); ++i)
        for (int f = 0; f < 4; ++f)
        {
            Tri T = {{tets[i][nvface[f][0]], tets[i][nvface[f][1]], tets[i][nvface[f][2]]}}, key = T;
            sort(key.begin(), key.end());
            pair<int, Tri> &F = faces[key];
            F.first++; F.second = T;
        }
    vector< vector<int> > bf(nv);// the border triangles of each vertex of Th
    for (int i = 0; i < Th.nbe; ++i) for (int j = 0; j < 3; ++j) bf[Th(Th.be(i)[j])].push_back(i);
    int nbe1 = 0;
    for (map< Tri, pair<int, Tri> >::const_iterator F = faces.begin(); F != faces.end(); ++F) if (F->second.first == 1) nbe1++;
    Vertex3 *v = new Vertex3[np];
    for (int p = 0; p < np; ++p) { v[p].x = P[p].x; v[p].y = P[p].y; v[p].z = P[p].z; v[p].lab = p < nt ? 0 : Th(bpt[p-nt]).lab; }
    Tet *t = new Tet[tets.size()];
    for (size_t i = 0; i < tets.size(); ++i) { int iv[4] = {tets[i][0], tets[i][1], tets[i][2], tets[i][3]}; t[i].set(v, iv, 0); }
    Triangle3 *b = new Triangle3[nbe1];
    nbe1 = 0;
    int ninner = 0;
    for (map< Tri, pair<int, Tri> >::const_iterator F = faces.begin(); F != faces.end(); ++F)
    {
        if (F->second.first != 1) continue;
        R3 M = (P[F->first[0]] + P[F->first[1]] + P[F->first[2]])/3.;
        // the label of the nearest border triangle of Th, among the ones of the border vertices of the face
        double dmin = 1e300; long lab = 0;
        for (int j = 0; j < 3; ++j)
        {
            if (F->first[j] < nt) { ninner++; continue; }
            const vector<int> &B = bf[bpt[F->first[j] - nt]];
            for (size_t q = 0; q < B.size(); ++q)
            {
                const Mesh3::BorderElement &E = Th.be(B[q]);
                R3 D = (R3(E[0]) + R3(E[1]) + R3(E[2]))/3. - M;
                double d = (D, D);
                if (d < dmin) { dmin = d; lab = E.lab; }
            }
        }
        if (dmin == 1e300)
            for (int i = 0; i < Th.nbe; ++i)
            {
                const Mesh3::BorderElement &E = Th.be(i);
                R3 D = (R3(E[0]) + R3(E[1]) + R3(E[2]))/3. - M;
                double d = (D, D);
                if (d < dmin) { dmin = d; lab = E.lab; }
            }
        int iv[3] = {F->second.second[0], F->second.second[1], F->second.second[2]};
        b[nbe1++].set(v, iv, lab);
    }
    if (ninner && verbosity)
        cout << "  barycentermesh: warning, " << ninner << " barycenters on the border of Th1 (Th1 does not cover Th there)" << endl;
    if (verbosity > 1)
        cout << "  barycentermesh (3d, with the border): " << np << " vertices (" << nt << " barycenters), " << tets.size()
             << " tetrahedra, " << nbe1 << " border triangles, " << nflat << " flat tetrahedra of the border removed" << endl;
    return new Mesh3(np, (int) tets.size(), nbe1, v, t, b);
}

// the number of tetrahedra of Th with 2 faces or more on the border
// an internal border face (2 tetrahedra): an interface between 2 regions, or an old interface between 2 processes
// kept in a local mesh (label -111111); not on the border of the domain
static bool InternalBorderFace(const Mesh3 &Th, int i)
{
    int f, k = Th.BoundaryElement(i, f), ff = f, kk = Th.ElementAdj(k, ff);
    return kk >= 0 && kk != k;
}

static int NbTetsTwoBorderFaces(const Mesh3 &Th, KN<int> &nbf)
{
    nbf.resize(Th.nt); nbf = 0;
    for (int i = 0; i < Th.nbe; ++i) { if (InternalBorderFace(Th, i)) continue; int f, k = Th.BoundaryElement(i, f); nbf[k]++; }
    int n = 0;
    for (int k = 0; k < Th.nt; ++k) if (nbf[k] >= 2) n++;
    return n;
}

// splitpbface(Th): the 3D version of buildmesh(..., splitpbedge=1), no tetrahedron with 2 faces on the border: each
// tetrahedron with 2 faces or more on the border is cut in 4 by its barycenter (a new vertex, label 0; the 4
// tetrahedra: one face of the tetrahedron each, its label); the other tetrahedra and the border are not changed
const Mesh3 *SplitPbFace(const Mesh3 *const &pTh)
{
    ffassert(pTh);
    const Mesh3 &Th = *pTh;
    KN<int> nbf;
    const int ns = NbTetsTwoBorderFaces(Th, nbf), nv = Th.nv + ns, nt = Th.nt + 3*ns;
    Vertex3 *v = new Vertex3[nv];
    for (int i = 0; i < Th.nv; ++i) { v[i].x = Th(i).x; v[i].y = Th(i).y; v[i].z = Th(i).z; v[i].lab = Th(i).lab; }
    Tet *t = new Tet[nt];
    int it = 0, iv = Th.nv;
    for (int k = 0; k < Th.nt; ++k)
    {
        int q[4] = {(int) Th(k, 0), (int) Th(k, 1), (int) Th(k, 2), (int) Th(k, 3)};
        if (nbf[k] < 2) { t[it++].set(v, q, Th[k].lab); continue; }
        R3 G = (R3(Th[k][0]) + R3(Th[k][1]) + R3(Th[k][2]) + R3(Th[k][3]))/4.;
        v[iv].x = G.x; v[iv].y = G.y; v[iv].z = G.z; v[iv].lab = 0;
        for (int f = 0; f < 4; ++f) { int p[4] = {q[0], q[1], q[2], q[3]}; p[f] = iv; t[it++].set(v, p, Th[k].lab); }
        iv++;
    }
    Triangle3 *b = new Triangle3[Th.nbe];
    for (int i = 0; i < Th.nbe; ++i)
    {
        const Mesh3::BorderElement &B = Th.be(i);
        int p[3] = {(int) Th(B[0]), (int) Th(B[1]), (int) Th(B[2])};
        b[i].set(v, p, B.lab);
    }
    if (verbosity > 1) cout << "  splitpbface: " << ns << " tetrahedra with 2 faces or more on the border cut in 4" << endl;
    Mesh3 *pTh2 = new Mesh3(nv, nt, Th.nbe, v, t, b);
    pTh2->BuildGTree();
    return pTh2;
}

const Mesh3 *BarycenterMesh3(const Mesh3 *const &pTh0, const long &method, bool border)
{
    ffassert(pTh0);
    // the internal border faces are ignored (as the internal border edges in 2D): the same mesh without them
    const Mesh3 *pTh = pTh0;
    Mesh3 *pThc = 0;
    {
        const Mesh3 &Th = *pTh0;
        int ni = 0;
        for (int i = 0; i < Th.nbe; ++i) if (InternalBorderFace(Th, i)) ni++;
        if (ni)
        {
            Vertex3 *v = new Vertex3[Th.nv];
            for (int i = 0; i < Th.nv; ++i) { v[i].x = Th(i).x; v[i].y = Th(i).y; v[i].z = Th(i).z; v[i].lab = Th(i).lab; }
            Tet *t = new Tet[Th.nt];
            for (int k = 0; k < Th.nt; ++k) { int q[4] = {(int) Th(k, 0), (int) Th(k, 1), (int) Th(k, 2), (int) Th(k, 3)}; t[k].set(v, q, Th[k].lab); }
            Triangle3 *b = new Triangle3[Th.nbe - ni];
            int nb = 0;
            for (int i = 0; i < Th.nbe; ++i)
            {
                if (InternalBorderFace(Th, i)) continue;
                const Mesh3::BorderElement &B = Th.be(i);
                int p[3] = {(int) Th(B[0]), (int) Th(B[1]), (int) Th(B[2])};
                b[nb++].set(v, p, B.lab);
            }
            pThc = new Mesh3(Th.nv, Th.nt, nb, v, t, b);
            pTh = pThc;
        }
    }
    Mesh3 *pTh1 = 0;
    // the default (method 0) is the Delaunay version: it does not depend on the numbering of Th (the dual cells do)
    if (method == 1) pTh1 = DualCellsBarycenterMesh3(*pTh);
    if (!pTh1 && method == 1) ExecError("barycentermesh: the dual cells are not all cut in tetrahedra of positive volume (method 1)");
    if (!pTh1)
    {
        // the condition of the Delaunay version (the dual cells do not need it)
        KN<int> nbf;
        const int n2 = NbTetsTwoBorderFaces(*pTh, nbf);
        if (n2 && verbosity)
            cout << "  barycentermesh: warning, " << n2 << " tetrahedra of Th with 2 faces or more on the border (Th = splitpbface(Th))" << endl;
        // the Delaunay triangulation of TetGen: in the plugin tetgen (it gives ffDelaunay3d when it is loaded), loaded
        // here if the script did not
        if (!ffDelaunay3d) load("tetgen");
        if (!ffDelaunay3d) ExecError("barycentermesh: this mesh needs the Delaunay triangulation of the plugin tetgen (not found)");
        pTh1 = border ? DelaunayBarycenterMesh3Border(*pTh) : DelaunayBarycenterMesh3(*pTh);
    }
    pTh1->BuildGTree();
    if (pThc) pThc->destroy();
    return pTh1;
}
const Mesh3 *BarycenterMesh3(const Mesh3 *const &pTh0, const long &method) { return BarycenterMesh3(pTh0, method, false); }
const Mesh3 *BarycenterMesh3(const Mesh3 *const &pTh) { return BarycenterMesh3(pTh, 0L, false); }

// barycentermesh(Th, owned=D[]): the part of Th1 = barycentermesh(Th) of a process (the parallel scripts with the two
//   meshes: Th the local mesh with its overlap, D[] (P0 on Th, the partition of unity of a P0 Mat) 1 on the cells of
//   the process). An element of Th1 joins the barycenters of cells which can belong to several processes: it is
//   given to the process of the cell of its smallest vertex (x, then y, then z, with a tolerance on the equal
//   coordinates): the same choice on all the processes without any communication, so the parts of the processes
//   are a partition of the mesh of the barycenters of the whole mesh. The result: the elements of the process,
//   their vertices (renumbered: no longer the vertex i = the cell i), the border elements of Th1 on them with their
//   labels and the new border (between an element kept and one which is not) with the label -111111, as
//   trunc(Th1, keep > 0.5, label=-111111).
static const Mesh2 *OwnedPart2d(const Mesh2 *pTh1, const KN<double> &owned, const Mesh2 *pTh)
{
    const Mesh2 &Th1 = *pTh1;
    const int nc = owned.N();// the vertices 0..nc-1: the cells of Th; the other ones (addborder=1): the border of Th
    if (nc != pTh->nt || nc > Th1.nv) ExecError("barycentermesh: owned= must have one value by cell of Th (P0 on Th)");
    R2 Pn, Px;
    Th1.BoundingBox(Pn, Px);
    const double tol = 1e-10*max(Px.x - Pn.x, Px.y - Pn.y);
    vector<int> kept;
    for (int k = 0; k < Th1.nt; ++k)
    {
        int im = -1;// the smallest vertex among the barycenters
        for (int j = 0; j < 3; ++j)
        {
            int iv = Th1(k, j);
            if (iv >= nc) continue;// a vertex of the border of Th: no cell
            if (im < 0) { im = iv; continue; }
            double dx = Th1(iv).x - Th1(im).x;
            if (dx < -tol || (dx <= tol && Th1(iv).y < Th1(im).y)) im = iv;
        }
        if (im < 0)// 3 vertices on the border: the cell of Th of the barycenter of the triangle
        {
            R2 G = (R2(Th1[k][0]) + R2(Th1[k][1]) + R2(Th1[k][2]))/3., Phat;
            bool outside;
            const Mesh2::Element *K = pTh->Find(G, Phat, outside);
            im = (*pTh)(K);
        }
        if (owned[im] > 0.5) kept.push_back(k);
    }
    if (kept.empty()) ExecError("barycentermesh: no element of Th1 for this process (owned=)");
    vector<int> nn(Th1.nv, -1);
    for (size_t q = 0; q < kept.size(); ++q) for (int j = 0; j < 3; ++j) nn[Th1(kept[q], j)] = 0;
    int nv = 0;
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] == 0) nn[i] = nv++;
    vector<R2> v(nv);
    vector<long> vlab(nv), t, tlab, be, belab;
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] >= 0) { v[nn[i]] = R2(Th1(i).x, Th1(i).y); vlab[nn[i]] = Th1(i).lab; }
    map< pair<int,int>, long > blab;// the labels of the border edges of Th1
    for (int i = 0; i < Mesh2dNbe(Th1); ++i)
    {
        int a = Th1(Mesh2dBe(Th1, i)[0]), b = Th1(Mesh2dBe(Th1, i)[1]);
        blab[make_pair(min(a,b), max(a,b))] = Mesh2dBe(Th1, i).lab;
    }
    const int nt = kept.size();
    map< pair<int,int>, int > edges;// the number of kept triangles of each edge (old numbers)
    map< pair<int,int>, pair<int,int> > oriented;// the edge oriented as in its triangle
    for (int q = 0; q < nt; ++q)
    {
        int iv[3] = {(int) Th1(kept[q], 0), (int) Th1(kept[q], 1), (int) Th1(kept[q], 2)};
        for (int e = 0; e < 3; ++e) t.push_back(nn[iv[e]]);
        tlab.push_back(Th1[kept[q]].lab);
        for (int e = 0; e < 3; ++e)
        {
            int a = iv[(e+1)%3], b = iv[(e+2)%3];
            pair<int,int> ab = make_pair(min(a,b), max(a,b));
            edges[ab]++; oriented[ab] = make_pair(a, b);
        }
    }
    for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end(); ++e)
        if (e->second == 1)
        {
            map< pair<int,int>, long >::const_iterator l = blab.find(e->first);
            const long lab = l != blab.end() ? l->second : -111111;// the border of Th1, or a new border
            be.push_back(nn[oriented[e->first].first]); be.push_back(nn[oriented[e->first].second]); belab.push_back(lab);
        }
    Mesh2 *p = Mesh2dNew((const Mesh2 *) 0, v, vlab, t, tlab, be, belab);
    return p;
}
static const Mesh2 *OwnedPart(const Mesh2 *pTh1, const KN<double> &owned, const Mesh2 *pTh) { return OwnedPart2d(pTh1, owned, pTh); }

// the curve version (meshL): the same rule, a segment of Th1 joins 2 middles of segments of Th (or a border point of Th
//   and the middle of its segment): it goes to the process of the segment of Th of its smallest middle (x, then y,
//   then z); the border of the part: the border points of Th1 kept with their labels, the ends between the processes
//   (a vertex of one kept segment, not on the border of Th1) with the label -111111
static const MeshL *OwnedPart(const MeshL *pTh1, const KN<double> &owned, const MeshL *pTh)
{
    const MeshL &Th1 = *pTh1;
    const int nc = owned.N();// the vertices 0..nc-1: the middles of the segments of Th; the other ones: its border points
    if (nc != pTh->nt || nc > Th1.nv) ExecError("barycentermesh: owned= must have one value by segment of Th (P0 on Th)");
    R3 Pn(1e300, 1e300, 1e300), Px(-1e300, -1e300, -1e300);
    for (int i = 0; i < Th1.nv; ++i)
    {
        const R3 P(Th1(i));
        Pn.x = min(Pn.x, P.x); Pn.y = min(Pn.y, P.y); Pn.z = min(Pn.z, P.z);
        Px.x = max(Px.x, P.x); Px.y = max(Px.y, P.y); Px.z = max(Px.z, P.z);
    }
    const double tol = 1e-10*max(max(Px.x - Pn.x, Px.y - Pn.y), Px.z - Pn.z);
    vector<int> kept;
    for (int k = 0; k < Th1.nt; ++k)
    {
        int im = -1;// the smallest vertex among the middles
        for (int j = 0; j < 2; ++j)
        {
            const int iv = Th1(k, j);
            if (iv >= nc) continue;// a border point of Th: no segment
            if (im < 0) { im = iv; continue; }
            const double dx = Th1(iv).x - Th1(im).x, dy = Th1(iv).y - Th1(im).y;
            if (dx < -tol || (dx <= tol && (dy < -tol || (dy <= tol && Th1(iv).z < Th1(im).z)))) im = iv;
        }
        if (im >= 0 && owned[im] > 0.5) kept.push_back(k);
    }
    if (kept.empty()) ExecError("barycentermesh: no element of Th1 for this process (owned=)");
    vector<int> nn(Th1.nv, -1), deg(Th1.nv, 0);
    for (size_t q = 0; q < kept.size(); ++q) for (int j = 0; j < 2; ++j) { nn[Th1(kept[q], j)] = 0; deg[Th1(kept[q], j)]++; }
    int nv = 0;
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] == 0) nn[i] = nv++;
    vector<long> blab(Th1.nv, LONG_MIN);// the labels of the border points of Th1
    for (int i = 0; i < Th1.nbe; ++i) blab[Th1(Th1.be(i)[0])] = Th1.be(i).lab;
    MeshL::Vertex *v = new MeshL::Vertex[nv];
    for (int i = 0; i < Th1.nv; ++i)
        if (nn[i] >= 0) { MeshL::Vertex &w = v[nn[i]]; w.x = Th1(i).x; w.y = Th1(i).y; w.z = Th1(i).z; w.lab = Th1(i).lab; }
    const int nt = kept.size();
    MeshL::Element *t = new MeshL::Element[nt];
    for (int q = 0; q < nt; ++q)
    {
        int e[2] = {nn[Th1(kept[q], 0)], nn[Th1(kept[q], 1)]};
        t[q].set(v, e, Th1[kept[q]].lab);
    }
    vector< pair<int,long> > bp;// the border points: of Th1, or the ends between the processes
    for (int i = 0; i < Th1.nv; ++i)
        if (nn[i] >= 0 && (blab[i] != LONG_MIN || deg[i] == 1)) bp.push_back(make_pair(nn[i], blab[i] != LONG_MIN ? blab[i] : -111111L));
    MeshL::BorderElement *b = new MeshL::BorderElement[bp.size()];
    for (size_t i = 0; i < bp.size(); ++i) { int pb[1] = {bp[i].first}; b[i].set(v, pb, bp[i].second); }
    MeshL *p = new MeshL(nv, nt, (int) bp.size(), v, t, b);
    p->BuildGTree();
    return p;
}

// the surface version (meshS): the same rule (the smallest vertex among the barycenters: x, then y, then z); each
// triangle of Th1 has a barycenter among its vertices
static const MeshS *OwnedPart(const MeshS *pTh1, const KN<double> &owned, const MeshS *pTh)
{
    const MeshS &Th1 = *pTh1;
    const int nc = owned.N();// the vertices 0..nc-1: the cells of Th; the other ones (addborder=1): the border of Th
    if (nc != pTh->nt || nc > Th1.nv) ExecError("barycentermesh: owned= must have one value by cell of Th (P0 on Th)");
    R3 Pn(1e300, 1e300, 1e300), Px(-1e300, -1e300, -1e300);
    for (int i = 0; i < Th1.nv; ++i)
    {
        const R3 P = Th1(i);
        Pn.x = min(Pn.x, P.x); Pn.y = min(Pn.y, P.y); Pn.z = min(Pn.z, P.z);
        Px.x = max(Px.x, P.x); Px.y = max(Px.y, P.y); Px.z = max(Px.z, P.z);
    }
    const double tol = 1e-10*max(Px.x - Pn.x, max(Px.y - Pn.y, Px.z - Pn.z));
    vector<int> kept;
    for (int k = 0; k < Th1.nt; ++k)
    {
        int im = -1;// the smallest vertex among the barycenters
        for (int j = 0; j < 3; ++j)
        {
            int iv = Th1(k, j);
            if (iv >= nc) continue;// a vertex of the border of Th: no cell
            if (im < 0) { im = iv; continue; }
            const double dx = Th1(iv).x - Th1(im).x, dy = Th1(iv).y - Th1(im).y;
            if (dx < -tol || (dx <= tol && (dy < -tol || (dy <= tol && Th1(iv).z < Th1(im).z)))) im = iv;
        }
        if (im >= 0 && owned[im] > 0.5) kept.push_back(k);
    }
    if (kept.empty()) ExecError("barycentermesh: no element of Th1 for this process (owned=)");
    vector<int> nn(Th1.nv, -1);
    for (size_t q = 0; q < kept.size(); ++q) for (int j = 0; j < 3; ++j) nn[Th1(kept[q], j)] = 0;
    int nv = 0;
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] == 0) nn[i] = nv++;
    MeshS::Vertex *v = new MeshS::Vertex[nv];
    for (int i = 0; i < Th1.nv; ++i)
        if (nn[i] >= 0) { v[nn[i]].x = Th1(i).x; v[nn[i]].y = Th1(i).y; v[nn[i]].z = Th1(i).z; v[nn[i]].lab = Th1(i).lab; }
    map< pair<int,int>, long > blab;// the labels of the border edges of Th1
    for (int i = 0; i < Th1.nbe; ++i)
    {
        int a = Th1(Th1.be(i)[0]), b = Th1(Th1.be(i)[1]);
        blab[make_pair(min(a,b), max(a,b))] = Th1.be(i).lab;
    }
    const int nt = kept.size();
    MeshS::Element *t = new MeshS::Element[nt];
    map< pair<int,int>, int > edges;// the number of kept triangles of each edge (old numbers)
    map< pair<int,int>, pair<int,int> > oriented;// the edge oriented as in its triangle
    for (int q = 0; q < nt; ++q)
    {
        int iv[3] = {(int) Th1(kept[q], 0), (int) Th1(kept[q], 1), (int) Th1(kept[q], 2)};
        int jv[3] = {nn[iv[0]], nn[iv[1]], nn[iv[2]]};
        t[q].set(v, jv, Th1[kept[q]].lab);
        for (int e = 0; e < 3; ++e)
        {
            int a = iv[(e+1)%3], b = iv[(e+2)%3];
            pair<int,int> ab = make_pair(min(a,b), max(a,b));
            edges[ab]++; oriented[ab] = make_pair(a, b);
        }
    }
    int nbe = 0;
    for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end(); ++e) if (e->second == 1) nbe++;
    MeshS::BorderElement *be = new MeshS::BorderElement[nbe];
    nbe = 0;
    for (map< pair<int,int>, int >::const_iterator e = edges.begin(); e != edges.end(); ++e)
        if (e->second == 1)
        {
            map< pair<int,int>, long >::const_iterator l = blab.find(e->first);
            const long lab = l != blab.end() ? l->second : -111111;// the border of Th1, or a new border
            int jb[2] = {nn[oriented[e->first].first], nn[oriented[e->first].second]};
            be[nbe++].set(v, jb, lab);
        }
    MeshS *p = new MeshS(nv, nt, nbe, v, t, be, false, false, false, 1, 1e-6, false, 10.);
    p->BuildGTree();
    return p;
}
static const Mesh3 *OwnedPart(const Mesh3 *pTh1, const KN<double> &owned, const Mesh3 *pTh)
{
    const Mesh3 &Th1 = *pTh1;
    const int nc = owned.N();// the vertices 0..nc-1: the cells of Th; the other ones: the border of Th
    if (nc != pTh->nt || nc > Th1.nv) ExecError("barycentermesh: owned= must have one value by cell of Th (P0 on Th)");
    R3 Pn(1e300, 1e300, 1e300), Px(-1e300, -1e300, -1e300);
    for (int i = 0; i < Th1.nv; ++i)
    {
        Pn.x = min(Pn.x, Th1(i).x); Pn.y = min(Pn.y, Th1(i).y); Pn.z = min(Pn.z, Th1(i).z);
        Px.x = max(Px.x, Th1(i).x); Px.y = max(Px.y, Th1(i).y); Px.z = max(Px.z, Th1(i).z);
    }
    const double tol = 1e-10*max(Px.x - Pn.x, max(Px.y - Pn.y, Px.z - Pn.z));
    vector<int> kept;
    for (int k = 0; k < Th1.nt; ++k)
    {
        int im = -1;// the smallest vertex among the barycenters
        for (int j = 0; j < 4; ++j)
        {
            int iv = Th1(k, j);
            if (iv >= nc) continue;// a vertex of the border of Th: no cell
            if (im < 0) { im = iv; continue; }
            double dx = Th1(iv).x - Th1(im).x, dy = Th1(iv).y - Th1(im).y;
            if (dx < -tol || (dx <= tol && (dy < -tol || (dy <= tol && Th1(iv).z < Th1(im).z)))) im = iv;
        }
        if (im < 0)// 4 vertices on the border: the cell of Th of the center of the tetrahedron
        {
            R3 C = ((R3(Th1[k][0]) + R3(Th1[k][1])) + (R3(Th1[k][2]) + R3(Th1[k][3])))/4., Phat;
            bool outside;
            const Tet *K = pTh->Find(C, Phat, outside);
            if (!K) continue;
            im = (*pTh)(K);
        }
        if (owned[im] > 0.5) kept.push_back(k);
    }
    if (kept.empty()) ExecError("barycentermesh: no element of Th1 for this process (owned=)");
    vector<int> nn(Th1.nv, -1);
    for (size_t q = 0; q < kept.size(); ++q) for (int j = 0; j < 4; ++j) nn[Th1(kept[q], j)] = 0;
    int nv = 0;
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] == 0) nn[i] = nv++;
    Vertex3 *v = new Vertex3[nv];
    for (int i = 0; i < Th1.nv; ++i) if (nn[i] >= 0) { v[nn[i]].x = Th1(i).x; v[nn[i]].y = Th1(i).y; v[nn[i]].z = Th1(i).z; v[nn[i]].lab = Th1(i).lab; }
    typedef std::array<int, 3> Face;
    map< Face, long > blab;// the labels of the border faces of Th1
    for (int i = 0; i < Th1.nbe; ++i)
    {
        const Mesh3::BorderElement &B = Th1.be(i);
        Face f = {(int) Th1(B[0]), (int) Th1(B[1]), (int) Th1(B[2])};
        std::sort(f.begin(), f.end());
        blab[f] = B.lab;
    }
    const int nt = kept.size();
    Tet *t = new Tet[nt];
    map< Face, int > faces;// the number of kept tetrahedra of each face (old numbers)
    map< Face, Face > oriented;// the face oriented as in its tetrahedron (outward)
    for (int q = 0; q < nt; ++q)
    {
        int iv[4] = {(int) Th1(kept[q], 0), (int) Th1(kept[q], 1), (int) Th1(kept[q], 2), (int) Th1(kept[q], 3)};
        int in[4] = {nn[iv[0]], nn[iv[1]], nn[iv[2]], nn[iv[3]]};
        t[q].set(v, in, Th1[kept[q]].lab);
        for (int f = 0; f < 4; ++f)
        {
            Face o = {iv[Tet::nvadj[f][0]], iv[Tet::nvadj[f][1]], iv[Tet::nvadj[f][2]]}, sf = o;
            std::sort(sf.begin(), sf.end());
            faces[sf]++; oriented[sf] = o;
        }
    }
    int nbe = 0;
    for (map< Face, int >::const_iterator e = faces.begin(); e != faces.end(); ++e) if (e->second == 1) nbe++;
    Triangle3 *b = new Triangle3[nbe];
    nbe = 0;
    for (map< Face, int >::const_iterator e = faces.begin(); e != faces.end(); ++e)
        if (e->second == 1)
        {
            map< Face, long >::const_iterator l = blab.find(e->first);
            const long lab = l != blab.end() ? l->second : -111111;// the border of Th1, or a new border
            const Face &o = oriented[e->first];
            int pp[3] = {nn[o[0]], nn[o[1]], nn[o[2]]};
            b[nbe++].set(v, pp, lab);
        }
    Mesh3 *p = new Mesh3(nv, nt, nbe, v, t, b);
    p->BuildGTree();
    return p;
}

// the operators barycentermesh(Th [, owned=D[]]) (mesh) and barycentermesh(Th [, method] [, owned=D[]]) (mesh3)
template<class MMesh>
class BarycenterMesh_Op : public E_F0mps
{
public:
    typedef const MMesh *pmm;
    Expression eTh, emethod;
    static const int n_name_param = 2;
    static basicAC_F0::name_and_type name_param[];
    Expression nargs[n_name_param];
    BarycenterMesh_Op(const basicAC_F0 &args, Expression th, Expression m) : eTh(th), emethod(m) { args.SetNameParam(n_name_param, name_param, nargs); }
    AnyType operator()(Stack stack) const;
};
template<class MMesh>
basicAC_F0::name_and_type BarycenterMesh_Op<MMesh>::name_param[] = { {"owned", &typeid(KN<double> *)}, {"addborder", &typeid(bool)} };
const MeshL *BarycenterMeshL(const MeshL *const &pTh);
static const MeshL *BarycenterMeshLBorder(const MeshL *const &pTh);
static const MeshS *BarycenterMeshSB(const MeshS *const &pTh, bool border);
static const MeshS *BarycenterMeshMethod(const MeshS *const &pTh, long, bool border) { return BarycenterMeshSB(pTh, border); }
static const Mesh2 *BarycenterMeshMethod(const Mesh2 *const &pTh, long, bool border) { return border ? BarycenterMeshBorder(pTh) : BarycenterMesh(pTh); }
static const MeshL *BarycenterMeshMethod(const MeshL *const &pTh, long, bool border) { return border ? BarycenterMeshLBorder(pTh) : BarycenterMeshL(pTh); }
static const Mesh3 *BarycenterMeshMethod(const Mesh3 *const &pTh, long method, bool border)
{
    return BarycenterMesh3(pTh, method, border);
}
template<class MMesh>
AnyType BarycenterMesh_Op<MMesh>::operator()(Stack stack) const
{
    pmm pTh = GetAny<pmm>((*eTh)(stack));
    const long method = emethod ? GetAny<long>((*emethod)(stack)) : 0L;
    KN<double> *owned = nargs[0] ? GetAny<KN<double> *>((*nargs[0])(stack)) : 0;
    const bool border = nargs[1] ? GetAny<bool>((*nargs[1])(stack)) : true;// the default: with the border of Th
    pmm pTh1 = BarycenterMeshMethod(pTh, method, border);
    if (owned)
    {
        pmm pPart = OwnedPart(pTh1, *owned, pTh);
        ((MMesh *) pTh1)->destroy();
        pTh1 = pPart;
    }
    Add2StackOfPtr2FreeRC(stack, (MMesh *) pTh1);
    return SetAny<pmm>(pTh1);
}
template<class MMesh>
class BarycenterMesh_OneOp : public OneOperator
{
public:
    bool withmethod;
    BarycenterMesh_OneOp() : OneOperator(atype<const MMesh *>(), atype<const MMesh *>()), withmethod(false) {}
    BarycenterMesh_OneOp(int) : OneOperator(atype<const MMesh *>(), atype<const MMesh *>(), atype<long>()), withmethod(true) {}
    E_F0 *code(const basicAC_F0 &args) const
    {
        Expression m = 0;
        if (withmethod) m = t[1]->CastTo(args[1]);
        return new BarycenterMesh_Op<MMesh>(args, t[0]->CastTo(args[0]), m);
    }
};

// ---------------------------------------------------------------------------------------------------------------------

// barycentermesh(ThL): the 1D version (meshL), the meshL Th1 whose vertices are the middles of the segments of Th (the
// vertex i of Th1: the middle of the segment i of Th): the values of a P0 function of Th are the values of a P1
// function of Th1, in the same order. A vertex of Th between 2 segments: one segment of Th1 between their middles, in
// the direction of the segments of Th (a branching vertex, more than 2 segments: the middles joined one after the
// other); the segments of Th1: label 0. The border of Th1: the middle of the segment of each border point of Th, with
// its label (a closed curve: no border). A middle in no segment of Th1 (a mesh of one segment): error
const MeshL *BarycenterMeshL(const MeshL *const &pTh)
{
    ffassert(pTh);
    const MeshL &Th = *pTh;
    const int nt = Th.nt, nv = Th.nv;
    vector< vector<int> > seg(nv);// the segments of each vertex
    for (int k = 0; k < nt; ++k) for (int j = 0; j < 2; ++j) seg[Th(k, j)].push_back(k);
    vector< pair<int,int> > edges;
    KN<int> used(nt); used = 0;
    for (int a = 0; a < nv; ++a)
        for (size_t q = 0; q + 1 < seg[a].size(); ++q)
        {
            int k0 = seg[a][q], k1 = seg[a][q+1];
            if (Th(k0, 1) != a && Th(k1, 1) == a) swap(k0, k1);// from the segment ending at a to the segment starting at a
            edges.push_back(make_pair(k0, k1));
            used[k0]++; used[k1]++;
        }
    for (int k = 0; k < nt; ++k)
        if (used[k] == 0) ExecError("barycentermesh (meshL): the middle of a segment in no segment of Th1 (a segment alone)");
    MeshL::Vertex *v = new MeshL::Vertex[nt];
    for (int k = 0; k < nt; ++k)
    {
        R3 G = (R3(Th[k][0]) + R3(Th[k][1]))/2.;
        v[k].x = G.x; v[k].y = G.y; v[k].z = G.z; v[k].lab = 0;
    }
    MeshL::Element *t = new MeshL::Element[edges.size()];
    for (size_t i = 0; i < edges.size(); ++i) { int e[2] = {edges[i].first, edges[i].second}; t[i].set(v, e, 0); }
    // the border: the middle of the segment of each border point of Th
    vector< pair<int,long> > bp;
    for (int i = 0; i < Th.nbe; ++i)
    {
        const int a = Th(Th.be(i)[0]);
        for (size_t q = 0; q < seg[a].size(); ++q) bp.push_back(make_pair(seg[a][q], (long) Th.be(i).lab));
    }
    MeshL::BorderElement *b = new MeshL::BorderElement[bp.size()];
    for (size_t i = 0; i < bp.size(); ++i) { int p[1] = {bp[i].first}; b[i].set(v, p, bp[i].second); }
    MeshL *pTh1 = new MeshL(nt, (int) edges.size(), (int) bp.size(), v, t, b);
    pTh1->BuildGTree();
    return pTh1;
}

// barycentermesh(ThL, addborder=1): the same with the border points of Th: the vertices are the middles of the segments of
//   Th (0..nt-1), then the border points of Th (nt, ...), each one joined to the middle of its segment; the border of
//   Th1: the border points of Th, with their labels
static const MeshL *BarycenterMeshLBorder(const MeshL *const &pTh)
{
    ffassert(pTh);
    const MeshL &Th = *pTh;
    const int nt = Th.nt, nv = Th.nv, nb = Th.nbe;
    vector< vector<int> > seg(nv);// the segments of each vertex
    for (int k = 0; k < nt; ++k) for (int j = 0; j < 2; ++j) seg[Th(k, j)].push_back(k);
    vector< pair<int,int> > edges;
    for (int a = 0; a < nv; ++a)
        for (size_t q = 0; q + 1 < seg[a].size(); ++q)
        {
            int k0 = seg[a][q], k1 = seg[a][q+1];
            if (Th(k0, 1) != a && Th(k1, 1) == a) swap(k0, k1);
            edges.push_back(make_pair(k0, k1));
        }
    MeshL::Vertex *v = new MeshL::Vertex[nt + nb];
    for (int k = 0; k < nt; ++k)
    {
        R3 G = (R3(Th[k][0]) + R3(Th[k][1]))/2.;
        v[k].x = G.x; v[k].y = G.y; v[k].z = G.z; v[k].lab = 0;
    }
    for (int i = 0; i < nb; ++i)
    {
        const int a = Th(Th.be(i)[0]);
        v[nt+i].x = Th(a).x; v[nt+i].y = Th(a).y; v[nt+i].z = Th(a).z; v[nt+i].lab = Th.be(i).lab;
        for (size_t q = 0; q < seg[a].size(); ++q)
        {
            const int k = seg[a][q];
            if (Th(k, 0) == a) edges.push_back(make_pair(nt + i, k)); else edges.push_back(make_pair(k, nt + i));// the direction of Th
        }
    }
    MeshL::Element *t = new MeshL::Element[edges.size()];
    for (size_t i = 0; i < edges.size(); ++i) { int e[2] = {edges[i].first, edges[i].second}; t[i].set(v, e, 0); }
    MeshL::BorderElement *b = new MeshL::BorderElement[nb];
    for (int i = 0; i < nb; ++i) { int p[1] = {nt + i}; b[i].set(v, p, Th.be(i).lab); }
    MeshL *pTh1 = new MeshL(nt + nb, (int) edges.size(), nb, v, t, b);
    pTh1->BuildGTree();
    return pTh1;
}

// barycentermesh(ThS): the surface version (meshS), the meshS Th1 whose vertices are the barycenters of the triangles
// of Th (the vertex i of Th1: the barycenter of the triangle i of Th): the values of a P0 function of Th are the
// values of a P1 function of Th1, in the same order. On the surface, no Delaunay triangulation: the dual cell of each
// vertex a of Th, the polygon of the barycenters of the triangles around a (closed by the segment between the first
// and the last one for a vertex of the border), cut in triangles (CutPolygon, seen along the normal at a), with the
// orientation of Th; the triangles of Th1: label 0. The border of Th1 (the edges of one triangle): the label of the
// nearest border edge of Th. A barycenter in no triangle of Th1: error
// border (the default of barycentermesh): after the barycenters, the vertices of the border of Th; around a vertex a
// of the border the triangles (a, 2 successive barycenters), and on each border edge (a, b) of Th the triangle (a, b,
// the barycenter of its triangle): Th1 covers Th, its border is the border of Th with its labels
static const MeshS *BarycenterMeshSB(const MeshS *const &pTh, bool border)
{
    ffassert(pTh);
    const MeshS &Th = *pTh;
    const int nt = Th.nt, nv = Th.nv;
    typedef std::array<int, 3> Tri;
    vector<R3> G(nt);// the barycenters
    for (int k = 0; k < nt; ++k) G[k] = (R3(Th[k][0]) + R3(Th[k][1]) + R3(Th[k][2]))/3.;
    vector<int> first(nv, -1);// a triangle of each vertex
    vector<R3> nrm(nv, R3(0., 0., 0.));// the normal at each vertex
    for (int k = 0; k < nt; ++k)
    {
        R3 N = R3(Th[k][0], Th[k][1])^R3(Th[k][0], Th[k][2]);
        for (int j = 0; j < 3; ++j) { first[Th(k, j)] = k; nrm[Th(k, j)] += N; }
    }
    // border: the vertices of the border of Th after the barycenters (bv[a]: the vertex of Th1 of the vertex a of Th)
    vector<int> bv(nv, -1);
    map< pair<int,int>, long > blabTh;// the labels of the border edges of Th
    int nb = 0;
    vector<bool> trueb(Th.nbe, false);// a border edge with one triangle (the internal border edges are ignored)
    if (border)
        for (int i = 0; i < Th.nbe; ++i)
        {
            int e0, k0 = Th.BoundaryElement(i, e0), ee = e0, kk = Th.ElementAdj(k0, ee);
            if (kk >= 0 && kk != k0) continue;
            trueb[i] = true;
            int ab[2];
            for (int j = 0; j < 2; ++j)
            {
                ab[j] = Th(Th.be(i)[j]);
                if (bv[ab[j]] < 0) { bv[ab[j]] = nt + nb++; G.push_back(R3(Th(ab[j]))); }
            }
            blabTh[make_pair(min(bv[ab[0]], bv[ab[1]]), max(bv[ab[0]], bv[ab[1]]))] = Th.be(i).lab;
        }
    vector<Tri> tris;
    KN<int> used(nt); used = 0;
    for (int a = 0; a < nv; ++a)
    {
        if (first[a] < 0) continue;
        // the 2 triangles adjacent to cur by its 2 edges containing a (-1: the border)
        auto nbrs = [&](int cur, int *n) {
            int q = 0;
            for (int l = 0; l < 3; ++l)
                if (Th(cur, l) != a) { int e = l, kk = Th.ElementAdj(cur, e); n[q++] = (kk >= 0 && kk != cur) ? kk : -1; }
        };
        const int k = first[a];
        int n[2], start = k;
        bool open = false;
        nbrs(k, n);
        if (n[0] < 0) open = true;
        else
        {// back to the border (open ring) or to k (closed ring)
            int p = k, c = n[0];
            for (int it = 0; it < nt && c != k; ++it)
            {
                int m[2]; nbrs(c, m);
                int nx = (m[0] == p) ? m[1] : m[0];
                if (nx < 0) { start = c; open = true; break; }
                p = c; c = nx;
            }
        }
        vector<int> ring(1, start);
        for (int prev = -1, cur = start; (int) ring.size() <= nt;)
        {
            int m[2]; nbrs(cur, m);
            int nx = (prev < 0) ? ((open && m[0] < 0) ? m[1] : m[0]) : ((m[0] == prev) ? m[1] : m[0]);
            if (nx < 0 || nx == start) break;
            ring.push_back(nx); prev = cur; cur = nx;
        }
        if (open && border && bv[a] >= 0)
        {// a vertex of the border: the triangles (a, 2 successive barycenters around a)
            for (size_t i = 0; i + 1 < ring.size(); ++i)
            {
                Tri T = {{bv[a], ring[i], ring[i+1]}};
                if ((((G[T[1]] - G[T[0]])^(G[T[2]] - G[T[0]])), nrm[a]) < 0) swap(T[1], T[2]);// the orientation of Th
                tris.push_back(T);
                used[ring[i]]++; used[ring[i+1]]++;
            }
            continue;
        }
        if (ring.size() < 3) continue;
        if (open)
        {// a vertex of the border: the polygon is closed by the segment (last, first); a on the side of the polygon (a
         // corner of Th going inside, more than a half turn of triangles around a): this segment is out of Th, no polygon
            const int m = ring.size();
            double tot = 0;
            for (int i = 1; i + 1 < m; ++i) tot += (((G[ring[i]] - G[ring[0]])^(G[ring[i+1]] - G[ring[0]])), nrm[a]);
            const double c = (((G[ring[0]] - G[ring[m-1]])^(R3(Th(a)) - G[ring[m-1]])), nrm[a]);
            if (c*tot > 1e-12*tot*tot) continue;
        }
        vector<Tri> PT;
        CutPolygon(G, ring, nrm[a], PT);
        for (size_t i = 0; i < PT.size(); ++i)
        {
            Tri T = PT[i];
            if ((((G[T[1]] - G[T[0]])^(G[T[2]] - G[T[0]])), nrm[a]) < 0) swap(T[1], T[2]);// the orientation of Th
            tris.push_back(T);
            for (int j = 0; j < 3; ++j) used[T[j]]++;
        }
    }
    if (border)// each border edge (a, b) of Th, in the triangle k: the triangle (a, b, barycenter of k)
        for (int i = 0; i < Th.nbe; ++i)
        {
            if (!trueb[i]) continue;
            int e, k = Th.BoundaryElement(i, e);
            Tri T = {{bv[Th(Th.be(i)[0])], bv[Th(Th.be(i)[1])], k}};
            const R3 Nk = R3(Th[k][0], Th[k][1])^R3(Th[k][0], Th[k][2]);
            if ((((G[T[1]] - G[T[0]])^(G[T[2]] - G[T[0]])), Nk) < 0) swap(T[1], T[2]);// the orientation of Th
            tris.push_back(T);
            used[k]++;
        }
    for (int k = 0; k < nt; ++k)
        if (used[k] == 0)
        {
            cerr << "  barycentermesh (meshS): the barycenter (" << G[k].x << ", " << G[k].y << ", " << G[k].z << ") of the triangle "
                 << k << " of Th is in no triangle of Th1" << endl;
            ExecError("barycentermesh (meshS): a barycenter in no triangle of Th1");
        }
    // the border: the edges of one triangle, the label of the nearest border edge of Th (among the ones of the vertices
    // of the 2 triangles of Th, all of them if none)
    vector< vector<int> > bf(nv);// the border edges of each vertex
    for (int i = 0; i < Th.nbe; ++i) for (int j = 0; j < 2; ++j) bf[Th(Th.be(i)[j])].push_back(i);
    map< pair<int,int>, pair<int, pair<int,int> > > edges;
    for (size_t i = 0; i < tris.size(); ++i)
        for (int j = 0; j < 3; ++j)
        {
            int p = tris[i][j], q = tris[i][(j+1)%3];
            pair<int, pair<int,int> > &E = edges[make_pair(min(p,q), max(p,q))];
            E.first++; E.second = make_pair(p, q);
        }
    int nbe1 = 0;
    for (map< pair<int,int>, pair<int, pair<int,int> > >::const_iterator E = edges.begin(); E != edges.end(); ++E) if (E->second.first == 1) nbe1++;
    MeshS::Vertex *v = new MeshS::Vertex[nt + nb];
    for (int k = 0; k < nt + nb; ++k) { v[k].x = G[k].x; v[k].y = G[k].y; v[k].z = G[k].z; v[k].lab = 0; }
    MeshS::Element *t = new MeshS::Element[tris.size()];
    for (size_t i = 0; i < tris.size(); ++i) { int iv[3] = {tris[i][0], tris[i][1], tris[i][2]}; t[i].set(v, iv, 0); }
    MeshS::BorderElement *b = new MeshS::BorderElement[nbe1];
    nbe1 = 0;
    for (map< pair<int,int>, pair<int, pair<int,int> > >::const_iterator E = edges.begin(); E != edges.end(); ++E)
    {
        if (E->second.first != 1) continue;
        const int k2[2] = {E->first.first, E->first.second};
        if (k2[0] >= nt || k2[1] >= nt)
        {// with the border of Th: a border edge of Th, with its label
            map< pair<int,int>, long >::const_iterator l = blabTh.find(E->first);
            int ivb[2] = {E->second.second.first, E->second.second.second};
            b[nbe1++].set(v, ivb, l != blabTh.end() ? l->second : 0);
            continue;
        }
        const R3 M = (G[k2[0]] + G[k2[1]])/2.;
        double dmin = 1e300; long lab = 0;
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 3; ++j)
            {
                const vector<int> &F = bf[Th(k2[i], j)];
                for (size_t q = 0; q < F.size(); ++q)
                {
                    const MeshS::BorderElement &B = Th.be(F[q]);
                    R3 D = (R3(B[0]) + R3(B[1]))/2. - M;
                    double d = (D, D);
                    if (d < dmin) { dmin = d; lab = B.lab; }
                }
            }
        if (dmin == 1e300)
            for (int i = 0; i < Th.nbe; ++i)
            {
                const MeshS::BorderElement &B = Th.be(i);
                R3 D = (R3(B[0]) + R3(B[1]))/2. - M;
                double d = (D, D);
                if (d < dmin) { dmin = d; lab = B.lab; }
            }
        int iv[2] = {E->second.second.first, E->second.second.second};
        b[nbe1++].set(v, iv, lab);
    }
    // 10.: no border edge added by the angle between 2 triangles (a closed surface: no border)
    MeshS *pTh1 = new MeshS(nt + nb, (int) tris.size(), nbe1, v, t, b, false, false, false, 1, 1e-6, false, 10.);
    pTh1->BuildGTree();
    return pTh1;
}
const MeshS *BarycenterMeshS(const MeshS *const &pTh) { return BarycenterMeshSB(pTh, false); }

// ============================================================================
// ========== registration of the operators in FreeFEM ========================
// ============================================================================
// in the kernel of FreeFEM: called at the start by msh3_Load_Init (msh3.cpp)
void Load_Init_barycentermesh() {
    // barycentermesh(Th [, owned=D[]]) (mesh), barycentermesh(Th [, method] [, owned=D[]]) (mesh3)
    Global.Add("barycentermesh", "(", new BarycenterMesh_OneOp<Mesh2>);
    Global.Add("barycentermesh", "(", new BarycenterMesh_OneOp<Mesh3>);
    Global.Add("barycentermesh", "(", new BarycenterMesh_OneOp<Mesh3>(1));
    Global.Add("splitpbface", "(", new OneOperator1_<pmesh3, pmesh3, E_F_F0_Add2RC<pmesh3, pmesh3> >(SplitPbFace));
    Global.Add("barycentermesh", "(", new BarycenterMesh_OneOp<MeshL>);
    Global.Add("barycentermesh", "(", new BarycenterMesh_OneOp<MeshS>);
}
