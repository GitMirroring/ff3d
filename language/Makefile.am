# -*- Mode: makefile  -*-
# $Id$

noinst_HEADERS	= BooleanExpression.hpp BoundaryConditionExpression.hpp BoundaryConditionListExpression.hpp BoundaryExpression.hpp \
DomainExpression.hpp EmbededFunctions.hpp Expression.hpp FFLexer.hpp \
FieldExpression.hpp FileDescriptor.hpp FunctionExpression.hpp Information.hpp \
InsideExpression.hpp InsideListExpression.hpp Instruction.hpp IntegratedExpression.hpp \
IntegratedOperatorExpression.hpp Lexer.hpp LinearExpression.hpp MeshExpression.hpp \
MultiLinearExpression.hpp MultiLinearFormExpression.hpp OptionExpression.hpp OstreamExpression.hpp \
OstreamExpressionList.hpp PDEEquationExpression.hpp PDEOperatorExpression.hpp PDEOperatorSumExpression.hpp \
PDEProblemExpression.hpp PDESystemExpression.hpp POVLexer.hpp ProblemExpression.hpp \
RealExpression.hpp SceneExpression.hpp SolutionExpression.hpp SolverExpression.hpp \
SolverOptionsExpression.hpp StringExpression.hpp SubOptionExpression.hpp SubOptionListExpression.hpp \
TestFunctionExpression.hpp UnknownExpression.hpp UnknownListExpression.hpp Variable.hpp \
VariableList.hpp VariationalDirichletListExpression.hpp VariationalFormulaExpression.hpp VariationalOperatorExpression.hpp \
VariationalProblemExpression.hpp Vector3Expression.hpp parse.ff.hpp parse.pov.hpp 

noinst_LIBRARIES = libpovlanguage.a libfflanguage.a

libpovlanguage_a_SOURCES=POVLexer.cpp parse.pov.cc

nodist_libpovlanguage_a_SOURCES=parse.pov.cc

libfflanguage_a_SOURCES=FFLexer.cpp \
	\
	BooleanExpression.cpp \
	BoundaryConditionExpression.cpp \
	BoundaryConditionListExpression.cpp \
	BoundaryExpression.cpp \
	DomainExpression.cpp \
	EmbededFunctions.cpp \
	FieldExpression.cpp \
	FunctionExpression.cpp \
	Information.cpp \
	Instruction.cpp \
	InsideListExpression.cpp \
	MeshExpression.cpp \
	PDEOperatorExpression.cpp \
	PDEOperatorSumExpression.cpp \
	PDEEquationExpression.cpp \
	PDEProblemExpression.cpp \
	PDESystemExpression.cpp \
	RealExpression.cpp \
	SceneExpression.cpp \
	SolverExpression.cpp \
	StringExpression.cpp \
	SubOptionExpression.cpp \
	TestFunctionExpression.cpp \
	UnknownListExpression.cpp \
	Variable.cpp \
	VariationalFormulaExpression.cpp \
	VariationalProblemExpression.cpp \
	Vector3Expression.cpp \
	parse.ff.cc

EXTRA_DIST= parse.ff.yy  parse.pov.yy 
nodist_libfflanguage_a_SOURCES=parse.ff.cc

CLEANFILES=parse.ff.cc parse.ff.h parse.pov.cc parse.pov.h
BUILT_SOURCES=parse.ff.cc parse.ff.h parse.ff.output \
	  parse.pov.cc parse.pov.h parse.pov.output

# forced dependency
parse.pov.o: parse.pov.cc

# forced dependency and compilation flag.
parse.ff.o: parse.ff.cc
	source='parse.ff.cc' object='parse.ff.o' libtool=no \
	depfile='.deps/parse.ff.Po' tmpdepfile='.deps/parse.ff.TPo' \
	depmode=gcc3 /bin/sh $(top_srcdir)/depcomp \
	$(CXX) $(DEFS) $(CPPFLAGS) -I. -I$(top_builddir) $(INCLUDES)  $(CXXFLAGS) @CXXPARSEFFFLAGS@ $(INCLUDES) -o parse.ff.o -c parse.ff.cc

parse.ff.h, parse.ff.cc: parse.ff.yy parse.ff.hpp
	bison -p ff -t -d -v $(srcdir)/parse.ff.yy && \
	mv parse.ff.yy.c parse.ff.cc     || \
	mv parse.ff.yy.tab.c parse.ff.cc     || \
	mv parse.ff.tab.cc parse.ff.cc   && \
	mv parse.ff.tab.h parse.ff.h    || \
	mv parse.ff.yy.tab.h parse.ff.h    || \
	mv parse.ff.tab.hh parse.ff.h 

parse.pov.h, parse.pov.cc: parse.pov.yy parse.pov.hpp
	bison -p pov -t -d -v $(srcdir)/parse.pov.yy && \
	mv parse.pov.yy.tab.c parse.pov.cc || \
	mv parse.pov.tab.cc parse.pov.cc && \
	mv parse.pov.yy.tab.h parse.pov.h || \
	mv parse.pov.tab.hh parse.pov.h

#  uncomment the following if language2 requires the math library
#language2_LDADD=-lm

#  if you write a self-test script named `chk', uncomment the
#  following and add `chk' to the EXTRA_DIST list
#TESTS=chk

