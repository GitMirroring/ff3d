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

# $Id: Makefile.am,v 1.9 2008/03/02 22:28:23 delpinux Exp $

if USES_PETSC

AM_CXXFLAGS=@MPI_CXXFLAGS@ @PETSC_CXXFLAGS@

PETSC_SOURCES=					\
	PETScKrylovSolver.cpp			\
	PETScMatrix.cpp

endif # USES_PETSC

noinst_HEADERS	=					\
	noblitz.h					\
	Array3DShape.hpp				\
	BaseMatrix.hpp					\
	BaseVector.hpp					\
	BiConjugateGradient.hpp				\
	BiConjugateGradientOptions.hpp			\
	BiConjugateGradientStabilized.hpp		\
	BiConjugateGradientStabilizedOptions.hpp	\
	ConjugateGradient.hpp				\
	ConjugateGradientOptions.hpp			\
	DiagPrecond.hpp					\
	DoubleHashedMatrix.hpp				\
	FGMRES.hpp					\
	FGMRESOptions.hpp				\
	GMRES.hpp					\
	GMRESOptions.hpp				\
	IdentityPrecond.hpp				\
	IncompleteCholeskiFactorization.hpp		\
	MultiGrid.hpp					\
	MultiGridOptions.hpp				\
	Preconditioner.hpp				\
	PETScKrylovSolver.hpp				\
	PETScMatrix.hpp					\
	SparseMatrix.hpp				\
	Structured3DVector.hpp				\
	TermToTerm.hpp					\
	TinyMatrix.hpp					\
	TinyVector.hpp					\
	UnAssembledMatrix.hpp				\
	Vector.hpp


noinst_LTLIBRARIES = libffalgebra.la

libffalgebra_la_SOURCES	=			\
	$(PETSC_SOURCES)			\
	UnAssembledMatrix.cpp 

SUFFIXES = .cpp .hpp .c .h .f .F .o .moc

