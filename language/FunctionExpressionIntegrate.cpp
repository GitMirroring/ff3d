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

#include <FunctionExpressionIntegrate.hpp>
#include <ScalarFunctionIntegrate.hpp>

void
FunctionExpressionIntegrate::
execute()
{
  __integratedFunction->execute();

  switch (__direction) {
  case FunctionExpressionIntegrate::x: {
    __scalarFunction = new ScalarFunctionIntegrate(ScalarFunctionIntegrate::x,
						   __integratedFunction->function());
    break;
  }
  case FunctionExpressionIntegrate::y: {
    __scalarFunction = new ScalarFunctionIntegrate(ScalarFunctionIntegrate::y,
						   __integratedFunction->function());
    break;
  }
  case FunctionExpressionIntegrate::z: {
    __scalarFunction = new ScalarFunctionIntegrate(ScalarFunctionIntegrate::z,
						   __integratedFunction->function());
    break;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "Unknown integration direction",
		       ErrorHandler::unexpected);
  }
  }
}

FunctionExpressionIntegrate::
FunctionExpressionIntegrate(const std::string& directionName,
			    ReferenceCounting<FunctionExpression> integratedFunction)
  : FunctionExpression(FunctionExpression::integrate),
    __integratedFunction(integratedFunction)
{
  if (directionName.size() != 1) {
    throw ErrorHandler(__FILE__,__LINE__,
		       "Unknown integration direction: \""
		       +directionName+"\"",
		       ErrorHandler::unexpected);
  }
  switch (directionName[0]) {
  case 'x': {
    __direction = FunctionExpressionIntegrate::x;
    break;
  }
  case 'y': {
    __direction = FunctionExpressionIntegrate::y;
    break;
  }
  case 'z': {
    __direction = FunctionExpressionIntegrate::z;
    break;
  }
  }
}
			      
FunctionExpressionIntegrate::
FunctionExpressionIntegrate(const FunctionExpressionIntegrate& f)
  : FunctionExpression(f),
    __direction(f.__direction),
    __integratedFunction(f.__integratedFunction)
{
  ;
}

FunctionExpressionIntegrate::
~FunctionExpressionIntegrate()
{
  ;
}
