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

#ifndef DISCONTINUOUS_GALERKIN_METHOD_HPP
#define DISCONTINUOUS_GALERKIN_METHOD_HPP

#include <DegreeOfFreedomSet.hpp>
#include <BaseMatrix.hpp>
#include <BaseVector.hpp>

#include <Method.hpp>

#include <Problem.hpp>

#include <Solution.hpp>

#include <Mesh.hpp>

/**
 * @file  DiscontinuousGalerkinMethod.hpp 
 * @author Jean-Baptiste Apoung K.
 * @date   Sun Au  08 10:49:01 2004
 * 
 * @brief  This is the standard Discontinuous Galerkine method
 * 
 */

class DiscontinuousGalerkinMethod
  : public Method
{


private:
  ReferenceCounting<BaseMatrix> __A;
  ReferenceCounting<BaseVector> __b;

  ReferenceCounting<Mesh> __mesh;

  ConstReferenceCounting<Problem> __problem;

// 

//  ReferenceCounting<DegreeOfFreedomDGMSet> __degreeOfFreedomSet;

  template <typename MeshType>
  void __discretize();

  template <typename MeshType>
  void __save(std::string & s,
	      Solution& U);

public:
  void Discretize (ConstReferenceCounting<Problem> problem);
  
  void Compute (Solution& u);

  void Save(std::string & s,Solution& U);

  //  void SetDegreeOfFreedom(ReferenceCounting<DegreeOfFreedomDGMSet> dOfFreedom)
  //   {
  
  // __degreeOfFreedomSet = dOfFreedom;
  //   }
  
  const Problem& problem() const
  {
    return *__problem;
  }

  Mesh& mesh()
  {
    return *__mesh;
  }


  DiscontinuousGalerkinMethod();
 
  // DiscontinuousGalerkinMethod(ReferenceCounting<Mesh> M,
  // 			       const DegreeOfFreedomDGMSet& dOfFreedom)
  //     : __mesh(M),
  //       __degreeOfFreedomSet(dOfFreedom)
  //   {
  //     ;
  //   }

   DiscontinuousGalerkinMethod(ReferenceCounting<Mesh> M)
    :__mesh(M)
  {
    ;
  }


 ~DiscontinuousGalerkinMethod();


};

#endif // DISCONTINUOUS_GALERKIN_METHOD_HPP
