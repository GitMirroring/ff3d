# -*- Mode: makefile  -*-

#  This file is part of ff3d - http://www.freefem.org/ff3d
#  Copyright (C) 2001, 2002, 2003 Stéphane Del Pino

#  This program is free software; you can redistribute it and/or modify
#  it under the terms of the GNU General Public License as published by
#  the Free Software Foundation; either version 2, or (at your option)
#  any later version.

#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU General Public License for more details.

#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software Foundation,
#  Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  

# $Id$

noinst_HEADERS	=				\
	ContourWidget.hpp			\
	EditorWindow.hpp			\
	FFSyntaxHighlighter.hpp			\
	MainWindow.hpp				\
	GUI.hpp					\
	QRealSpinBox.hpp			\
	SyntaxHighLighter.hpp			\
	VTKDriver.hpp				\
	fileopen.xpm				\
	fileprint.xpm				\
	filesave.xpm

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@ @VTK_CXXFLAGS@

GUISOURCES=					\
	EditorWindow.cpp			\
	GUI.cpp					\
	MainWindow.cpp				\
	QRealSpinBox.cpp			\
	SyntaxHighLighter.cpp			\
	moc_ContourWidget.cpp			\
	moc_EditorWindow.cpp			\
	moc_MainWindow.cpp			\
	moc_QRealSpinBox.cpp			\
	moc_SyntaxHighLighter.cpp		\
	VTKDriver.cpp

BUILT_SOURCES=					\
	moc_ContourWidget.cpp			\
	moc_EditorWindow.cpp			\
	moc_MainWindow.cpp			\
	moc_QRealSpinBox.cpp			\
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
