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

SUFFIXES	= .cpp .hpp .idl .c .h .f .F .o .moc .tex .epsf .pdf

SUBDIRS		= . doc-tests
EXTRA_DIST	= freefem3dDoc.tex  freefem3dDocBody.tex \
		  example1U.epsf  scene1.epsf example1V.epsf \
		  example1U.pdf  scene1.pdf example1V.pdf \
		  eclbkbox.sty    

all: freefem3dDoc.pdf

freefem3dDoc.pdf: freefem3dDoc.tex freefem3dDocBody.tex 

.tex.pdf:
	pdflatex `basename $(srcdir)/$< .tex`
	makeindex `basename $(srcdir)/$< .tex`
	pdflatex `basename $(srcdir)/$< .tex`
	pdflatex `basename $(srcdir)/$< .tex`