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

#include <UnknownExpression.hpp>
#include <StringExpression.hpp>
#include <FunctionExpression.hpp>

#include <UserFunction.hpp>

ReferenceCounting<FunctionExpression> UnknownExpression::unknown()
{
  return __unknown;
}


ReferenceCounting<FunctionExpression>
UnknownExpression::operator=(ReferenceCounting<FunctionExpression> unknown)
{
  __unknown = unknown;
}

UnknownExpression::UnknownExpression(const UnknownExpression& u)
  : Expression(u),
    __unknown(u.__unknown),
    __unknownType(u.__unknownType)
{
  ;
}

UnknownExpression::UnknownExpression(const UnknownExpression::UnknownType& t)
  : Expression(Expression::unknown),
    __unknown(0),
    __unknownType(t)
{
  ;
}

UnknownExpression::~UnknownExpression()
{
  ;
}

void UnknownExpressionUndefined::execute()
{
  ;
}

UnknownExpressionUndefined::UnknownExpressionUndefined()
  : UnknownExpression(UnknownExpression::undefined)
{
  ;
}

UnknownExpressionUndefined::UnknownExpressionUndefined(const UnknownExpressionUndefined& u)
  : UnknownExpression(u)
{
  ;
}

UnknownExpressionUndefined::~UnknownExpressionUndefined()
{
  ;
}



UnknownExpressionVariable::UnknownExpressionVariable(ReferenceCounting<UnknownVariable> r)
: UnknownExpression(UnknownExpression::variable),
  __unknownVariable(r)
{
  ;
}

UnknownExpressionVariable::UnknownExpressionVariable(const UnknownExpressionVariable& e)
  : UnknownExpression(e),
    __unknownVariable(e.__unknownVariable)
{
  ;
}

UnknownExpressionVariable::~UnknownExpressionVariable()
{
  ;
}

