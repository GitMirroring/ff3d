# -*- Mode: makefile  -*-
# $Id$

noinst_HEADERS	=					\
	BooleanExpression.hpp				\
	BoundaryConditionExpression.hpp			\
	BoundaryConditionExpressionDirichlet.hpp	\
	BoundaryConditionExpressionFourrier.hpp		\
	BoundaryConditionExpressionNeumann.hpp		\
	BoundaryConditionListExpression.hpp		\
	BoundaryExpression.hpp				\
	BoundaryExpressionList.hpp			\
	BoundaryExpressionPOVRay.hpp			\
	BoundaryExpressionSurfaceMesh.hpp		\
	BoundaryExpressionReferences.hpp		\
	DomainExpression.hpp				\
	DomainExpressionAnalytic.hpp			\
	DomainExpressionSet.hpp				\
	DomainExpressionUndefined.hpp			\
	DomainExpressionVariable.hpp			\
	EmbededFunctions.hpp				\
	Expression.hpp					\
	FFLexer.hpp					\
	FieldExpression.hpp				\
	FieldExpressionList.hpp				\
	FunctionExpression.hpp				\
	FunctionExpressionBinaryOperation.hpp		\
	FunctionExpressionCFunction.hpp			\
	FunctionExpressionComposed.hpp			\
	FunctionExpressionConstant.hpp			\
	FunctionExpressionConvection.hpp		\
	FunctionExpressionDerivative.hpp		\
	FunctionExpressionDomainCharacteristic.hpp	\
	FunctionExpressionFEM.hpp			\
	FunctionExpressionIntegrate.hpp			\
	FunctionExpressionLinearBasis.hpp		\
	FunctionExpressionMeshCharacteristic.hpp	\
	FunctionExpressionMeshReferences.hpp		\
	FunctionExpressionNormalComponent.hpp		\
	FunctionExpressionNot.hpp			\
	FunctionExpressionObjectCharacteristic.hpp	\
	FunctionExpressionRead.hpp			\
	FunctionExpressionUnaryMinus.hpp		\
	FunctionExpressionValue.hpp			\
	FunctionExpressionVariable.hpp			\
	Information.hpp					\
	InsideExpression.hpp				\
	InsideListExpression.hpp			\
	Instruction.hpp					\
	IntegratedExpression.hpp			\
	IntegratedOperatorExpression.hpp		\
	Lexer.hpp					\
	LinearExpression.hpp				\
	MeshExpression.hpp				\
	MultiLinearExpression.hpp			\
	MultiLinearFormExpression.hpp			\
	OptionExpression.hpp				\
	OFStreamExpression.hpp				\
	OFStreamExpressionUndefined.hpp			\
	OFStreamExpressionValue.hpp			\
	OFStreamExpressionVariable.hpp			\
	OStreamExpression.hpp				\
	OStreamExpressionList.hpp			\
	PDEEquationExpression.hpp			\
	PDEOperatorExpression.hpp			\
	PDEOperatorSumExpression.hpp			\
	PDEProblemExpression.hpp			\
	PDESystemExpression.hpp				\
	POVLexer.hpp					\
	ProblemExpression.hpp				\
	RealExpression.hpp				\
	SceneExpression.hpp				\
	SolutionExpression.hpp				\
	SolverExpression.hpp				\
	SolverOptionsExpression.hpp			\
	StringExpression.hpp				\
	SubOptionExpression.hpp				\
	SubOptionListExpression.hpp			\
	TestFunctionExpressionList.hpp			\
	UnknownExpression.hpp				\
	UnknownExpressionDeclaration.hpp		\
	UnknownExpressionFunction.hpp			\
	UnknownListExpression.hpp			\
	Variable.hpp					\
	VariableLexerRepository.hpp			\
	VariableRepository.hpp				\
	VariationalDirichletListExpression.hpp		\
	VariationalFormulaExpression.hpp		\
	VariationalOperatorExpression.hpp		\
	VariationalProblemExpression.hpp		\
	Vector3Expression.hpp				\
	parse.pov.hpp					\
	parse.ff.hpp

