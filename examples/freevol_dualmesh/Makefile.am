############################################################################
# This file is part of FreeFEM.                                            #
#                                                                          #
# FreeFEM is free software: you can redistribute it and/or modify          #
# it under the terms of the GNU Lesser General Public License as           #
# published by the Free Software Foundation, either version 3 of           #
# the License, or (at your option) any later version.                      #
#                                                                          #
# FreeFEM is distributed in the hope that it will be useful,               #
# but WITHOUT ANY WARRANTY; without even the implied warranty of           #
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            #
# GNU Lesser General Public License for more details.                      #
#                                                                          #
# You should have received a copy of the GNU Lesser General Public License #
# along with FreeFEM. If not, see <http://www.gnu.org/licenses/>.          #
############################################################################
# SUMMARY : Makefile for FreeFEM
# LICENSE : LGPLv3
# ORG     : LJLL Universite Pierre et Marie Curie, Paris, FRANCE
# AUTHORS : ...
# E-MAIL  : ...

LOG_DRIVER = $(SHELL) $(top_srcdir)/bin/test-driver-ff
TESTS_ENVIRONMENT = TEST_FFPP=$(TEST_FFPP) TEST_FFPPMPI=$(TEST_FFPPMPI) FLAGS_FFPP=-nw LIST_CONDITIONAL="$(LIST_CONDITIONAL)"

all-local: all.edp freefem++.pref

# the sequential examples of FreeVol on the dual mesh (make check), in a folder by model (freevol_<model>/: advection,
# euler, igd and swtopo, the only ones in git, see .gitignore);
# the parallel examples (a line // NBPROC n) are run by ff-mpirun (TEST_FFPPMPI) on n processes, only with MPI and
# PETSc (and ParMmg for parmmg3d, parmmgs); the long ones are shortened by a line // PARAM -Tf ... (bin/test-driver-ff)
TESTS_DDM = freevol_advection/freevol_advectiondm1d_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm1d_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm1d_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm1d_viscous_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm1d_viscous_periodic_adapt_ddm.edp \
	freevol_igd/freevol_igddm1d_periodic_adapt_ddm.edp \
	freevol_swtopo/freevol_swtopodm1d_periodic_adapt_ddm.edp \
	freevol_advection/freevol_advectiondm2d_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm2d_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm2d_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm2d_viscous_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm2d_viscous_periodic_adapt_ddm.edp \
	freevol_igd/freevol_igddm2d_periodic_adapt_ddm.edp \
	freevol_swtopo/freevol_swtopodm2d_periodic_adapt_ddm.edp

TESTS_DDM_PARMMG = freevol_advection/freevol_advectiondm3d_periodic_adapt_ddm.edp \
	freevol_advection/freevol_advectiondmS_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm3d_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm3d_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm3d_viscous_adapt_ddm.edp \
	freevol_euler/freevol_eulerdm3d_viscous_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdmS_periodic_adapt_ddm.edp \
	freevol_euler/freevol_eulerdmS_viscous_periodic_adapt_ddm.edp \
	freevol_igd/freevol_igddm3d_periodic_adapt_ddm.edp \
	freevol_igd/freevol_igddmS_periodic_adapt_ddm.edp \
	freevol_swtopo/freevol_swtopodm3d_periodic_adapt_ddm.edp \
	freevol_swtopo/freevol_swtopodmS_periodic_adapt_ddm.edp

# the examples which need UMFPACK (sparsesolver: GMRES without UMFPACK, which does not converge here)
TESTS_UMFPACK = freevol_euler/freevol_eulerdm1d_viscous.edp \
	freevol_euler/freevol_eulerdm1d_viscous_adapt.edp \
	freevol_euler/freevol_eulerdm1d_viscous_exact_adapt.edp \
	freevol_euler/freevol_eulerdm1d_viscous_periodic_adapt.edp \
	freevol_euler/freevol_eulerdm2d_viscous.edp \
	freevol_euler/freevol_eulerdm2d_viscous_adapt.edp \
	freevol_euler/freevol_eulerdm2d_viscous_periodic_adapt.edp \
	freevol_euler/freevol_eulerdm3d_viscous.edp

# the examples which need the plugin mmg (mmg3d, mmgs)
TESTS_MMG = freevol_advection/freevol_advectiondm3d_periodic_adapt.edp \
	freevol_advection/freevol_advectiondmS_periodic_adapt.edp \
	freevol_euler/freevol_eulerdm3d_adapt.edp \
	freevol_euler/freevol_eulerdm3d_periodic_adapt.edp \
	freevol_euler/freevol_eulerdmS_periodic_adapt.edp \
	freevol_igd/freevol_igddm3d_periodic_adapt.edp \
	freevol_igd/freevol_igddmS_periodic_adapt.edp \
	freevol_swtopo/freevol_swtopodm3d_periodic_adapt.edp \
	freevol_swtopo/freevol_swtopodmS_periodic_adapt.edp

