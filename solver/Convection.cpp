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


#include <Convection.hpp>

/*!
  The convection result is computed at vertex \a X.
  Using a second order Crank-Nicholson scheme.
*/
const real_t Convection::operator()(const TinyVector<3>& X) const {
  TinyVector<3> X0 = X;
  TinyVector<3> X1;
  TinyVector<3> X2;

  real_t dt0 = dt;
  do {
    const real_t UX = std::abs(u0(X));
    const real_t UY = std::abs(u1(X));
    const real_t UZ = std::abs(u2(X));

    real_t dt1 = dt0;

    dt0 = (UX*dt0>mesh.shape().hx()) ? mesh.shape().hx()/UX : dt0;
    dt0 = (UY*dt0>mesh.shape().hy()) ? mesh.shape().hy()/UY : dt0;
    dt0 = (UZ*dt0>mesh.shape().hz()) ? mesh.shape().hz()/UZ : dt0;

    dt1 -= dt0;

    X1[0] = -u0(X0)*dt0;
    X1[1] = -u1(X0)*dt0;
    X1[2] = -u2(X0)*dt0;

    /*!
      Crank Nicolson (second order):
      \par Take the velocity value at middle point.
    */
    /*    X2 = X0 + X1;
    X2 /= 2.;

    X1[0] = -u0(X2)*dt0;
    X1[1] = -u1(X2)*dt0;
    X1[2] = -u2(X2)*dt0;
    */
    dt0 = dt1;
    X0 += X1;

    if(!mesh.inside(X0)) {
      // Going outside of the mesh.
      // implements dirichlet boundary conditions.
      X0[0] = (X0[0]>mesh.shape().a(0)) ? X0[0] : mesh.shape().a(0);
      X0[1] = (X0[1]>mesh.shape().a(1)) ? X0[1] : mesh.shape().a(1);
      X0[2] = (X0[2]>mesh.shape().a(2)) ? X0[2] : mesh.shape().a(2);
      X0[0] = (X0[0]<mesh.shape().b(0)) ? X0[0] : mesh.shape().b(0);
      X0[1] = (X0[1]<mesh.shape().b(1)) ? X0[1] : mesh.shape().b(1);
      X0[2] = (X0[2]<mesh.shape().b(2)) ? X0[2] : mesh.shape().b(2);
      break;
    }
  } while (dt0>0);
  return v(X0);
}

//! Copy Constructor
Convection::Convection(const Convection& C)
  : u0(C.u0), u1(C.u1), u2(C.u2), mesh(C.mesh), v(C.v)
{
  ;
}

/*!
  Constructor
  \param ToConvect The function on which the convection operator is applied.
  \param initU0 The first velocity component \f$ u_x \f$.
  \param initU1 The second velocity component \f$ u_y \f$.
  \param initU2 The third velocity component \f$ u_z \f$.
  \param initDt The convection time interval.
  \param Mesh The mesh on which the function is convected.
*/
Convection::Convection(const UserFunction& ToConvect,
		       const UserFunction& initU0,
		       const UserFunction& initU1,
		       const UserFunction& initU2,
		       real_t initDt,
		       const Structured3DMesh& Mesh)
 : u0(initU0),
   u1(initU1),
   u2(initU2),
   dt(initDt),
   mesh(Mesh),
   v(ToConvect)
{
  ;
}

