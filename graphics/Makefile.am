# -*- Mode: makefile  -*-
# $Id$

noinst_HEADERS	= \
	ContourWidget.hpp \
	QGLvtkWindow.hpp \
	QRealSpinBox.hpp \
	VTKDriver.hpp

noinst_LIBRARIES = libffgraphics.a

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

VTKSOURCES=\
	QGLvtkWindow.cpp \
	moc_QGLvtkWindow.cpp \
	moc_ContourWidget.cpp \
	QRealSpinBox.cpp \
	moc_QRealSpinBox.cpp

CLEANFILES=moc_*

moc_%.cpp: %.hpp
	$(MOC) $< -o $@

endif

libffgraphics_a_SOURCES=VTKDriver.cpp $(VTKSOURCES)
