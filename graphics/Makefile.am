# -*- Mode: makefile  -*-
# $Id$

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

noinst_LIBRARIES = libffgraphics.a

GUISOURCES= \
	EditorWindow.cpp \
	GUI.cpp\
	MainWindow.cpp \
	QRealSpinBox.cpp \
	SyntaxHighLighter.cpp \
	moc_ContourWidget.cpp \
	moc_EditorWindow.cpp \
	moc_MainWindow.cpp \
	moc_QRealSpinBox.cpp \
	moc_SyntaxHighLighter.cpp \
	VTKDriver.cpp

BUILT_SOURCES= \
	moc_ContourWidget.cpp \
	moc_EditorWindow.cpp \
	moc_MainWindow.cpp \
	moc_QRealSpinBox.cpp \
	moc_SyntaxHighLighter.cpp


moc_%.cpp: %.hpp
	$(MOC) $< -o $@

CLEANFILES=moc_*

noinst_HEADERS	= \
	ContourWidget.hpp \
	EditorWindow.hpp \
	FFSyntaxHighlighter.hpp \
	MainWindow.cpp \
	GUI.hpp \
	QRealSpinBox.hpp \
	SyntaxHighLighter.hpp \
	VTKDriver.hpp \
	fileopen.xpm \
	fileprint.xpm \
	filesave.xpm

libffgraphics_a_SOURCES=$(GUISOURCES)

endif
