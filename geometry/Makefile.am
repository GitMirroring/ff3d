# -*- Mode: makefile  -*-
# $Id$

noinst_HEADERS	= TransType.h \
Cone.hpp Cube.hpp Cylinder.hpp Difference.hpp \
InfiniteCone.hpp InfiniteCylinder.hpp Intersection.hpp Not.hpp \
Object.hpp Plane.hpp Rotation.hpp Scale.hpp \
Scene.hpp SceneBox.hpp Shape.hpp Sphere.hpp \
Torus.hpp Transform.hpp TransformMatrix.hpp Translation.hpp \
Union.hpp 

noinst_LIBRARIES = libffgeometry.a

libffgeometry_a_SOURCES	= Shape.cpp \
	Sphere.cpp \
	Cube.cpp \
	Cone.cpp \
	Cylinder.cpp \
	InfiniteCone.cpp \
	InfiniteCylinder.cpp \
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

# INCLUDES = -I$(top_srcdir)/language -I$(top_srcdir)/solver -I$(top_srcdir)/algebra -I$(top_srcdir)/modules/ilufact -I$(top_srcdir)/modules/pscr -I$(top_srcdir)/utils
