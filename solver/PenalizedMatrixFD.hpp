//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001, 2002, 2003 Stéphane Del Pino

//  This program is free software; you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation; either version 2, or (at your option)
//  any later version.

//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.

//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software Foundation,
//  Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  

//  $Id$

#ifndef PENALIZEDMATRIXFD_HPP
#define PENALIZEDMATRIXFD_HPP

#include <BaseMatrix.hpp>
#include <BaseVector.hpp>

#include <PenalizedMatrixFDOptions.hpp>
#include <GetParameter.hpp>

#include <Solution.hpp>

#include <Method.hpp>

#include <Problem.hpp>
#include <PDESystem.hpp>

#include <Mesh.hpp>
#include <Structured3DMesh.hpp>

class DegreeOfFreedomSet;
/*!
  \class PenalizedMatrixFD

  This implements the penality (ON THE MATRIX DIAGONALE) method for Dirichlet
  boundary conditions.

  \todo comments.
  \author Stéphane Del Pino
*/

class PenalizedMatrixFD
  : public Method
{
private:
  ReferenceCounting<BaseMatrix> __A;
  ReferenceCounting<BaseVector> __b;

  ReferenceCounting<Mesh> __mesh;

  ConstReferenceCounting<Problem> __problem;

  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  template <typename MeshType>
  void __discretize();

public:
  ReferenceCounting<BaseMatrix> A()
  {
    return __A;
  }

  void Discretize (ConstReferenceCounting<Problem> Pb);
  void Compute (Solution& u);

  const Problem& problem() const
  {
    return *__problem;
  }

  Mesh& mesh()
  {
    return (*__mesh);
  }

  PenalizedMatrixFD(ReferenceCounting<Mesh> M,
		    const DegreeOfFreedomSet& dof)
    : __mesh(M),
      __degreeOfFreedomSet(dof)
  {
    ;
  }

  ~PenalizedMatrixFD()
  {
    ;
  }
};

#endif // PENALIZEDMATRIXFD_HPP

