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

#include <EmbededFunctions.hpp>
// unary operators

real_t unaryMinus(const real_t x)
{
  return -x;
}

bool not_(const bool a)
{
  return (!a);
}

// binary operators
real_t sum(const real_t x, const real_t y)
{
  return x+y;
}

real_t difference(const real_t x, const real_t y)
{
  return x-y;
}

real_t division(const real_t x, const real_t y)
{
  return x/y;
}

real_t product(const real_t x, const real_t y)
{
  return x*y;
}

// Binary Bool operators.
bool gt(const real_t x, const real_t y)
{
  return (x > y);
}

bool lt(const real_t x, const real_t y)
{
  return (x < y);
}

bool ge(const real_t x, const real_t y)
{
  return (x >= y);
}

bool le(const real_t x, const real_t y)
{
  return (x <= y);
}

bool eq(const real_t x, const real_t y)
{
  return (x == y);
}

bool and_(const bool a, const bool b)
{
  return (a && b);
}

bool or_(const bool a, const bool b)
{
  return (a || b);
}

template<>
std::ostream& functionName<std::sin>(std::ostream& os) {
  os << "sin";
  return os;
}

template<>
std::ostream& functionName<std::cos>(std::ostream& os) {
  os << "cos";
  return os;
}

template<>
std::ostream& functionName<std::tan>(std::ostream& os) {
  os << "tan";
  return os;
}

template<>
std::ostream& functionName<std::asin>(std::ostream& os) {
  os << "asin";
  return os;
}

template<>
std::ostream& functionName<std::acos>(std::ostream& os) {
  os << "acos";
  return os;
}

template<>
std::ostream& functionName<std::atan>(std::ostream& os) {
  os << "atan";
  return os;
}

template<>
std::ostream& functionName<std::exp>(std::ostream& os) {
  os << "exp";
  return os;
}

template<>
std::ostream& functionName<std::abs>(std::ostream& os) {
  os << "abs";
  return os;
}

template<>
std::ostream& functionName<std::sqrt>(std::ostream& os) {
  os << "sqrt";
  return os;
}

