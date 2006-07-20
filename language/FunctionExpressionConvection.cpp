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

#include <FunctionExpressionConvection.hpp>
#include <Information.hpp>

#include <Convection.hpp>

void FunctionExpressionConvection::execute()
{
  __convectedFunction->execute();
  if (Information::instance().usesMesh()) {

    __v0Function->execute();
    __v1Function->execute();
    __v2Function->execute();
    __timeStep->execute();

    const Mesh& mesh = *Information::instance().getMesh();

    switch (mesh.type()) {
    case Mesh::cartesianHexahedraMesh: {
      __scalarFunction
	= new Convection<Structured3DMesh>(*__convectedFunction->function(),
					   *__v0Function->function(),
					   *__v1Function->function(),
					   *__v2Function->function(),
					   __timeStep->realValue(),
					   static_cast<const Structured3DMesh&>(mesh));
      break;
    }
    case Mesh::tetrahedraMesh: {
      __scalarFunction
	= new Convection<MeshOfTetrahedra>(*__convectedFunction->function(),
					   *__v0Function->function(),
					   *__v1Function->function(),
					   *__v2Function->function(),
					   __timeStep->realValue(),
					   static_cast<const MeshOfTetrahedra&>(mesh));
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "convection is not implemented for this kind of mesh",
			 ErrorHandler::unexpected);
    }
    }

    __isToEvaluate = false;
  } else {
    __isToEvaluate = true;
  }
}


FunctionExpressionConvection::
FunctionExpressionConvection(ReferenceCounting<FunctionExpression> v0,
			     ReferenceCounting<FunctionExpression> v1,
			     ReferenceCounting<FunctionExpression> v2,
			     ReferenceCounting<RealExpression> dt,
			     ReferenceCounting<FunctionExpression> phi)
  : FunctionExpression(FunctionExpression::convection),
    __isToEvaluate(true),
    __v0Function(v0),
    __v1Function(v1),
    __v2Function(v2),
    __timeStep(dt),
    __convectedFunction(phi)
{
  ;
}


FunctionExpressionConvection::
FunctionExpressionConvection(const FunctionExpressionConvection& f)
  : FunctionExpression(f),
    __isToEvaluate(f.__isToEvaluate),
    __v0Function(f.__v0Function),
    __v1Function(f.__v1Function),
    __v2Function(f.__v2Function),
    __timeStep(f.__timeStep),
    __convectedFunction(f.__convectedFunction)
{
  ;
}

FunctionExpressionConvection::~FunctionExpressionConvection()
{
  ;
}

