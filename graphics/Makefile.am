# -*- Mode: makefile  -*-
# $Id$

noinst_LIBRARIES = libffgraphics.a

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

GUISOURCES= \
	EditorWindow.cpp \
	GUI.cpp\
	QGLvtkWindow.cpp \
	QRealSpinBox.cpp \
	moc_ContourWidget.cpp \
	moc_EditorWindow.cpp \
	moc_QGLvtkWindow.cpp \
	moc_QRealSpinBox.cpp \
	VTKDriver.cpp

moc_%.cpp: %.hpp
	$(MOC) $< -o $@

endif

CLEANFILES=moc_*

noinst_HEADERS	= \
	ContourWidget.hpp \
	FFSyntaxHighlighter.hpp \
	GUI.hpp \
	QGLvtkWindow.hpp \
	QRealSpinBox.hpp \
	VTKDriver.hpp

libffgraphics_a_SOURCES=$(GUISOURCES)
