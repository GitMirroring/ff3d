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

#ifndef VARIATIONAL_OPERATOR_NU_U_DX_V_HPP
#define VARIATIONAL_OPERATOR_NU_U_DX_V_HPP

#include <VariationalBilinearOperator.hpp>
#include <UserFunction.hpp>

/**
 * @file   VariationalOperatorNuUdxV.hpp
 * @author Stephane Del Pino
 * @date   Sun Jun 23 13:48:04 2002
 * 
 * @brief  \f$ a(u,v) = \int\nu u\partial_{x_i} v\f$
 * 
 * 
 */
class VariationalNuUdxVOperator
  : public VariationalBilinearOperator
{
private:
  ReferenceCounting<UserFunction> __nu;	/**< \f$\nu\f$ */

  const size_t __number;
public:
  /** 
   * Access to \f$\nu\f$
   * 
   * 
   * @return *__nu
   */
  const UserFunction& nu() const
  {
    return *__nu;
  }

  const size_t& number() const
  {
    return __number;
  }

  /** 
   * "Multiplies" the operator by a function
   * 
   * @param u the given function
   * 
   * @return the new operator
   */
  ReferenceCounting<VariationalBilinearOperator>
  operator * (ConstReferenceCounting<UserFunction> u) const
  {
    VariationalNuUdxVOperator* newOperator = new VariationalNuUdxVOperator(*this);
    (*newOperator).__nu = new MulUserFunction(__nu, u);
    return newOperator;
  }


  /** 
   * Constructor
   * 
   * @param unknownNumber 
   * @param testFunctionNumber 
   * @param nu \f$\nu\f$
   * @param number the \f$ i\f$ in \f$\partial_{x_i}\f$
   * 
   * @return 
   */
  VariationalNuUdxVOperator(const size_t unknownNumber,
			    const size_t testFunctionNumber,
			    ReferenceCounting<UserFunction> nu,
			    const size_t& number)
    : VariationalBilinearOperator(VariationalBilinearOperator::nuUdxV,
				  unknownNumber, testFunctionNumber),
      __nu(nu),
      __number(number)
  {
    ;
  }

  /** 
   * Copyt constructor
   * 
   * @param V 
   * 
   */
  VariationalNuUdxVOperator(const VariationalNuUdxVOperator& V)
    : VariationalBilinearOperator(V),
      __nu(V.__nu),
      __number(V.__number)
  {
    ;
  }

  /** 
   * Destructor
   * 
   * 
   */
  ~VariationalNuUdxVOperator()
  {
    ;
  }
};

#endif // VARIATIONAL_OPERATOR_NU_U_DX_V_HPP

