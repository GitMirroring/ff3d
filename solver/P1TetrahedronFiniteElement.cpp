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

#include <P1TetrahedronFiniteElement.hpp>

TinyVector<3, real_t> P1TetrahedronFiniteElement::__massCenter(0.25, 0.25, 0.25);

const size_t
P1TetrahedronFiniteElement::
facesDOF[Tetrahedron::NumberOfFaces][P1TetrahedronFiniteElement::numberOfFaceLivingDegreesOfFreedom]
= {{1,2,3},
   {3,2,0},
   {0,1,3},
   {2,1,0}};

real_t
P1TetrahedronFiniteElement::W(const size_t& i, const TinyVector<3>& X) const
{
  const real_t& x = X[0];
  const real_t& y = X[1];
  const real_t& z = X[2];

  switch (i) {
  case 0: {
    return (1-x-y-z);
  }
  case 1: {
    return x;
  }
  case 2: {
    return y;
  }
  case 3: {
    return z;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected basis function number",
		       ErrorHandler::unexpected);
    return 0.;
  }
  }
}

real_t
P1TetrahedronFiniteElement::dxW(const size_t& i, const TinyVector<3>& X) const
{
  switch (i) {
  case 0: {
    return -1;
  }
  case 1: {
    return 1;
  }
  case 2: {
    return 0;
  }
  case 3: {
    return 0;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected basis function number",
		       ErrorHandler::unexpected);
    return 0.;
  }
  }
}

real_t
P1TetrahedronFiniteElement::dyW(const size_t& i, const TinyVector<3>& X) const
{
  switch (i) {
  case 0: {
    return -1;
  }
  case 1: {
    return 0;
  }
  case 2: {
    return 1;
  }
  case 3: {
    return 0;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected basis function number",
		       ErrorHandler::unexpected);
    return 0.;
  }
  }
}

real_t 
P1TetrahedronFiniteElement::dzW(const size_t& i, const TinyVector<3>& X) const
{
  switch (i) {
  case 0: {
    return -1;
  }
  case 1: {
    return 0;
  }
  case 2: {
    return 0;
  }
  case 3: {
    return 1;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected basis function number",
		       ErrorHandler::unexpected);
    return 0.;
  }
  }
}