# the examples which need mmg and UMFPACK
TESTS_MMG_UMFPACK = freevol_euler/freevol_eulerdm3d_viscous_adapt.edp \
	freevol_euler/freevol_eulerdm3d_viscous_periodic_adapt.edp \
	freevol_euler/freevol_eulerdmS_viscous_periodic_adapt.edp

# the examples which need mmg and tetgen (the surfaces: Sphere of MeshSurface.idp)
TESTS_MMG_TETGEN = freevol_advection/freevol_advectiondmS.edp \
	freevol_euler/freevol_eulerdmS.edp \
	freevol_igd/freevol_igddmS.edp \
	freevol_swtopo/freevol_swtopodmS.edp

# the examples which need mmg, tetgen and UMFPACK
TESTS_MMG_TETGEN_UMFPACK = freevol_euler/freevol_eulerdmS_viscous.edp

TESTS_SEQ = freevol_advection/freevol_advectiondm1d.edp \
	freevol_advection/freevol_advectiondm1d_periodic_adapt.edp \
	freevol_advection/freevol_advectiondm2d.edp \
	freevol_advection/freevol_advectiondm2d_periodic_adapt.edp \
	freevol_advection/freevol_advectiondm3d.edp \
	freevol_euler/freevol_eulerdm1d.edp \
	freevol_euler/freevol_eulerdm1d_adapt.edp \
	freevol_euler/freevol_eulerdm1d_periodic_adapt.edp \
	freevol_euler/freevol_eulerdm2d.edp \
	freevol_euler/freevol_eulerdm2d_adapt.edp \
	freevol_euler/freevol_eulerdm2d_periodic_adapt.edp \
	freevol_euler/freevol_eulerdm3d.edp \
	freevol_igd/freevol_igddm1d.edp \
	freevol_igd/freevol_igddm1d_periodic_adapt.edp \
	freevol_igd/freevol_igddm2d.edp \
	freevol_igd/freevol_igddm2d_periodic_adapt.edp \
	freevol_igd/freevol_igddm3d.edp \
	freevol_swtopo/freevol_swtopodm1d.edp \
	freevol_swtopo/freevol_swtopodm1d_periodic_adapt.edp \
	freevol_swtopo/freevol_swtopodm2d.edp \
	freevol_swtopo/freevol_swtopodm2d_periodic_adapt.edp \
	freevol_swtopo/freevol_swtopodm3d.edp

TESTS = $(TESTS_SEQ) $(TESTS_UMFPACK) $(TESTS_MMG) $(TESTS_MMG_UMFPACK) $(TESTS_MMG_TETGEN) $(TESTS_MMG_TETGEN_UMFPACK) $(TESTS_DDM) $(TESTS_DDM_PARMMG)

if UMFPACK
CONDITIONAL_UMFPACK = $(TESTS_UMFPACK)
endif UMFPACK

if MMG
CONDITIONAL_MMG = $(TESTS_MMG)
if TETGEN
CONDITIONAL_MMG_TETGEN = $(TESTS_MMG_TETGEN)
endif TETGEN
if UMFPACK
CONDITIONAL_MMG_UMFPACK = $(TESTS_MMG_UMFPACK)
if TETGEN
CONDITIONAL_MMG_TETGEN_UMFPACK = $(TESTS_MMG_TETGEN_UMFPACK)
endif TETGEN
endif UMFPACK
endif MMG

if MPI
if PETSC
CONDITIONAL_DDM = $(TESTS_DDM)
if PARMMG
CONDITIONAL_DDM_PARMMG = $(TESTS_DDM_PARMMG)
endif PARMMG
endif PETSC
endif MPI

LIST_CONDITIONAL = $(TESTS_SEQ) $(CONDITIONAL_UMFPACK) $(CONDITIONAL_MMG) $(CONDITIONAL_MMG_UMFPACK) $(CONDITIONAL_MMG_TETGEN) $(CONDITIONAL_MMG_TETGEN_UMFPACK) $(CONDITIONAL_DDM) $(CONDITIONAL_DDM_PARMMG)

EXTRA_DIST = freevol_advection/*.edp freevol_euler/*.edp freevol_euler/*.idp freevol_igd/*.edp freevol_igd/*.idp \
	freevol_swtopo/*.edp freevol_swtopo/*.idp

all.edp: Makefile
	(echo "NoGraphicWindow=true;NoUseOfWait=true;int verbosityy=verbosity;int MEM1234=storageused();"; \
	for i in *`ls *.edp|grep -v -E '^(all|regtests|makeref|ref)\.edp$$'` ; do \
		echo ' cout << "--------- file : '$$i' --------------------------------------------------------" << endl;' ;\
		echo "verbosity=verbosityy;searchMethod=0;" ; \
		echo \{ include \"$$i\"\;\}\; ;\
		echo ' cout << " mem leak = " <<storageused() - MEM1234 << endl << "------------------------------------------------------------------------------ " << endl;' ;\
	done) > $@


freefem++.pref:Makefile
	echo includepath = \"../../idp/\" > freefem++.pref
	echo loadpath = \"../../plugin/seq/\" >> freefem++.pref
	echo loadpath += \"../../plugin/mpi/\" >> freefem++.pref

FORCE:
