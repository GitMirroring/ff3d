# -*- Mode: makefile  -*-
# $Id$

noinst_LIBRARIES = libffgraphics.a

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

GUISOURCES=\
	QGLvtkWindow.cpp \
	moc_QGLvtkWindow.cpp \
	moc_ContourWidget.cpp \
	QRealSpinBox.cpp \
	moc_QRealSpinBox.cpp \
	GUI.cpp

moc_%.cpp: %.hpp
	$(MOC) $< -o $@

endif

CLEANFILES=moc_*

noinst_HEADERS	= \
	ContourWidget.hpp \
	GUI.hpp \
	QGLvtkWindow.hpp \
	QRealSpinBox.hpp \
	VTKDriver.hpp

libffgraphics_a_SOURCES=VTKDriver.cpp $(GUISOURCES)
