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

#include <BoundaryConditionExpression.hpp>
#include <FunctionExpression.hpp>
#include <BoundaryCondition.hpp>

#include <UserFunction.hpp>
#include <Dirichlet.hpp>
#include <Fourrier.hpp>
#include <Neumann.hpp>

#include <UnknownListExpression.hpp>
#include <Information.hpp>

#include <Stringify.hpp>
#include <ErrorHandler.hpp>

ReferenceCounting<BoundaryCondition>
BoundaryConditionExpression::boundaryCondition()
{
  return __boundaryCondition;
}


BoundaryConditionExpression::
BoundaryConditionExpression(const BoundaryConditionExpression& e)
  : Expression(e),
    __boundaryCondition(e.__boundaryCondition),
    __boundary(e.__boundary),
    __unknown(e.__unknown),
    __boundaryConditionType(e.__boundaryConditionType)
{
  ;
}

BoundaryConditionExpression::
BoundaryConditionExpression(ReferenceCounting<BoundaryExpression> boundary,
			    ReferenceCounting<FunctionVariable> unknown,
			    const BoundaryConditionExpression::BoundaryConditionType& t)
  : Expression(Expression::boundaryCondition),
    __boundary(boundary),
    __unknown(unknown),
    __boundaryConditionType(t)
{
  ;
}

BoundaryConditionExpression::~BoundaryConditionExpression()
{
  ;
}



std::ostream& BoundaryConditionExpressionDirichlet::put(std::ostream& os) const
{
  os << "\t\t" << (*__unknown).name() << " = " << (*__g)
     << " on " << (*__boundary) << '\n';
  return os;
}

void BoundaryConditionExpressionDirichlet::execute()
{
  (*__boundary).execute();
  (*__g).execute();

  ReferenceCounting<UserFunction> g = new UserFunctionLanguage(__g);

  ReferenceCounting<UnknownListExpression> L
    = Information::instance().getUnknownList();

  size_t n = (*L).number(__unknown);

  ReferenceCounting<PDECondition> D = new Dirichlet(g,n);

  __boundaryCondition
      = new BoundaryCondition(D, (*__boundary).boundary());
}

BoundaryConditionExpressionDirichlet::
BoundaryConditionExpressionDirichlet(ReferenceCounting<FunctionVariable> unknown,
				     ReferenceCounting<FunctionExpression> g,
				     ReferenceCounting<BoundaryExpression> boundary)
  : BoundaryConditionExpression(boundary,
				unknown,
				BoundaryConditionExpression::dirichlet),
    __g(g)
{
  ;
}

BoundaryConditionExpressionDirichlet::
BoundaryConditionExpressionDirichlet(const BoundaryConditionExpressionDirichlet& d)
  : BoundaryConditionExpression(d),
    __g(d.__g)
{
  ;
}

BoundaryConditionExpressionDirichlet::
~BoundaryConditionExpressionDirichlet()
{
  ;
}


std::ostream& BoundaryConditionExpressionNeumann::put(std::ostream& os) const
{
  os << "\t\tdnu(" << (*__unknown).name() << ") = "<< (*__g)
     << " on " << (*__boundary) << '\n';
  return os;
}

void BoundaryConditionExpressionNeumann::execute()
{
  (*__boundary).execute();
  (*__g).execute();
  ReferenceCounting<UserFunction> g = new UserFunctionLanguage(__g);

  ReferenceCounting<UnknownListExpression> L
    = Information::instance().getUnknownList();

  size_t n = (*L).number(__unknown);

  ReferenceCounting<PDECondition> N = new Neumann(g,n);

  __boundaryCondition
      = new BoundaryCondition(N, (*__boundary).boundary());
}

BoundaryConditionExpressionNeumann::
BoundaryConditionExpressionNeumann(ReferenceCounting<FunctionVariable> unknown,
				   ReferenceCounting<FunctionExpression> g,
				   ReferenceCounting<BoundaryExpression> boundary)
  : BoundaryConditionExpression(boundary,
				unknown,
				BoundaryConditionExpression::neumann),
    __g(g)
{
  ;
}

