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

#include <BoundaryConditionListExpression.hpp>
#include <BoundaryConditionSet.hpp>

BoundaryConditionListExpression::
BoundaryConditionListExpression(const BoundaryConditionListExpression& e)
  : Expression(Expression::boundaryConditionList),
    __boundaryConditionListType(e.__boundaryConditionListType),
    __boundaryConditionSet(e.__boundaryConditionSet)
{
  ;
}

BoundaryConditionListExpression::
BoundaryConditionListExpression(const BoundaryConditionListExpression::
				BoundaryConditionListType& t)
  : Expression(Expression::boundaryConditionList),
    __boundaryConditionListType(t)
{
  ;
}

BoundaryConditionListExpression::
~BoundaryConditionListExpression()
{
  ;
}

ReferenceCounting<BoundaryConditionSet>
BoundaryConditionListExpression::boundaryConditionSet()
{
  return __boundaryConditionSet;
}



void BoundaryConditionListExpressionSet::execute()
{
  __boundaryConditionSet = new BoundaryConditionSet();
  BoundaryConditionSet& bcSet = (*__boundaryConditionSet);

  for (BoundaryConditionList::iterator i = __boundaryConditionList.begin();
       i != __boundaryConditionList.end(); ++i) {
    (*(*i)).execute();
    bcSet.addBoundaryCondition((*(*i)).boundaryCondition());
  }
}

BoundaryConditionListExpressionSet::
BoundaryConditionListExpressionSet(const BoundaryConditionListExpressionSet& e)
  : BoundaryConditionListExpression(e),
    __boundaryConditionList(e.__boundaryConditionList)
{
  ;
}

BoundaryConditionListExpressionSet::BoundaryConditionListExpressionSet()
  : BoundaryConditionListExpression(BoundaryConditionListExpression::set)
{
  ;
}

BoundaryConditionListExpressionSet::~BoundaryConditionListExpressionSet()
{
  ;
}

