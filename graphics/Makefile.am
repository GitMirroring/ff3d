# -*- Mode: makefile  -*-
# $Id$

noinst_LIBRARIES = libffgraphics.a

if LIBVTK
VTKSOURCES=
endif

libffgraphics_a_SOURCES=VTKDriver.cpp $(VTKSOURCES)

INCLUDES=-I. -I../solver -I../algebra -I../geometry -I../utils -I../language
