# -*- makefile -*-
#
# Author: Christophe Prud'homme
#
# Copyright (C) 2004 Christophe Prud'homme <prudhomm@debian.org>
#
# Distributed under the GPL(GNU Public License):
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
#

SUFFIXES	= .cpp .hpp .idl .c .h .f .F .o .moc .tex .eps .pdf .ps .dvi

SUBDIRS		= . doc-tests
EXTRA_DIST	= freefem3dDoc.tex  freefem3dDocBody.tex \
		  example1U.eps  scene1.eps example1V.eps \
		  example1U.pdf  scene1.pdf example1V.pdf \
		  eclbkbox.sty    

all: freefem3dDoc.pdf freefem3dDoc.ps

freefem3dDoc.pdf: freefem3dDoc.tex freefem3dDocBody.tex example1U.pdf  scene1.pdf example1V.pdf 
freefem3dDoc.ps: freefem3dDoc.tex freefem3dDocBody.tex example1U.eps  scene1.eps example1V.eps 

.tex.pdf:
	make clean
	pdflatex `basename $(srcdir)/$< .tex`
	makeindex `basename $(srcdir)/$< .tex`
	pdflatex `basename $(srcdir)/$< .tex`
	pdflatex `basename $(srcdir)/$< .tex`

.tex.dvi:
	make clean
	latex `basename $(srcdir)/$< .tex`
	makeindex `basename $(srcdir)/$< .tex`
	latex `basename $(srcdir)/$< .tex`
	latex `basename $(srcdir)/$< .tex`

.tex.ps:
	dvips `basename $(srcdir)/$< .tex`.dvi

CLEANFILES=freefem3dDoc.ind freefem3dDoc.ilg freefem3dDoc.toc freefem3dDoc.log freefem3dDoc.idx freefem3dDoc.aux
