# -*- Mode: makefile  -*-
# $Id$

if BUILT_GUI
AM_CXXFLAGS=@QT_CXXFLAGS@
endif # BUILT_GUI

noinst_HEADERS = \
	AutoPointer.hpp \
	BaseName.hpp \
	Console.hpp \
	CommandLineOption.hpp \
	CommandLineParser.hpp \
	DoubleParameter.hpp \
	EnumParameter.hpp \
	ErrorHandler.hpp \
	GetParameter.hpp \
	IdentifierSet.hpp \
	IntegerParameter.hpp \
	LabeledEnum.hpp \
	Octree.hpp \
	OStream.hpp \
	Parameter.hpp \
	ParameterCenter.hpp \
	ParametersInitialization.hpp \
	ParametrizableObject.hpp \
	ReferenceCounting.hpp \
	RunningOptions.hpp \
	StaticBase.hpp \
	StaticCenter.hpp \
	StaticPow.hpp \
	StreamCenter.hpp \
	StringEquality.hpp \
	StringParameter.hpp \
	Thread.hpp \
	ThreadStaticBase.hpp \
	ThreadStaticCenter.hpp \
	Timer.hpp \
	Types.hpp \
	Stringify.hpp \
	XMLWriter.hpp \
	XMLTag.hpp \
	XMLAttribute.hpp \
	ZoneCopy.hpp 

noinst_LIBRARIES = libffutils.a

libffutils_a_SOURCES= \
	Console.cpp \
	CommandLineParser.cpp \
	ErrorHandler.cpp \
	ParameterCenter.cpp \
	Parameter.cpp \
	ParametersInitialization.cpp \
	ParametrizableObject.cpp \
	ReferenceCounting.cpp \
	StaticCenter.cpp \
	StreamCenter.cpp \
	ZoneCopy.cpp

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

