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

#include <LegendreSolution.hpp>
#include <SpectralFunction.hpp>

void
LegendreSolution::
setUserFunction (const std::vector<ReferenceCounting<SpectralFunction> >& U)
{
  Vector<real_t>& v = *__values;
  for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i) {
    const ScalarDegreeOfFreedomPositionsSet& dofPositionSet = __degreeOfFreedomSet.positionsSet(i);
    const SpectralFunction& u = *U[i];
    for(size_t j=0; j<dofPositionSet.number(); ++j) {
      v[__degreeOfFreedomSet(i,j)]=u[j];
    }
  }
}

void
LegendreSolution::
getUserFunction(std::vector<ReferenceCounting<SpectralFunction> >& U) const
{
  const Vector<real_t>& v = *__values;
  for (size_t i=0; i<__degreeOfFreedomSet.numberOfVariables(); ++i) {
    const ScalarDegreeOfFreedomPositionsSet& dofPositionSet = __degreeOfFreedomSet.positionsSet(i);
    SpectralFunction& u = *U[i];
    for(size_t j=0; j<dofPositionSet.number(); ++j) {
      u[j] =  v[__degreeOfFreedomSet(i,j)];
    }
  }
}
