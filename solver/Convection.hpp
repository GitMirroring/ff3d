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


#ifndef _CONVECTION_
#define _CONVECTION_

#include <UserFunction.hpp>
#include <Structured3DMesh.hpp>

/*!
  Implementes \f$ (\frac{\partial}{\partial t} + u\cdot\nabla)(\cdot) \f$,
  where \f$u(x)\in R^3 \f$,
  using the characterics-galerkin method.

  \author Stéphane Del Pino.
*/
class Convection : public UserFunction
{
  //! The \f$u_x\f$ function.
  const UserFunction& u0;

  //! The \f$u_y\f$ function.
  const UserFunction& u1;

  //! The \f$u_z\f$ function.
  const UserFunction& u2;

  //! The time interval for the equation integration.
  real_t dt;

  //! \a mesh where to convect v.
  const Structured3DMesh& mesh;

  //! \a v The scalar function that is to convect.
  const UserFunction& v;
public:
  //! Ealuates the convected function \a x.
  const real_t operator()(const TinyVector<3>& x) const;

  //! Copy constructor
  Convection(const Convection& C);

  //! Constructs the convection operator.
  Convection(const UserFunction& toConvect,
	     const UserFunction& u,
	     const UserFunction& v,
	     const UserFunction& w,
	     real_t dt,
	     const Structured3DMesh& M);

  ~Convection()
  {
    ;
  }
};

#endif // _CONVECTION_

