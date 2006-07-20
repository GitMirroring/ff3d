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

#ifndef FUNCTION_EXPRESSION_INTEGRATE_HPP
#define FUNCTION_EXPRESSION_INTEGRATE_HPP

#include <FunctionExpression.hpp>

/**
 * @file   FunctionExpressionIntegrate.hpp
 * @author Stephane Del Pino
 * @date   Tue Jul 18 00:01:26 2006
 * 
 * @brief This class describes expressions of function integration in
 * a given direction \f$ x,y \mbox{or} z \f$
 * 
 */
class FunctionExpressionIntegrate
  : public FunctionExpression
{
public:
  enum Direction {
    x,
    y,
    z
  };

private:
  Direction __direction;	/**< Direction of integration */
  ReferenceCounting<FunctionExpression> __integratedFunction; /**< expression to integrate */

public:
  /** 
   * Executes the expression
   * 
   */
  void execute();

  /** 
   * Constructor
   * 
   * @param directionName direction of integration
   * @param integratedFunction integrated function
   * 
   */
  FunctionExpressionIntegrate(const std::string& directionName,
			      ReferenceCounting<FunctionExpression> integratedFunction);

  /** 
   * Copy constructor
   * 
   * @param f original expression
   * 
   */
  FunctionExpressionIntegrate(const FunctionExpressionIntegrate& f);

  /** 
   * Destructor
   * 
   */
  ~FunctionExpressionIntegrate();
};

#endif // FUNCTION_EXPRESSION_INTEGRATE_HPP
