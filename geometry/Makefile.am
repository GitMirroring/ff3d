# -*- Mode: makefile  -*-
# $Id$

noinst_LIBRARIES = libffgeometry.a

libffgeometry_a_SOURCES	= Shape.cpp \
	Sphere.cpp \
	Cube.cpp \
	Cone.cpp \
	Cylinder.cpp \
	Plane.cpp \
	Union.cpp \
	Intersection.cpp \
	Difference.cpp \
	Not.cpp \
	Rotation.cpp \
	Translation.cpp \
	TransformMatrix.cpp \
	Scale.cpp \
	Object.cpp \
	Scene.cpp

#noinst_HEADERS	= Vertex.hpp \
#	Triangle.hpp \
#	Edge.hpp \
#	SurfMesh.hpp \
#	Shape.hpp \
#	Sphere.hpp \
#	Cube.hpp \
#	Union.hpp \
#	Structured3DMesh.hpp \
#	Scalar3DFunction.hpp \
#	DivMuGrad.hpp \
#	ConjugatGradient.hpp \
#	Rotation.hpp \
#	Transform.hpp \
#	Translation.hpp \
#	Scale.hpp


SUFFIXES	= .cpp .hpp .c .h .f .F .o .moc

# INCLUDES = -I../language -I../solver -I../algebra -I../modules/ilufact -I../modules/pscr -I../utils
INCLUDES =  -I../algebra -I../solver -I../utils -I../language
