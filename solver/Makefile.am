# -*- Mode: makefile  -*-
# $Id$


noinst_LIBRARIES = libffsolve.a

libffsolve_a_SOURCES	= FatBoundary.cpp \
	Method.cpp \
	ParametersInitialization.cpp \
	PDESolution.cpp \
	PDESolver.cpp \
	FictitiousDomainMethod.cpp \
	PenalizedFictitousDomain.cpp \
	EliminatedFictitiousDomain.cpp \
	FiniteElementMethod.cpp \
	Structured3DMesh.cpp \
	MeshOfHexahedra.cpp \
	MeshOfTetrahedra.cpp \
	ConnectivityBuilder.cpp \
	Cell.cpp \
	Domain.cpp \
	Hexahedron.cpp \
	Vertex.cpp \
	Convection.cpp \
	Edge.cpp \
	QuadratureFormula.cpp \
	SolverDriver.cpp \
	Tetrahedron.cpp \
	Q1FiniteElement.cpp \
	P1FiniteElement.cpp \
	ElementaryMatrixSet.cpp \
	UserFunction.cpp \
	DiscretizedOperators.cpp \
	ConformTransformation.cpp \
	BoundarySurfaceMesh.cpp \
	BoundaryConditionDiscretizationElimination.cpp \
	BoundaryConditionDiscretizationPenalty.cpp \
	MeshWriter.cpp \
	MeshReader.cpp \
	MeshSimplifier.cpp \
	MeshTetrahedrizor.cpp \
	SurfaceMeshGenerator.cpp \
	MatrixManagement.cpp \
	KrylovSolver.cpp \
	triangulation.cpp

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

INCLUDES = -I. -I../algebra -I../geometry -I../language -I../utils -I../modules/ilufact -I../modules/pscr -I../utils
