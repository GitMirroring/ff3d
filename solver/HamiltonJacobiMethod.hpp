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

#ifndef HAMILTON_JACOBI_METHOD_HPP
#define HAMILTON_JACOBI_METHOD_HPP

#include <DegreeOfFreedomSet.hpp>

#include <Method.hpp>

#include <Problem.hpp>

#include <Solution.hpp>

#include <Mesh.hpp>


/*
class FiniteElementMethod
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

  FiniteElementMethod(ReferenceCounting<Mesh> M,
		      const DegreeOfFreedomSet& dOfFreedom)
    : __mesh(M),
      __degreeOfFreedomSet(dOfFreedom)
  {
    ;
  }

  ~FiniteElementMethod()
  {
    ;
  }
};
*/
class HamiltonJacobiMethod
  : public Method
{
private:
  ReferenceCounting<Mesh> __mesh;
  
  ConstReferenceCounting<Problem> __problem;
  
  // A voir + tard (avec le langage)
  // const DegreeOfFreedomSet& __degreeOfFreedomSet;
  ReferenceCounting<DegreeOfFreedomSet> __degreeOfFreedomSet;
  // Une fois le langage
  template <typename MeshType>
  void __discretize();
  
public:
  void Discretize (ConstReferenceCounting<Problem> problem);

  void Compute (Solution& u)
  {
    ;
  }
  const Problem& problem() const
  {
    return *__problem;
  }

  Mesh& mesh()
  {
    return *__mesh;
  }
  /*
  HamiltonJacobiMethod(ReferenceCounting<Mesh> M,
		      const DegreeOfFreedomSet& dOfFreedom)
    : __mesh(M),
      __degreeOfFreedomSet(dOfFreedom)
  {
    ;
  }
  */
  HamiltonJacobiMethod();

  ~HamiltonJacobiMethod()
  {
    ;
  }
};


#endif // HAMILTON_JACOBI_METHOD_HPP
