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

#ifndef BINARY_OPERATION_HPP
#define BINARY_OPERATION_HPP

/**
 * @file   BinaryOperation.hpp
 * @author Stephane Del Pino
 * @date   Wed Jul 19 14:49:51 2006
 * 
 * @brief  Discribes binary operations
 * 
 */
class BinaryOperation
{
public:
  enum Type {
    sum,
    difference,
    product,
    division,
    power,

    gt,
    lt,
    ge,
    le,
    eq,
    ne,
    or_,
    xor_,
    and_
  };

private:
  const Type __type;		/**< type of the binary operation */

public:
  /** 
   * Read-only access to the binary operation type
   * 
   * @return __type
   */
  const BinaryOperation::Type&
  type() const
  {
    return __type;
  }

  /** 
   * Constructor
   * 
   * @param type the type of the binary operation
   */
  BinaryOperation(const BinaryOperation::Type& type)
    : __type(type)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param b a given binary operation
   */
  BinaryOperation(const BinaryOperation& b)
    : __type(b.__type)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~BinaryOperation()
  {
    ;
  }
};

#endif // BINARY_OPERATION_HPP
