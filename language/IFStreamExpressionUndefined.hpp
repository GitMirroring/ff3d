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

#ifndef IFSTREAM_EXPRESSION_UNDEFINED_HPP
#define IFSTREAM_EXPRESSION_UNDEFINED_HPP

#include <IFStreamExpression.hpp>

/**
 * @file   IFStreamExpressionUndefined.hpp
 * @author Stephane Del Pino
 * @date   Sun Sep 28 23:55:18 2008
 * 
 * @brief  Undefined ifstream
 */
class IFStreamExpressionUndefined
  : public IFStreamExpression
{
public:
  /** 
   * Execution requires no action
   * 
   */
  void __execute()
  {
    ;
  }

  /** 
   * Constructor
   * 
   */
  IFStreamExpressionUndefined()
    : IFStreamExpression(IFStreamExpression::undefined)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param ifs given undefined ifstream expression
   */
  IFStreamExpressionUndefined(const IFStreamExpressionUndefined& ifs)
    : IFStreamExpression(ifs)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~IFStreamExpressionUndefined()
  {
    ;
  }
};

#endif // IFSTREAM_EXPRESSION_UNDEFINED_HPP