BoundaryConditionExpressionNeumann::
BoundaryConditionExpressionNeumann(const BoundaryConditionExpressionNeumann& d)
  : BoundaryConditionExpression(d),
    __g(d.__g)
{
  ;
}

BoundaryConditionExpressionNeumann::
~BoundaryConditionExpressionNeumann()
{
  ;
}

std::ostream& BoundaryConditionExpressionFourrier::put(std::ostream& os) const
{
  os << "\t\t" << (*__Alpha) << '*' << (*__unknown).name()
     <<" + dnu(" << (*__unknown).name() << ") = " << (*__g)
     << " on " << (*__boundary) << '\n';
  return os;
}

void BoundaryConditionExpressionFourrier::execute()
{
  (*__boundary).execute();
  (*__Alpha).execute();
  (*__g).execute();
  ReferenceCounting<UserFunction> alpha = new UserFunctionLanguage(__Alpha);
  ReferenceCounting<UserFunction> g = new UserFunctionLanguage(__g);

  ReferenceCounting<UnknownListExpression> L
    = Information::instance().getUnknownList();

  size_t n = (*L).number(__unknown);

  ReferenceCounting<PDECondition> F = new Fourrier(alpha,g,n);

  __boundaryCondition
      = new BoundaryCondition(F, (*__boundary).boundary());
}

BoundaryConditionExpressionFourrier::
BoundaryConditionExpressionFourrier(ReferenceCounting<FunctionVariable> unknown,
				    ReferenceCounting<FunctionExpression> alpha,
				    ReferenceCounting<FunctionExpression> g,
				    ReferenceCounting<BoundaryExpression> boundary)
  : BoundaryConditionExpression(boundary,
				unknown,
				BoundaryConditionExpression::neumann),
    __Alpha(alpha),
    __g(g)
{
  ;
}

BoundaryConditionExpressionFourrier::
BoundaryConditionExpressionFourrier(const BoundaryConditionExpressionFourrier& f)
  : BoundaryConditionExpression(f),
    __Alpha(f.__Alpha),
    __g(f.__g)
{
  ;
}

BoundaryConditionExpressionFourrier::~BoundaryConditionExpressionFourrier()
{
  ;
}



std::ostream& BoundaryConditionExpressionPeriodic::put(std::ostream& os) const
{
  return os;
}

void BoundaryConditionExpressionPeriodic::execute()
{
  (*__boundary).execute();
  (*__secondBoundary).execute();

  ReferenceCounting<UnknownListExpression> L
    = Information::instance().getUnknownList();

  size_t n1 = (*L).number(__unknown);
  size_t n2 = (*L).number(__secondUnknown);

  if (n1 != n2) {
    throw ErrorHandler(__FILE__,__LINE__,
		       "cannot defined periodic boundary conditions with "
		       +(*__unknown).name()+" and "+(*__secondUnknown).name()
		       +"\nonly one variable is needed",
		       ErrorHandler::normal);
  }

    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented",
		       ErrorHandler::unexpected);

  
//   ReferenceCounting<PDECondition> F = new Periodic(alpha,g,n);

//   __boundaryCondition
//       = new BoundaryCondition(F, (*__boundary).boundary());
}

BoundaryConditionExpressionPeriodic::
BoundaryConditionExpressionPeriodic(ReferenceCounting<FunctionVariable>   firstUnknown,
				    ReferenceCounting<BoundaryExpression> firstBoundary,
				    ReferenceCounting<FunctionVariable>   secondUnknown,
				    ReferenceCounting<BoundaryExpression> secondBoundary)
  : BoundaryConditionExpression(firstBoundary,
				firstUnknown,
				BoundaryConditionExpression::periodic),
    __secondUnknown(secondUnknown),
    __secondBoundary(secondBoundary)
{
  ;
}

BoundaryConditionExpressionPeriodic::
BoundaryConditionExpressionPeriodic(const BoundaryConditionExpressionPeriodic& f)
  : BoundaryConditionExpression(f),
    __secondUnknown(f.__secondUnknown),
    __secondBoundary(f.__secondBoundary)
{
  ;
}

BoundaryConditionExpressionPeriodic::~BoundaryConditionExpressionPeriodic()
{
  ;
}

