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


#ifndef CONVECTION_HPP
#define CONVECTION_HPP

#include <UserFunction.hpp>
#include <Structured3DMesh.hpp>

#include <limits>
/**
 * @file   Convection.hpp
 * @author Stephane Del Pino
 * @date   Wed Apr 14 11:26:34 2004
 * 
 * @brief Convection operator Implementes \f$
 * (\frac{\partial}{\partial t} + u\cdot\nabla)(\cdot) \f$, where
 * \f$u(x)\in R^3 \f$, using the characterics-galerkin method.
 * 
 * This template class is specialized for allowed mesh types
 */
template <typename MeshType>
class Convection
  : public UserFunction
{
};


/**
 * @class  Convection<Structured3DMesh>
 * 
 * @brief  this is the specialization for cartesian meshes
 * 
 */
template <>
class Convection<Structured3DMesh>
  : public UserFunction
{
private:
  //! The time interval for the equation integration.
  const real_t __deltaT;

  //! \a __mesh where to convect v.
  const Structured3DMesh& __mesh;

  //! The \f$ u_x\f$ function.
  const UserFunction& __u0;

  //! The \f$ u_y\f$ function.
  const UserFunction& __u1;

  //! The \f$ u_z\f$ function.
  const UserFunction& __u2;

  //! \a __v The scalar function that is to convect.
  const UserFunction& __v;
public:
  //! Ealuates the convected function at position \a X.
  real_t operator()(const TinyVector<3>& X) const
  {
    TinyVector<3> X0 = X;
    TinyVector<3> X1;
    TinyVector<3> X2;

    real_t dt0 = __deltaT;
    do {
      const real_t UX = std::abs(__u0(X));
      const real_t UY = std::abs(__u1(X));
      const real_t UZ = std::abs(__u2(X));

      real_t dt1 = dt0;

      dt0 = (UX*dt0>__mesh.shape().hx()) ? __mesh.shape().hx()/UX : dt0;
      dt0 = (UY*dt0>__mesh.shape().hy()) ? __mesh.shape().hy()/UY : dt0;
      dt0 = (UZ*dt0>__mesh.shape().hz()) ? __mesh.shape().hz()/UZ : dt0;

      dt1 -= dt0;

      X1[0] = -__u0(X0)*dt0;
      X1[1] = -__u1(X0)*dt0;
      X1[2] = -__u2(X0)*dt0;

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

      if(not(__mesh.inside(X0))) {
	// Going outside of the mesh.
	// implements dirichlet boundary conditions.
	X0[0] = (X0[0]>__mesh.shape().a(0)) ? X0[0] : __mesh.shape().a(0);
	X0[1] = (X0[1]>__mesh.shape().a(1)) ? X0[1] : __mesh.shape().a(1);
	X0[2] = (X0[2]>__mesh.shape().a(2)) ? X0[2] : __mesh.shape().a(2);
	X0[0] = (X0[0]<__mesh.shape().b(0)) ? X0[0] : __mesh.shape().b(0);
	X0[1] = (X0[1]<__mesh.shape().b(1)) ? X0[1] : __mesh.shape().b(1);
	X0[2] = (X0[2]<__mesh.shape().b(2)) ? X0[2] : __mesh.shape().b(2);
	break;
      }
    } while (dt0>0);
    return __v(X0);
  }

  //! Copy constructor
  Convection(const Convection<Structured3DMesh>& C)
    : __deltaT(C.__deltaT),
      __mesh(C.__mesh),
      __u0(C.__u0),
      __u1(C.__u1),
      __u2(C.__u2),
      __v(C.__v)
  {
    ;
  }

  //! Constructs the convection operator.
  Convection(const UserFunction& toConvect,
	     const UserFunction& u,
	     const UserFunction& v,
	     const UserFunction& w,
	     const real_t& dt,
	     const Structured3DMesh& M)
    : __deltaT(dt),
      __mesh(M),
      __u0(u),
      __u1(v),
      __u2(w),
      __v(toConvect)
  {
    ;
  }


  ~Convection()
  {
    ;
  }
};


