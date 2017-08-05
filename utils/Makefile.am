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

# $Id: Makefile.am,v 1.21 2007/11/21 07:49:23 delpinux Exp $

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@
endif # BUILT_GUI

noinst_HEADERS =				\
	Assert.hpp				\
	AutoPointer.hpp				\
	BaseName.hpp				\
	Console.hpp				\
	CommandLineOption.hpp			\
	CommandLineParser.hpp			\
	DoubleParameter.hpp			\
	EnumParameter.hpp			\
	EndianConverter.hpp			\
	ErrorHandler.hpp			\
	GetParameter.hpp			\
	IdentifierSet.hpp			\
	IntegerParameter.hpp			\
	LabeledEnum.hpp				\
	Octree.hpp				\
	OStream.hpp				\
	Parameter.hpp				\
	ParameterCenter.hpp			\
	ParametersInitialization.hpp		\
	ParametrizableObject.hpp		\
	ReferenceCounting.hpp			\
	RunningOptions.hpp			\
	StaticBase.hpp				\
	StaticCenter.hpp			\
	StaticPow.hpp				\
	StreamCenter.hpp			\
	StringEquality.hpp			\
	StringParameter.hpp			\
	Thread.hpp				\
	ThreadStaticBase.hpp			\
	ThreadStaticCenter.hpp			\
	Timer.hpp				\
	Types.hpp				\
	Stringify.hpp				\
	XMLAttribute.hpp			\
	XMLContentBase.hpp			\
	XMLContentPosition.hpp			\
	XMLFileReader.hpp			\
	XMLTag.hpp				\
	XMLTree.hpp				\
	XMLWriter.hpp				\
	ZoneCopy.hpp 

noinst_LTLIBRARIES = libffutils.la

libffutils_la_SOURCES=				\
	Console.cpp				\
	CommandLineParser.cpp			\
	ErrorHandler.cpp			\
	ParameterCenter.cpp			\
	Parameter.cpp				\
	ParametersInitialization.cpp		\
	ParametrizableObject.cpp		\
	ReferenceCounting.cpp			\
	ThreadStaticCenter.cpp			\
	StaticCenter.cpp			\
	StreamCenter.cpp			\
	XMLFileReader.cpp			\
	XMLTree.cpp				\
	ZoneCopy.cpp

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

