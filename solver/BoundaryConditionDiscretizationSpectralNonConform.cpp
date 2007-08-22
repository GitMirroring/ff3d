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

#include <BoundaryConditionDiscretizationSpectralNonConform.hpp>
#include <ErrorHandler.hpp>

#include <VariationalProblem.hpp>
#include <DegreeOfFreedomSet.hpp>
#include <VariationalBorderOperatorAlphaUV.hpp>
#include <VariationalBorderOperatorFV.hpp>
#include <VariationalLinearOperator.hpp>

#include <BaseMatrix.hpp>
#include <BaseVector.hpp>

#include <Discretization.hpp>
#include <ScalarDiscretizationTypeSpectral.hpp>

#include <BoundaryReferences.hpp>

#include <UnAssembledMatrix.hpp>

#include <DoubleHashedMatrix.hpp>


void BoundaryConditionDiscretizationSpectralNonConform::
getDiagonal(BaseVector& X) const
{
  Vector<real_t>& v = dynamic_cast<Vector<real_t>&>(X);
  
  const BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation = *__bcMeshAssociation;

  for (BoundaryConditionSurfaceMeshAssociation
	 ::BilinearBorderOperatorMeshAssociation
	 ::const_iterator i = bcMeshAssociation.beginOfBilinear();
       i != bcMeshAssociation.endOfBilinear(); ++i) {

    switch (i->first->type()) {
    case VariationalBilinearBorderOperator::alphaUV: {
      const VariationalBorderOperatorAlphaUV& V
	= dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*i->first);
      if (V.unknownNumber() == V.testFunctionNumber()) {

	const Mesh& boundaryMesh = (*i->second);
	switch(boundaryMesh.type()) {
	case Mesh::surfaceMeshTriangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "BC not implemented in triangle meshes",
			     ErrorHandler::unexpected);
	  break;
	}
	case Mesh::surfaceMeshQuadrangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "non conforming boundary condition is not implemented in quadrangle meshes",
			     ErrorHandler::normal);
	  break;
	}
	default: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "not implemented",
			     ErrorHandler::unexpected);
	}
	}
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented",
			 ErrorHandler::unexpected);
    }
    }
  }
}


void BoundaryConditionDiscretizationSpectralNonConform::
setMatrix(ReferenceCounting<BaseMatrix> givenA,
	  ReferenceCounting<BaseVector> b) const
{
  switch((*givenA).type()) {
  case BaseMatrix::doubleHashedMatrix: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented",
		       ErrorHandler::unexpected);	
    break;
  }
  case BaseMatrix::unAssembled: {
    UnAssembledMatrix& A = dynamic_cast<UnAssembledMatrix&>(*givenA);
    A.setBoundaryConditions(this);
    break;
  }

  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexected matrix type",
		       ErrorHandler::unexpected);
  }
  }
}


void BoundaryConditionDiscretizationSpectralNonConform::
setSecondMember(ReferenceCounting<BaseMatrix> givenA,
		ReferenceCounting<BaseVector> givenb) const
{
  ffout(2)<<"- assembling second membre-boundary\n";
  Vector<real_t>& b= (static_cast<Vector<real_t>&>(*givenb));

  const BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation = *__bcMeshAssociation;

  for (BoundaryConditionSurfaceMeshAssociation
	 ::LinearBorderOperatorMeshAssociation
	 ::const_iterator i = bcMeshAssociation.beginOfLinear();
       i != bcMeshAssociation.endOfLinear(); ++i) {

    switch (i->first->type()) {
    case VariationalLinearBorderOperator::FV: {
      const VariationalBorderOperatorFV& V
	= dynamic_cast<const VariationalBorderOperatorFV&>(*i->first);
      const Mesh& boundaryMesh = (*i->second);
      switch(boundaryMesh.type()) {
      case Mesh::surfaceMeshTriangles: {
	throw ErrorHandler(__FILE__,__LINE__,
			   "BC not implemented in triangle meshes",
			   ErrorHandler::unexpected);
	break;
      }
      case Mesh::surfaceMeshQuadrangles: {
	throw ErrorHandler(__FILE__,__LINE__,
			   "non conforming boundary condition is not implemented in quadrangle meshes",
			   ErrorHandler::normal);
	break;
      }
      default: {
	throw ErrorHandler(__FILE__,__LINE__,
			   "not implemented",
			   ErrorHandler::unexpected);
      }
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented",
			 ErrorHandler::unexpected);
    }
    }
  }
}


void BoundaryConditionDiscretizationSpectralNonConform::
timesX(const BaseVector& X, BaseVector& Z) const
{
  const Vector<real_t>& u = dynamic_cast<const Vector<real_t>&>(X);
  Vector<real_t>& v = dynamic_cast<Vector<real_t>&>(Z);

  const BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation = *__bcMeshAssociation;

  for (BoundaryConditionSurfaceMeshAssociation
	 ::BilinearBorderOperatorMeshAssociation
	 ::const_iterator i = bcMeshAssociation.beginOfBilinear();
       i != bcMeshAssociation.endOfBilinear(); ++i) {

    switch (i->first->type()) {
    case VariationalBilinearBorderOperator::alphaUV: {
      const VariationalBorderOperatorAlphaUV& V
	= dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*i->first);
      if (V.unknownNumber() == V.testFunctionNumber()) {

	const Mesh& boundaryMesh = (*i->second);
	switch(boundaryMesh.type()) {
	case Mesh::surfaceMeshTriangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "BC not implemented in triangle meshes",
			     ErrorHandler::unexpected);
	  break;
	}
	case Mesh::surfaceMeshQuadrangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "non conforming boundary condition is not implemented in quadrangle meshes",
			     ErrorHandler::normal);
	  break;
	}
	default: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "not implemented",
			     ErrorHandler::unexpected);
	}
	}
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented",
			 ErrorHandler::unexpected);
    }
    }
  }
}

void BoundaryConditionDiscretizationSpectralNonConform::
transposedTimesX(const BaseVector& X, BaseVector& Z) const
{
  const Vector<real_t>& u = dynamic_cast<const Vector<real_t>&>(X);
  Vector<real_t>& v = dynamic_cast<Vector<real_t>&>(Z);

  const BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation = *__bcMeshAssociation;

  for (BoundaryConditionSurfaceMeshAssociation
	 ::BilinearBorderOperatorMeshAssociation
	 ::const_iterator i = bcMeshAssociation.beginOfBilinear();
       i != bcMeshAssociation.endOfBilinear(); ++i) {

    switch (i->first->type()) {
    case VariationalBilinearBorderOperator::alphaUV: {
      const VariationalBorderOperatorAlphaUV& V
	= dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*i->first);
      if (V.unknownNumber() == V.testFunctionNumber()) {

	const Mesh& boundaryMesh = (*i->second);
	switch(boundaryMesh.type()) {
	case Mesh::surfaceMeshTriangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "BC not implemented in triangle meshes",
			     ErrorHandler::unexpected);
	  break;
	}
	case Mesh::surfaceMeshQuadrangles: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "non conforming boundary condition is not implemented in quadrangle meshes",
			     ErrorHandler::normal);
	  break;
	}
	default: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "not implemented",
			     ErrorHandler::unexpected);
	}
	}
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented",
			 ErrorHandler::unexpected);
    }
    }
  }
}






