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


#ifndef SCALAR_FUNCTION_UNARY_MINUS_HPP
#define SCALAR_FUNCTION_UNARY_MINUS_HPP

#include <ScalarFunctionBase.hpp>

/**
 * @file   ScalarFunctionUnaryMinus.hpp
 * @author Stephane Del Pino
 * @date   Thu Jul 20 11:37:13 2006
 * 
 * @brief  returns opposite of a function @f$ -f @f$
 * 
 */
class ScalarFunctionUnaryMinus
  : public ScalarFunctionBase
{
private:
  ConstReferenceCounting<ScalarFunctionBase>
  __function;			/**< function @f$ f @f$ */

  /** 
   * Write the function to a stream
   * 
   * @param os output stream
   * 
   * @return os
   */
  std::ostream& __put(std::ostream& os) const
  {
    os << '-' << *__function;
    return os;
  }

public:
  /** 
   * Evaluates the function at position @f$ X @f$
   * 
   * @param X position of evaluation
   * 
   * @return @f$ -f(X) @f$
   */
  real_t operator()(const TinyVector<3, real_t>& X) const
  {
    return -(*__function)(X);
  }

  /** 
   * Checks if the function can be simplified
   * 
   * @return false
   */
  bool canBeSimplified() const
  {
    return false;
  }

  /** 
   * Constructor
   * 
   * @param function argument function
   */
  ScalarFunctionUnaryMinus(ConstReferenceCounting<ScalarFunctionBase> function)
    : ScalarFunctionBase(ScalarFunctionBase::unaryMinus),
      __function(function)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param f given function
   */
  ScalarFunctionUnaryMinus(const ScalarFunctionUnaryMinus& f)
    : ScalarFunctionBase(f),
      __function(f.__function)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~ScalarFunctionUnaryMinus()
  {
    ;
  }
};

#endif // SCALAR_FUNCTION_UNARY_MINUS_HPP
