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

#ifndef BOUNDARY_CONDITION_DISCRETIZATION_ELIMINATION_HPP
#define BOUNDARY_CONDITION_DISCRETIZATION_ELIMINATION_HPP

#include <BoundaryConditionFDMDiscretization.hpp>
#include <UnAssembledMatrix.hpp>

template<typename MeshType>
class BoundaryConditionDiscretizationElimination
  : public BoundaryConditionFDMDiscretization<MeshType>
{
public:
  void getDiagonal (BaseVector& Z) const
  {
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);

    // Natural Boundary conditions
    BoundaryConditionFDMDiscretization<MeshType>
      ::__StandardGetDiagonalVariationalBorderBilinearOperator(__bcMeshAssociation,
							       *this,
							       z);

    // Dirichlet on the mesh border ...

    for (size_t i=0; i<__dirichletList.size(); ++i) {
      if (__dirichletList[i]) {
	z[i] = 1;
      }
    }
  }

  void setMatrix (ReferenceCounting<BaseMatrix> givenA,
		  ReferenceCounting<BaseVector> b) const
  {
    switch((*givenA).type()) {
    case BaseMatrix::doubleHashedMatrix: {

      DoubleHashedMatrix& A = dynamic_cast<DoubleHashedMatrix&>(*givenA);

      // Variational Problem's Natural BC
      BoundaryConditionFDMDiscretization<MeshType>
	::__StandardVariationalBorderBilinearOperator(__bcMeshAssociation,
						      *this,
						      A);

      // Dirichlet on the mesh border ...
    
      for (size_t i=0; i<__dirichletList.size(); ++i) {
	if (__dirichletList[i]) {
	  for (DoubleHashedMatrix::iterator lineBrowser = A.beginOfLine(i);
	       lineBrowser != A.endOfLine(i); ++lineBrowser) {
#warning shoul use a syntax like "M.line(i) = 0;"
	    lineBrowser.second() = 0;
	  }
	  // makes the column i to be zero. Here the elimination modifies the second member.
	  for (DoubleHashedMatrix::iterator columnBrowser = A.beginOfColumn(i);
	       columnBrowser != A.endOfColumn(i); ++columnBrowser) {
	    columnBrowser.second() = 0;
	  }

	  A(i,i) = 1.; // sets the diagonal to 1
	}
      }
      break;
    }

    case BaseMatrix::unAssembled: {
      UnAssembledMatrix& A = dynamic_cast<UnAssembledMatrix&>(*givenA);
      A.setBoundaryConditions(this);
      break;
    }

    default: {
      fferr(0) << __FILE__ << ':' << __LINE__ << ":Not Implemented\n";
      std::exit(1);
    }
    }
  }

  void setSecondMember (ReferenceCounting<BaseMatrix> givenA,
			ReferenceCounting<BaseVector> givenB) const
  {
    Vector<real_t>& b = dynamic_cast<Vector<real_t>&>(*givenB);
    __dirichletValues.resize(__degreeOfFreedomSet.size());
    __dirichletValues = 0;

    //! Natural boundary conditions
    BoundaryConditionFDMDiscretization<MeshType>::
      __StandardVariationalBorderLinearOperator(__bcMeshAssociation,
						*this,
						b);

    // Dirichlet on the mesh border ...
    for (size_t i=0; i<problem().numberOfUnknown(); ++i) {
      for (BoundaryConditionSurfaceMeshAssociation
	     ::DirichletMeshAssociation
	     ::iterator ibcMesh = __bcMeshAssociation.bc(i).begin();
	   ibcMesh !=__bcMeshAssociation.bc(i).end();
	   ++ibcMesh) {
	const Dirichlet& D = *(*ibcMesh).first;
	const SurfaceMesh& surfMesh = *(*ibcMesh).second;

	BoundaryConditionFDMDiscretization<MeshType>
	  ::__meshWrapper(surfMesh,__SetSecondMemberDirichlet(D, i, *this));
      }
    }
    if ((*givenA).type() != BaseMatrix::unAssembled) {
      //! proceed to clean elimination
      Vector<real_t> y (__dirichletValues.size());
      (*givenA).timesX(__dirichletValues,y);
      b -= y;
    }

    for (size_t i=0; i<b.size(); ++i) {
      if (__dirichletList[i]) {
	b[i] = __dirichletValues[i];
      }
    }
  }

  void timesX(const BaseVector& X, BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);

    // Natural Boundary Conditions.
    BoundaryConditionFDMDiscretization<MeshType>::
      __StandardVariationalBorderBilinearOperatorTimesX(__bcMeshAssociation,
							*this,
							x, z);

    // Dirichlet on the mesh border ...

    for (size_t i=0; i<__dirichletList.size(); ++i) {
      if (__dirichletList[i]) {
	z[i] = x[i];
      }
    }
  }

  BoundaryConditionDiscretizationElimination(const Problem& problem,
					     MeshType& mesh,
					     const DegreeOfFreedomSet& dof)
    : BoundaryConditionFDMDiscretization<MeshType>(problem, mesh, dof)
  {
    ;
  }

  ~BoundaryConditionDiscretizationElimination()
  {
    ;
  }

  //! internal templates
private:

  class __SetSecondMemberDirichlet
  {
  private:
    const Dirichlet& __dirichlet;

    const size_t __equationNumber;

    const BoundaryConditionDiscretizationElimination& __bc;

  public:

    template <typename SurfaceMeshType>
    void eval(const SurfaceMeshType& surfMesh) const
    {
      typedef FiniteElementTraits<typename SurfaceMeshType::ElementsGeometry>
	FEType;

      typedef typename FEType::Transformation ConformTransformation;

      for (typename SurfaceMeshType::const_iterator icell(surfMesh);
	   not(icell.end()); ++icell) {

	const typename SurfaceMeshType::ElementsGeometry& cell = *icell;
	const ConformTransformation CT(cell);

	for (size_t k=0; k<CT.numberOfQuadratureVertices(); k++) {
	  TinyVector<3> q = CT.quadratureVertex(k);

	  // Index of the vertex of the mesh the closer to q.
	  const Index& iv = __bc.mesh().vertexIndex(q);
	  const Vertex& V = __bc.mesh().vertex(iv);

	  const real_t GValue = __dirichlet.g(V);

	  const size_t I = __bc.__degreeOfFreedomSet(__equationNumber,
						   __bc.mesh().vertexNumber(V));
	  __bc.__dirichletValues[I] = GValue;
	  __bc.__dirichletList[I] = true;
	}
      }
    }

    __SetSecondMemberDirichlet(const Dirichlet &D ,
			       const size_t equationNumber,
			       const BoundaryConditionDiscretizationElimination& bc)
      : __dirichlet(D),
	__equationNumber(equationNumber),
	__bc(bc)
    {
      ;
    }

    __SetSecondMemberDirichlet(__SetSecondMemberDirichlet& s)
      : __dirichlet(s.__dirichlet),
	__equationNumber(s.__equationNumber),
	__bc(s.__bc)
    {
      ;
    }

    ~__SetSecondMemberDirichlet()
    {
      ;
    }
  };

  friend class BoundaryConditionDiscretizationElimination::__SetSecondMemberDirichlet;
};

#endif // BOUNDARY_CONDITION_DISCRETIZATION_ELIMINATION_HPP

