# -*- Mode: makefile  -*-
# $Id$

if USES_PETSC
AM_CXXFLAGS=@MPI_CXXFLAGS@ @PETSC_CXXFLAGS@
PETSC_SOURCES= \
	PETScKrylovSolver.cpp \
	PETScMatrix.cpp
endif # USES_PETSC

noinst_HEADERS	= \
	noblitz.h \
	Array3DShape.hpp \
	BaseMatrix.hpp \
	BaseVector.hpp \
	BiConjugateGradient.hpp \
	BiConjugateGradientOptions.hpp \
	BiConjugateGradientStabilized.hpp \
	BiConjugateGradientStabilizedOptions.hpp \
	ConjugateGradient.hpp \
	ConjugateGradientOptions.hpp \
	DiagPrecond.hpp \
	DoubleHashedMatrix.hpp \
	IdentityPrecond.hpp \
	IncompleteCholeskiFactorization.hpp \
	MultiGrid.hpp \
	MultiGridOptions.hpp \
	Preconditioner.hpp \
	PETScKrylovSolver.hpp \
	PETScMatrix.hpp \
	SparseMatrix.hpp \
	Structured3DVector.hpp \
	TermToTerm.hpp \
	TinyMatrix.hpp \
	TinyVector.hpp \
	UnAssembledMatrix.hpp \
	Vector.hpp


noinst_LIBRARIES = libffalgebra.a

libffalgebra_a_SOURCES	= \
	$(PETSC_SOURCES) \
	UnAssembledMatrix.cpp 

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

