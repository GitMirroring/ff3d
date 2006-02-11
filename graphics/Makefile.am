# -*- Mode: makefile  -*-
# $Id$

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

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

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

libffgraphics_a_SOURCES=$(GUISOURCES)

noinst_LIBRARIES = libffgraphics.a

else ! BUILT_GUI

GUISOURCES =
BUILT_SOURCES =
noinst_LIBRARIES = 

endif ! BUILT_GUI


moc_%.cpp: %.hpp
	$(MOC) $< -o $@ || echo "" > $@

CLEANFILES=moc_*
