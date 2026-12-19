#pragma once
#include "DistributedMesh.hpp"

template<class Mesh>
class DGFESpace : public GFESpace<Mesh> {
public:
    CountPointer<const DistributedMesh<Mesh>> dmesh;
    // dof data (moved from v_dfes in lgfem.hpp)
    KN<KN<long>> dofIntersectionDof;
    KN<double> Ddof;
    double pouResidual = -1.0;
    mutable KN<long> loc2globDof, numberingDof;
    mutable long globalNdof = 0;
    mutable bool numberingBuilt = false, loc2globBuilt = false;
    mutable void* exchangeHandle = nullptr;

    DGFESpace(const DistributedMesh<Mesh>& D, const GTypeOfFE<Mesh>& tfe, int nbequibe = 0, int* equibe = nullptr);
    ~DGFESpace();
    const DistributedMesh<Mesh>& DTh() const { return *dmesh; }
    void ensureLoc2glob() const;
    void ensureNumbering() const;
    // Copy forbidden
    DGFESpace(const DGFESpace&) = delete;
    void operator=(const DGFESpace&) = delete;

private:
    void buildDistributedDofData();
public:
    // the boolean partition of unity of the dofs (Mat A(Udh, owned=true) of the plugin PETSc): 1 on the dofs owned by
    // this process, 0 otherwise; the dofs of an element: DTh.owned, the dofs of a vertex: DTh.ownedvertices (the
    // linked vertices of a periodic fespace: one dof, owned if one of them is). Built at the first call, no
    // communication. At the end of the class: the plugins built before keep the same layout.
    mutable KN<double> ownedDof;
    mutable bool ownedBuilt = false;
    void ensureOwned() const;
};