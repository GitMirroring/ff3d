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

#include <FieldExpression.hpp>

std::ostream&  FieldExpression::
put(std::ostream& os) const
{
  if (__field.size()>1) {
    os << '[';
  }

  os << __field[0];
  for (size_t i=1; i<__field.size(); ++i) {
    os << ',' << __field[0];
  }

  if (__field.size()>1) {
    os << ']';
  }

  return os;
}

ReferenceCounting<FunctionExpression> FieldExpression::
f(const size_t& i)
{
  assert(i<__field.size());
  return __field[i];
}

ConstReferenceCounting<FunctionExpression> FieldExpression::
f(const size_t& i) const
{
  assert(i<__field.size());
  return __field[i];
}

void FieldExpression::
execute()
{
  for (size_t i=0; i<__field.size(); ++i) {
    __field[i]->execute();
  }
}

bool FieldExpression::
hasBoundaryExpression() const
{
  for (size_t i=0; i<__field.size(); ++i) {
    if (this->f(i)->hasBoundaryExpression()) {
      return true;
    }
  }
  return false;
}

size_t FieldExpression::
numberOfComponents() const
{
  return __field.size();
}

void FieldExpression::
add(ReferenceCounting<FunctionExpression> f)
{
  __field.push_back(f);
}

FieldExpression::
FieldExpression()
  : Expression(Expression::field)
{
  ;
}

FieldExpression::
~FieldExpression()
{
  ;
}
