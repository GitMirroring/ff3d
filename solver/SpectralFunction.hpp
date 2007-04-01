//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001-2005 Stéphane Del Pino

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

#ifndef SPECTRAL_FUNCTION_HPP
#define SPECTRAL_FUNCTION_HPP

#include <ScalarFunctionBase.hpp>

#include <SpectralMesh.hpp>
#include <Vector.hpp>

/**
 * @file   SpectralFunction.hpp
 * @author Stephane Del Pino & Driss Yakoubi
 * @date   Sun Apr  1 18:25:10 2007
 * 
 * @brief This class manages spectral functions 
 */
class SpectralFunction
  : public ScalarFunctionBase
{
private:

  Vector<real_t> __values;

  ConstReferenceCounting<SpectralMesh>
  __mesh;			/**< the mesh where the function
				   leaves */

  /** 
   * Copy constructor
   * 
   * @param f given function
   * @note forbidden to avoid wild copies
   */
  SpectralFunction(const SpectralFunction& f);
public:
  /** 
   * Evaluates the SpectralFunction at point \a x.
   * 
   * @param x the position of evaluation
   * 
   * @return \f$ f(x) \f$
   */
  real_t operator()(const TinyVector<3,real_t>& x) const
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
    return 0;
  }

  /** 
   * Affects a function to a SpectralFunction
   * 
   * @param f original function
   */
  void operator=(const ScalarFunctionBase& f)
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }

  /** 
   * Evaluates the function's gradient at position @a x
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \nabla f (x) \nabla @f$
   */
  TinyVector<3,real_t>
  gradient(const TinyVector<3,real_t>& x) const
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
    return 0;
  }

  /** 
   * Evaluates first derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_x f at position x @f$
   */
  real_t dx(const TinyVector<3>& x) const
  {
    return gradient(x)[0];
  }

  /** 
   * Evaluates second derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_y f at position x @f$
   */
  real_t dy(const TinyVector<3>& x) const
  {
    return gradient(x)[1];
  }

  /** 
   * Evaluates third derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_z f at position x @f$
   */
  real_t dz(const TinyVector<3>& x) const
  {
    return gradient(x)[2];
  }

  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   */
  SpectralFunction(ConstReferenceCounting<SpectralMesh> mesh)
    : ScalarFunctionBase(ScalarFunctionBase::spectral),
      __mesh(mesh)
  {
    ;
  }

  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   * @param f function of initialization
   */
  SpectralFunction(ConstReferenceCounting<SpectralMesh> mesh,
		   const ScalarFunctionBase& f)
    : ScalarFunctionBase(ScalarFunctionBase::spectral),
      __mesh(mesh)
  {
    (*this) = f;
  }

  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   * @param d value of initialization
   */
  SpectralFunction(ConstReferenceCounting<SpectralMesh> mesh,
		   const real_t& d)
    : ScalarFunctionBase(ScalarFunctionBase::spectral),
      __mesh(mesh)
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }

  /** 
   * Constructor
   * 
   * @param mesh given mesh
   * @param values given values
   */
  SpectralFunction(ConstReferenceCounting<SpectralMesh> mesh,
		   const Vector<real_t>& values)
    : ScalarFunctionBase(ScalarFunctionBase::spectral),
      __mesh(mesh)
  {
    assert(__values.size() == values.size());
    __values = values;
  }

  /** 
   * Destructor
   * 
   */
  ~SpectralFunction()
  {
    ;
  }
};

#endif // SPECTRAL_FUNCTION_HPP
