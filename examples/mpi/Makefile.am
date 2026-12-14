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
.NOTPARALLEL:
LOG_DRIVER = $(SHELL) $(top_srcdir)/bin/test-driver-ff
TESTS_ENVIRONMENT = TEST_FFPP=$(TEST_FFPPMPI) FLAGS_FFPP="-np 4 -nw" LIST_CONDITIONAL="$(LIST_CONDITIONAL)"

all-local: freefem++.pref

TESTS_MPI =  \
	cmaes-mpi-VarIneq.edp \
	essai.edp \
	mortar-DN-4-mpi.edp \
	MPICGLap.edp

TESTS_MPI_METIS = DDM-Schwarz-Lame-2d.edp \
	DDM-Schwarz-Lame-3d.edp \
	DDM-Schwarz-Lap-2dd.edp \
	DDM-Schwarz-Lap-3d.edp \
	DDM-Schwarz-Stokes-2d.edp \
	MPIGMRES2D.edp \
	MPIGMRES3D.edp \
	test_distribute_scatter.edp

# distributed 2D mesh (Dmesh2); not on Windows, where the native distributed meshes are built in libff.dll without
# MPI (one process): Dmesh2 alone, and with the solvers of PETSc
TESTS_MPI_METIS_DMESH2 = test_distribute2d.edp \
	test_interpolationDMeshes2d.edp \
	test_plotDistributed2d.edp

TESTS_MPI_METIS_PETSC = distributedmesh2.edp \
	test_distributedSolver2d.edp \
	test_periodicDistributed2d.edp

TESTS_MPI_METIS_PARMETIS = parmetis-3d.edp \
	parmetis.edp

TESTS_MPI_MUMPS = cavityNewton-MUMPS.edp \
	LaplaceRT-3d-matrix-mumps.edp \
	MUMPS.edp \
	NSI3d-carac-mumps.edp \
	Stokes-v1-matrix-mumps.edp \
	Stokes-v2-matrix-mumps.edp \
	Stokes-v3-matrix-mumps.edp \
	testsolver_MUMPS.edp \
	VG.edp
TESTS_MPI_MUMPS_ARPACK = LapMPIEigenValue.edp

TESTS_MPI_METIS_PARMMG = parmmg.edp

if MPI
CONDITIONAL_MPI =  $(TESTS_MPI)

if METIS
CONDITIONAL_MPI_METIS = $(TESTS_MPI_METIS)

if PARMETIS
CONDITIONAL_MPI_METIS_PARMETIS = $(TESTS_MPI_METIS_PARMETIS)
endif PARMETIS

if PARMMG
CONDITIONAL_MPI_METIS_PARMMG = $(TESTS_MPI_METIS_PARMMG)
endif PARMMG

if !FFCS_WINDOWS
CONDITIONAL_MPI_METIS_DMESH2 = $(TESTS_MPI_METIS_DMESH2)
if PETSC
CONDITIONAL_MPI_METIS_PETSC = $(TESTS_MPI_METIS_PETSC)
endif PETSC
endif !FFCS_WINDOWS
endif METIS

if MUMPS
CONDITIONAL_MPI_MUMPS = $(TESTS_MPI_MUMPS)
if ARPACK
CONDITIONAL_MPI_MUMPS_ARPACK = $(TESTS_MPI_MUMPS_ARPACK)
endif ARPACK
endif MUMPS

endif MPI

TESTS = $(TESTS_MPI) \
	$(TESTS_MPI_METIS) \
	$(TESTS_MPI_METIS_PARMETIS) \
	$(TESTS_MPI_METIS_PARMMG) \
	$(TESTS_MPI_METIS_DMESH2) \
	$(TESTS_MPI_METIS_PETSC) \
	$(TESTS_MPI_MUMPS) \
	$(TESTS_MPI_MUMPS_ARPACK)

LIST_CONDITIONAL = $(CONDITIONAL_MPI) \
	$(CONDITIONAL_MPI_METIS) \
	$(CONDITIONAL_MPI_METIS_PARMETIS) \
	$(CONDITIONAL_MPI_METIS_PARMMG) \
	$(CONDITIONAL_MPI_METIS_DMESH2) \
	$(CONDITIONAL_MPI_METIS_PETSC) \
	$(CONDITIONAL_MPI_MUMPS) \
	$(CONDITIONAL_MPI_MUMPS_ARPACK)

EXTRA_DIST = *.edp

freefem++.pref: Makefile
	echo "loadpath = ../../plugin/mpi/" > freefem++.pref
	echo "loadpath += ../../plugin/seq/" >>freefem++.pref
	echo "includepath = ../../idp/" >> freefem++.pref

clean-local:
	@for file in *.edp; do \
		base=$${file%.edp}; \
		if test -f "$$base.md"; then \
			rm -f "$$file"; \
		fi; \
	done
