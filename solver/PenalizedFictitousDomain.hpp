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


#ifndef PENALIZEDFICTITOUSDOMAIN_HPP
#define PENALIZEDFICTITOUSDOMAIN_HPP

#include <DegreeOfFreedomSet.hpp>

#include <BaseMatrix.hpp>
#include <BaseVector.hpp>

#include <Method.hpp>

#include <PenalizedFictitousDomainOptions.hpp>
#include <GetParameter.hpp>

#include <Problem.hpp>
#include <PDESystem.hpp>

#include <Solution.hpp>

#include <Mesh.hpp>

/*!
  \class PenalizedFictitousDomain

  This implements the penality method for Dirichlet boundary conditions.

  \todo comments.
  \author Stéphane Del Pino
*/

class PenalizedFictitousDomain
  : public Method
{
private:
  ReferenceCounting<BaseMatrix> __A;
  ReferenceCounting<BaseVector> __b;

  ReferenceCounting<Mesh> __mesh;

  ConstReferenceCounting<Problem> __problem;

  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  GetParameter<PenalizedFictitousDomainOptions> __options;

  //! The penalty coefficient
  real_t __epsilon;

  template <typename MeshType>
  void __discretize();

public:

  void Discretize (ConstReferenceCounting<Problem> Pb);
  void Compute ( Solution& u );

  const Problem& problem() const
  {
    return *__problem;
  }

  Mesh& mesh()
  {
    return *__mesh;
  }

  PenalizedFictitousDomain(ReferenceCounting<Mesh> M,
			   const DegreeOfFreedomSet& dOfFreedom)
    : __mesh(M),
      __degreeOfFreedomSet(dOfFreedom)
  {
    __epsilon = __options.value().epsilon();
  }

  ~PenalizedFictitousDomain()
  {
    ;
  }
};

#endif // PENALIZEDFICTITOUSDOMAIN_HPP

