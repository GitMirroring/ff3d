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

#include <PDESolution.hpp>
#include <UserFunction.hpp>

void PDESolution::
setUserFunction (const std::vector<ReferenceCounting<FEMUserFunction> >& U)
{
  Vector<real_t>& v = static_cast<Vector<real_t>& >(*pValue);
  for(size_t j=0; j<__degreeOfFreedomSet.numberOfVertices(); ++j) {
    if (__degreeOfFreedomSet.isDOFVertex(j)) {
      for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i)
	v[__degreeOfFreedomSet(i,j)]=(*U[i])[j];
    }
  }
}

void PDESolution::
getUserFunction (std::vector<ReferenceCounting<FEMUserFunction> >& U) const
{
  Vector<real_t>& v = static_cast<Vector<real_t>& >(*pValue);
  for(size_t j=0; j<__degreeOfFreedomSet.numberOfVertices(); ++j) {
    if (__degreeOfFreedomSet.isDOFVertex(j)) {
      for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i)
	(*U[i])[j] =  v[__degreeOfFreedomSet(i,j)];
    } else {
      for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i)
	(*U[i])[j] =  0;
    }
  }
}

PDESolution::PDESolution(const DegreeOfFreedomSet& d)
  : __degreeOfFreedomSet(d)
{
  pValue = new Vector<real_t>(__degreeOfFreedomSet.size());
}





/*!

              Part for DG

*/



void DGPDESolution::
setUserFunction (const std::vector<ReferenceCounting<DGMUserFunction> >& U)
{
  Vector<real_t>& v = static_cast<Vector<real_t>& >(*pValue);
  for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i)
    for(size_t k=0; k<__degreeOfFreedomSet.numberOfCells(); ++k)
    for(size_t j=0; j<__degreeOfFreedomSet.numberOfDF(i,k); j++)
 {
      v[__degreeOfFreedomSet(i,j,k)]=(*U[i])(k,j);
    }
}


void DGPDESolution::
getUserFunction (std::vector<ReferenceCounting<DGMUserFunction> >& U) const
{
  Vector<real_t>& v = static_cast<Vector<real_t>& >(*pValue);
  for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i)
  for(size_t k=0; k<__degreeOfFreedomSet.numberOfCells(); ++k)
    for(size_t j=0; j<__degreeOfFreedomSet.numberOfDF(i,k); j++)  

      (*U[i])(k,j) =  v[__degreeOfFreedomSet(i,j,k)];
}

DGPDESolution::DGPDESolution(const DegreeOfFreedomDGMSet& d)
  : __degreeOfFreedomSet(d)
{
  pValue = new Vector<real_t>(__degreeOfFreedomSet.size());
}