/**
 * @class  Convection<MeshOfTetrahedra>
 * 
 * @brief  this is the specialization for tetrahedra meshes
 * 
 */
template <>
class Convection<MeshOfTetrahedra>
  : public UserFunction
{
private:
  //! The time interval for the equation integration.
  const real_t __deltaT;

  //! \a __mesh where to convect v.
  const MeshOfTetrahedra& __mesh;

  //! The \f$ u_x\f$ function.
  const UserFunction& __u0;

  //! The \f$ u_y\f$ function.
  const UserFunction& __u1;

  //! The \f$ u_z\f$ function.
  const UserFunction& __u2;

  //! \a __v The scalar function that is to convect.
  const UserFunction& __v;
public:
  //! Ealuates the convected function at position \a X.
  real_t operator()(const TinyVector<3>& X) const
  {
    const real_t epsilon = 1E-6;
    MeshOfTetrahedra::const_iterator t = __mesh.find(X[0], X[1], X[2]);
    if (t.end()) return 0; // we are outside the mesh

    TinyVector<3, real_t> X0 = X;
    const Connectivity<MeshOfTetrahedra>& connectivity = __mesh.connectivity();
    real_t dt0 = __deltaT;
    do {
      TinyVector<3, real_t> X1;
      X1[0] = X0[0]-__u0(X0)*dt0;
      X1[1] = X0[1]-__u1(X0)*dt0;
      X1[2] = X0[2]-__u2(X0)*dt0;

      TinyVector<4, real_t> lambda1;
      const Tetrahedron& T = (*t);
      T.getBarycentricCoordinates(X1, lambda1);
      if((lambda1[0]>-epsilon)
	 and(lambda1[1]>-epsilon)
	 and(lambda1[2]>-epsilon)
	 and(lambda1[3]>-epsilon)) {
	dt0 = 0;
	X0 = X1;
      } else {
	TinyVector<4, real_t> lambda0;
	T.getBarycentricCoordinates(X0, lambda0);

	TinyVector<4, real_t> deltaLambda = lambda1-lambda0;
	real_t coeff = std::numeric_limits<real_t>::max();
	size_t outGoingFace=std::numeric_limits<size_t>::max();
	for (size_t i=0; i<4; ++i) {
	  if (lambda1[i] <= -epsilon) {
	    real_t tmp = -lambda0[i]/deltaLambda[i];
	    if ((std::abs(tmp) < std::abs(coeff))) {
	      coeff = tmp;
	      outGoingFace = i;
	    }
	  }
	}
	if (not(std::abs(lambda0[outGoingFace]) < epsilon)) { // we are not going back to the previous element
	  const real_t dt = dt0*coeff;
	  dt0-=dt;
	  X0 += coeff * (X1-X0);
	  T.getBarycentricCoordinates(X0, lambda0);
	}

	t = connectivity.elements(*t)[outGoingFace];
	if (t.end()) { dt0=0; } // takes the value on the border when going outside
      }
    } while (dt0>0);
    return __v(X0);
  }

  //! Copy constructor
  Convection(const Convection<MeshOfTetrahedra>& C)
    : __deltaT(C.__deltaT),
      __mesh(C.__mesh),
      __u0(C.__u0),
      __u1(C.__u1),
      __u2(C.__u2),
      __v(C.__v)
  {
    ;
  }

  //! Constructs the convection operator.
  Convection(const UserFunction& toConvect,
	     const UserFunction& u,
	     const UserFunction& v,
	     const UserFunction& w,
	     const real_t& dt,
	     const MeshOfTetrahedra& M)
    : __deltaT(dt),
      __mesh(M),
      __u0(u),
      __u1(v),
      __u2(w),
      __v(toConvect)
  {
    ;
  }


  ~Convection()
  {
    ;
  }
};

#endif // CONVECTION_HPP

