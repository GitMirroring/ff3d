# -*- Mode: makefile  -*-
# $Id$

noinst_HEADERS	= BaseFEMDiscretization.hpp Boundary.hpp BoundaryCondition.hpp BoundaryConditionCommonFEMDiscretization.hpp \
BoundaryConditionDiscretization.hpp BoundaryConditionDiscretizationElimination.hpp BoundaryConditionDiscretizationFEM.hpp BoundaryConditionDiscretizationPenalty.hpp \
BoundaryConditionFDMDiscretization.hpp BoundaryConditionSet.hpp BoundaryConditionSurfaceMeshAssociation.hpp BoundaryMeshAssociation.hpp \
BoundaryPOVRay.hpp BoundaryReferences.hpp BoundarySurfaceMesh.hpp CartesianHexahedron.hpp \
Cell.hpp CellByEdges.hpp CellDuplicator.hpp ComponentBoundaryConditions.hpp \
ConformTransformation.hpp Connectivity.hpp ConnectivityBuilder.hpp Convection.hpp \
DegreeOfFreedomFDMSet.hpp DegreeOfFreedomSet.hpp Dirichlet.hpp Discretization.hpp \
DiscretizedOperators.hpp DivMuGrad.hpp Domain.hpp Edge.hpp \
ElementaryMatrixSet.hpp EliminatedFictitiousDomain.hpp EliminatedFictitiousDomainOptions.hpp FEMDiscretization.hpp \
FatBoundary.hpp FatBoundaryOptions.hpp FictitiousDomainMethod.hpp FiniteElementMethod.hpp \
FiniteElementTraits.hpp FirstOrderOperator.hpp Fourrier.hpp Hexahedron.hpp \
HexahedronByEdges.hpp Index.hpp KrylovSolver.hpp KrylovSolverOptionalInformations.hpp \
KrylovSolverOptions.hpp LagrangianFiniteElement.hpp MassOperator.hpp MatrixManagement.hpp \
MemoryManagerOptions.hpp Mesh.hpp MeshExtractor.hpp MeshGenerator.hpp \
MeshOfHexahedra.hpp MeshOfTetrahedra.hpp MeshReader.hpp MeshSimplifier.hpp \
MeshTetrahedrizor.hpp MeshWriter.hpp Method.hpp Neumann.hpp \
P1FiniteElement.hpp PDE.hpp PDECondition.hpp PDEOperator.hpp \
PDEOperatorSum.hpp PDEProblem.hpp PDESolution.hpp PDESolver.hpp \
PDESystem.hpp POVRayReferences.hpp ParametersInitialization.hpp PenalizedFictitousDomain.hpp \
PenalizedFictitousDomainOptions.hpp Problem.hpp Q1FiniteElement.hpp Quadrangle.hpp \
QuadratureFormula.hpp Reference.hpp SecondOrderOperator.hpp Solution.hpp \
Solver.hpp SolverDriver.hpp SolverDriverOptions.hpp Structured3DMesh.hpp \
Structured3DMeshShape.hpp SurfElem.hpp SurfaceMesh.hpp SurfaceMeshGenerator.hpp \
SurfaceMeshOfQuadrangles.hpp SurfaceMeshOfTriangles.hpp Tetrahedron.hpp TetrahedronByEdges.hpp \
Triangle.hpp UserFunction.hpp VariationalBilinearBorderOperator.hpp VariationalBilinearOperator.hpp \
VariationalBorderOperator.hpp VariationalBorderOperatorAlphaUV.hpp VariationalBorderOperatorFV.hpp VariationalLinearBorderOperator.hpp \
VariationalLinearOperator.hpp VariationalOperator.hpp VariationalOperatorAlphaDxUDxV.hpp VariationalOperatorAlphaUV.hpp \
VariationalOperatorFV.hpp VariationalOperatorFdxGV.hpp VariationalOperatorFgradGgradV.hpp VariationalOperatorMuGradUGradV.hpp \
VariationalOperatorNuDxUV.hpp VariationalOperatorNuUdxV.hpp VariationalProblem.hpp VectorialPDEOperator.hpp \
Vertex.hpp VerticesSet.hpp connected_triangle.hpp triangulation.hpp 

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
	triangulation.cpp \
	HamiltonJacobiMethod.cpp

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