noinst_LIBRARIES=libpovlanguage.a libfflanguage.a

libpovlanguage_a_SOURCES=POVLexer.cpp parse.pov.yy

libfflanguage_a_SOURCES=FFLexer.cpp			\
							\
	BooleanExpression.cpp				\
	BoundaryConditionExpression.cpp			\
	BoundaryConditionExpressionDirichlet.cpp	\
	BoundaryConditionExpressionFourrier.cpp		\
	BoundaryConditionExpressionNeumann.cpp		\
	BoundaryConditionListExpression.cpp		\
	BoundaryExpression.cpp				\
	BoundaryExpressionList.cpp			\
	BoundaryExpressionPOVRay.cpp			\
	BoundaryExpressionReferences.cpp		\
	BoundaryExpressionSurfaceMesh.cpp		\
	DomainExpression.cpp				\
	DomainExpressionAnalytic.cpp			\
	DomainExpressionSet.cpp				\
	DomainExpressionUndefined.cpp			\
	DomainExpressionVariable.cpp			\
	EmbededFunctions.cpp				\
	FieldExpression.cpp				\
	FieldExpressionList.cpp				\
	FunctionExpression.cpp				\
	FunctionExpressionBinaryOperation.cpp		\
	FunctionExpressionCFunction.cpp			\
	FunctionExpressionComposed.cpp			\
	FunctionExpressionConstant.cpp			\
	FunctionExpressionConvection.cpp		\
	FunctionExpressionDerivative.cpp		\
	FunctionExpressionDomainCharacteristic.cpp	\
	FunctionExpressionFEM.cpp			\
	FunctionExpressionIntegrate.cpp			\
	FunctionExpressionLinearBasis.cpp		\
	FunctionExpressionMeshCharacteristic.cpp	\
	FunctionExpressionMeshReferences.cpp		\
	FunctionExpressionNormalComponent.cpp		\
	FunctionExpressionNot.cpp			\
	FunctionExpressionObjectCharacteristic.cpp	\
	FunctionExpressionRead.cpp			\
	FunctionExpressionUnaryMinus.cpp		\
	FunctionExpressionValue.cpp			\
	FunctionExpressionVariable.cpp			\
	Information.cpp					\
	Instruction.cpp					\
	InsideListExpression.cpp			\
	MeshExpression.cpp				\
	OFStreamExpressionVariable.cpp			\
	OStreamExpression.cpp                           \
	PDEOperatorExpression.cpp			\
	PDEOperatorSumExpression.cpp			\
	PDEEquationExpression.cpp			\
	PDEProblemExpression.cpp			\
	PDESystemExpression.cpp				\
	RealExpression.cpp				\
	SceneExpression.cpp				\
	SolverExpression.cpp				\
	StringExpression.cpp				\
	SubOptionExpression.cpp				\
	TestFunctionExpressionList.cpp			\
	UnknownExpressionDeclaration.cpp		\
	UnknownListExpression.cpp			\
	Variable.cpp					\
	VariableLexerRepository.cpp			\
	VariableRepository.cpp				\
	VariationalDirichletListExpression.cpp          \
	VariationalFormulaExpression.cpp		\
	VariationalProblemExpression.cpp		\
	Vector3Expression.cpp				\
	parse.ff.yy 

CLEANFILES=parse.ff.cc parse.ff.h parse.ff.output parse.pov.cc parse.pov.h parse.pov.output

BUILT_SOURCES=parse.ff.cc parse.ff.h parse.pov.cc parse.pov.h


parse.ff.cc parse.ff.h: $(srcdir)/parse.ff.yy
	$(YACC) -p ff  -d $< && mv y.tab.h parse.ff.h && mv y.tab.c parse.ff.cc

parse.pov.cc parse.pov.h: $(srcdir)/parse.pov.yy
	$(YACC) -p pov -d $< && mv y.tab.h parse.pov.h && mv y.tab.c parse.pov.cc

