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

#ifndef VARIATIONAL_BILINEAR_OPERATOR_HPP
#define VARIATIONAL_BILINEAR_OPERATOR_HPP

#include <VariationalOperator.hpp>

/**
 * @file   VariationalBilinearOperator.hpp
 * @class  VariationalBilinearOperator
 * @author Stephane Del Pino
 * @date   Thu May 30 18:25:38 2002
 * 
 * @brief  describe bilinear operators
 * 
 * Bilinear operators, ie: left hand side of the equation
 */

class VariationalBilinearOperator
  : public VariationalOperator
{
public:
  enum Type {
    muGradUGradV,
    alphaDxUDxV,
    nuUdxV,
    nuDxUV,
    alphaUV
  };

private:
  const VariationalBilinearOperator::Type __type; /**< bilinear operator type */

  const size_t __unknownNumber;	/**< the number of the considered unknown */

public:

  /** 
   * 
   * Returns the type of the operator
   * 
   * @return __type
   */
  const VariationalBilinearOperator::Type type() const
  {
    return __type;
  }

  /** 
   * Returns the number of the considered unknown
   * 
   * 
   * @return __unknownNumber
   */
  const size_t unknownNumber() const
  {
    return __unknownNumber;
  }

  /** 
   * "Multiplies" the bilinear operator by some function
   * 
   * @param u the given function
   * 
   * @return the new VariationalBilinearOperator
   */
  virtual ReferenceCounting<VariationalBilinearOperator>
  operator * (ConstReferenceCounting<UserFunction> u) const = 0;

  /** 
   * Constructor
   * 
   * @param t the type of the variational bilinear border operator
   * @param unknownNumber the unknown number
   * @param testFunctionNumber the test function number
   * 
   */
  VariationalBilinearOperator(VariationalBilinearOperator::Type t,
			      const size_t unknownNumber,
			      const size_t testFunctionNumber)
    : VariationalOperator(testFunctionNumber),
      __type(t),
      __unknownNumber(unknownNumber)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param V a VariationalBilinearOperator
   * 
   */
  VariationalBilinearOperator(const VariationalBilinearOperator& V)
    : VariationalOperator(V),
      __type(V.__type),
      __unknownNumber(V.__unknownNumber)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  virtual ~VariationalBilinearOperator()
  {
    ;
  }
};

#endif // VARIATIONAL_BILINEAR_OPERATOR_HPP

