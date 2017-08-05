# -*- Mode: makefile  -*-

#  This file is part of ff3d - http://www.freefem.org/ff3d
#  Copyright (C) 2001- Stéphane Del Pino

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

# $Id: Makefile.am,v 1.33 2010/07/24 17:53:24 delpinux Exp $

bin_PROGRAMS=ff3d

CVSSTAMPS=					\
	cvs-stamp.hpp				\
	CVSSTAMP

if BUILT_GUI

ACLOCAL_AMFLAGS=-I m4

AM_CXXFLAGS=@QT_CXXFLAGS@
LIBGUI_LDADD=@VTK_LDADD@ @QT_LDADD@ graphics/libffgraphics.a

GUISOURCES    = moc_FFQThread.cpp
THREADSOURCES = FFQThread.cpp

else ! BUILT_GUI

GUISOURCES    =
THREADSOURCES = FFBuiltinThread.cpp
BUILDIN_THREAD=FFBuiltinThread.o

endif ! BUILT_GUI

if USES_PETSC

LIBPETSC_LDADD=@MPI_LDADD@ @PETSC_LDADD@

endif USES_PETSC

TRAPFPESOURCES = trapFPE.c

ff3d_SOURCES =					\
	$(TRAPFPESOURCES)			\
	$(THREADSOURCES)			\
	main.cpp

noinst_HEADERS =				\
	FFThread.hpp 				\
	FFBuiltinThread.hpp

if GENERATE_CVS_STAMP

CVSSTAMPSOURCES=@CVS_STAMP_DEPENDENCIES@	\
	$(top_srcdir)/scripts/addLicence	\
	$(top_srcdir)/scripts/defineCVSStamp	\
	$(top_srcdir)/scripts/getCVSStamp	\
	$(top_srcdir)/scripts/testsuiteCVSStamp

cvs-stamp.hpp: $(CVSSTAMPSOURCES)
								\
	{							\
	  echo '// **************************************** ';	\
	  echo '// AUTOMATICALLY GENERATED FILE DO NOT EDIT ';	\
	  echo '// **************************************** ';	\
	  cat $(top_srcdir)/scripts/addLicence;			\
          $(top_srcdir)/scripts/defineCVSStamp $(top_srcdir);	\
	} > cvs-stamp.hpp;

CVSSTAMP: $(CVSSTAMPSOURCES)
									\
	{								\
	  $(top_srcdir)/scripts/testsuiteCVSStamp $(top_srcdir);	\
	} > CVSSTAMP;

else ! GENERATE_CVS_STAMP

cvs-stamp.hpp:
								\
	{							\
	  echo '// **************************************** ';	\
	  echo '// AUTOMATICALLY GENERATED FILE DO NOT EDIT ';	\
	  echo '// **************************************** ';	\
	  cat $(top_srcdir)/scripts/addLicence;			\
	} > cvs-stamp.hpp;

CVSSTAMP:
						\
	{					\
          echo -n;				\
	} > CVSSTAMP;

endif ! GENERATE_CVS_STAMP

#libraries are inter-dependent should try to separate them.
ff3d_LDADD =					\
	language/libfflanguage.la		\
	language/libpovlanguage.la		\
	language/libxmllanguage.la		\
	geometry/libffgeometry.la		\
	utils/libffutils.la			\
	solver/libffsolve.la			\
	geometry/libffgeometry.la		\
	algebra/libffalgebra.la			\
	language/parse.xml.o			\
	language/XMLLexer.o			\
	$(LIBGUI_LDADD)				\
	$(LIBPETSC_LDADD)			\
	@PTHREAD_CFLAGS@ @PTHREAD_LIBS@	



EXTRA_DIST=Makefile.dist ff3d.lsm.in ff3d.spec.in

SUBDIRS  =					\
	scripts					\
	algebra					\
	geometry				\
	graphics				\
	language				\
	solver					\
	utils					\
	examples				\
	doc					\
	tests

BUILT_SOURCES=$(CVSSTAMPS) $(GUISOURCES)

moc_%.cpp: %.hpp
	$(MOC) $< -o $@ || echo "" > $@

CLEANFILES=$(GUISOURCES)

nodist_ff3d_SOURCES=$(GUISOURCES)

DISTCLEANFILES=$(CVSSTAMPS)
