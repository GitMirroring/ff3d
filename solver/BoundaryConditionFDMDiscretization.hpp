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


#ifndef _BOUNDARY_CONDITION_FDM_DISCRETIZATION_HPP_
#define _BOUNDARY_CONDITION_FDM_DISCRETIZATION_HPP_

#include <FiniteElementTraits.hpp>

#include <BoundaryConditionDiscretization.hpp>

#include <SurfaceMeshGenerator.hpp>

#include <SurfaceMeshOfQuadrangles.hpp>
#include <SurfaceMeshOfTriangles.hpp>

#include <MatrixManagement.hpp>

#include <AutoPointer.hpp>
#include <ConformTransformation.hpp>

#include <BoundaryConditionSurfaceMeshAssociation.hpp>


/**
 * @file   BoundaryConditionFDMDiscretization.hpp
 * @author Stephane Del Pino
 * @date   Sun Nov 24 17:37:59 2002
 * 
 * @brief Fictitious domain method discretization of boundary
 * conditions
 * 
 */

template <typename MeshType>
class BoundaryConditionFDMDiscretization
  : public BoundaryConditionDiscretization
{
public:
  typedef typename MeshType::ElementsGeometry ElementType;
  typedef FiniteElementTraits<ElementType> FiniteElement; /**< The Q1 finite element */

protected:
  MeshType& __mesh;

  mutable BoundaryConditionSurfaceMeshAssociation __bcMeshAssociation;

public:

  const MeshType& mesh() const
  {
    return __mesh;
  }

  MeshType& mesh()
  {
    return __mesh;
  }

  BoundaryConditionFDMDiscretization(const Problem& problem,
				     MeshType& aMesh,
				     const DegreeOfFreedomSet& dof)
    : BoundaryConditionDiscretization(problem,dof),
      __mesh(aMesh)
  {
    ffout(3) << "Generating Surface Meshes\n";
    SurfaceMeshGenerator S;
    S.generatesAllSufaceMeshes(__problem,
			       __bcMeshAssociation,
			       mesh());
  }

  virtual ~BoundaryConditionFDMDiscretization()
  {
    ;
  }

  //! Here comes the template structures
protected:

  template <typename MatrixType>
  friend class __SetVariationalBoundaryConditionsAlphaUV
  {
  private:
    const UserFunction& __alpha;

    const size_t __equationNumber;

    const size_t __unknownNumber;

    MatrixType& __A;

    const BoundaryConditionFDMDiscretization<MeshType>& __bc;

  public:

    template <typename SurfaceMeshType>
    void eval(const SurfaceMeshType& surfaceMesh) const
    {
      typedef FiniteElementTraits<typename SurfaceMeshType::ElementsGeometry>
	FEType;

      typedef typename FEType::Transformation ConformTransformation;

      const Q1FiniteElement& Q1
	= Q1FiniteElement::instance();

      AutoPointer<ConformTransformationQ1StructuredHexahedra> pT;

      const CartesianHexahedron* currentCell = 0;

      for (typename SurfaceMeshType::const_iterator icell = surfaceMesh.begin();
	   icell != surfaceMesh.end(); ++icell) {
	const typename SurfaceMeshType::ElementsGeometry& cell = *icell;
	const ConformTransformation CT(cell);

	const CartesianHexahedron& H
	  = static_cast<const CartesianHexahedron&>(cell.mother());

	if(currentCell != &H) {
	  pT = new ConformTransformationQ1StructuredHexahedra(H);
	  currentCell = &H;
	}

	const ConformTransformationQ1StructuredHexahedra& T = *pT;

	for (size_t k=0; k<CT.numberOfQuadratureVertices(); k++) {
	  TinyVector<3> q = CT.quadratureVertex(k);
	  const real_t weight = CT.quadratureWeight(k); // Suface of SurfElem

	  TinyVector<3> coordinates;
	  T.invertT(q, coordinates);

	  const real_t AlphaValue = __alpha(q);

	  typename FiniteElement::ElementaryVector W;
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++)
	    W[l] = Q1.W(l,coordinates);

	  typename FiniteElement::ElementaryMatrix WiWj;

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++)
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++)
	      WiWj(l,m) = W[l] * W[m];

	  size_t indicesI[FiniteElement::NumberOfDOF];
	  size_t indicesJ[FiniteElement::NumberOfDOF];
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    indicesI[l] = __bc.__degreeOfFreedomSet(__unknownNumber,
						    __bc.mesh().vertexNumber(H(l)));
	    indicesJ[l] = __bc.__degreeOfFreedomSet(__equationNumber,
						    __bc.mesh().vertexNumber(H(l)));
	  }

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I = indicesI[l];
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
	      const size_t J = indicesJ[m];
	      __A(I,J) += weight * AlphaValue * WiWj(l,m);
	    }
	  }
	}
      }
    }

    __SetVariationalBoundaryConditionsAlphaUV(const UserFunction& alpha,
					      const size_t equationNumber,
					      const size_t unknownNumber,
					      MatrixType& A,
					      const BoundaryConditionFDMDiscretization<MeshType>& bc)
      :__alpha(alpha),
       __equationNumber(equationNumber),
       __unknownNumber(unknownNumber),
       __A(A),
       __bc(bc)
    {
      ;
    }

    __SetVariationalBoundaryConditionsAlphaUV(const __SetVariationalBoundaryConditionsAlphaUV& S)
      : __alpha(S.__alpha),
	__equationNumber(S.__equationNumber),
	__unknownNumber(S.__unknownNumber),
	__A(S.__A),
	__bc(S.__bc)
    {
      ;
    }

    ~__SetVariationalBoundaryConditionsAlphaUV()
    {
      ;
    }
  };

  template <typename VectorType>
  friend class __GetDiagonalNaturalBoundaryConditions
  {
  private:
    const UserFunction& __alpha;

    const size_t __equationNumber;

    VectorType& __z;

    const BoundaryConditionFDMDiscretization& __bc;

  public:

    template <typename SurfaceMeshType>
    void eval(const SurfaceMeshType& surfaceMesh) const
    {
      typedef FiniteElementTraits<typename SurfaceMeshType::ElementsGeometry>
	FEType;

      typedef typename FEType::Transformation ConformTransformation;

      const Q1FiniteElement& Q1
	= Q1FiniteElement::instance();

      AutoPointer<ConformTransformationQ1StructuredHexahedra> pT;

      const CartesianHexahedron* currentCell = 0;

      for (typename SurfaceMeshType::const_iterator icell = surfaceMesh.begin();
	   icell != surfaceMesh.end(); ++icell) {
	const typename SurfaceMeshType::ElementsGeometry& cell = *icell;
	const ConformTransformation CT(cell);

	const CartesianHexahedron& H
	  = static_cast<const CartesianHexahedron&>(cell.mother());

	if(currentCell != &H) {
	  pT = new ConformTransformationQ1StructuredHexahedra(H);
	  currentCell = &H;
	}

	const ConformTransformationQ1StructuredHexahedra& T = *pT;

	for (size_t k=0; k<CT.numberOfQuadratureVertices(); k++) {
	  TinyVector<3> q = CT.quadratureVertex(k);
	  const real_t weight = CT.quadratureWeight(k); // Suface of SurfElem

	  TinyVector<3> coordinates;
	  T.invertT(q, coordinates);

	  const real_t AlphaValue = __alpha(q);

	  typename FiniteElement::ElementaryVector W;

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) 
	    W[l] = Q1.W(l,coordinates);

	  size_t indices[FiniteElement::NumberOfDOF];
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    indices[l] = __bc.__degreeOfFreedomSet(__equationNumber,
						   __bc.mesh().vertexNumber(H(l)));
	  }

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t& I = indices[l];
	    __z[I] += W[l] * W[l] * weight * AlphaValue;
	  }
	}
      }
    }

    __GetDiagonalNaturalBoundaryConditions(const UserFunction& alpha,
					   const size_t equationNumber,
					   VectorType& z,
					   const BoundaryConditionFDMDiscretization& bc)
      : __alpha(alpha),
	__equationNumber(equationNumber),
	__z(z),
	__bc(bc)
    {
      ;
    }

    __GetDiagonalNaturalBoundaryConditions(__GetDiagonalNaturalBoundaryConditions& G)
      : __alpha(G.__alpha),
	__equationNumber(G.__equationNumber),
	__z(G.__z),
	__bc(G.__bc)
    {
      ;
    }

    ~__GetDiagonalNaturalBoundaryConditions()
    {
      ;
    }
  };

  template <typename VectorType>
  friend class __SetVariationalBoundaryConditionsFV
  {
  private:
    const UserFunction& __g;

    const size_t __equationNumber;

    VectorType& __b;

    const BoundaryConditionFDMDiscretization<MeshType>& __bc;

  public:

    template <typename SurfaceMeshType>
    void eval(const SurfaceMeshType& surfaceMesh) const
    {
      typedef FiniteElementTraits<typename SurfaceMeshType::ElementsGeometry>
	FEType;

      typedef typename FEType::Transformation ConformTransformation;

      const Q1FiniteElement& Q1
	= Q1FiniteElement::instance();

      const CartesianHexahedron* currentCell = 0;

      AutoPointer<ConformTransformationQ1StructuredHexahedra> pT;

      for (typename SurfaceMeshType::const_iterator icell = surfaceMesh.begin();
	   icell != surfaceMesh.end(); ++icell) {
	const typename SurfaceMeshType::ElementsGeometry& cell = *icell;
	const ConformTransformation CT(cell);

	const CartesianHexahedron& H
	  = static_cast<const CartesianHexahedron&>(cell.mother());

	if (currentCell != &H) {
	    pT = new ConformTransformationQ1StructuredHexahedra(H);
	    currentCell = &H;
	}

	const ConformTransformationQ1StructuredHexahedra& T = *pT;

	for (size_t k=0; k<CT.numberOfQuadratureVertices(); k++) {
	  TinyVector<3> q = CT.quadratureVertex(k);
	  const real_t weight = CT.quadratureWeight(k); // Suface of SurfElem

	  TinyVector<3> coordinates;
	  T.invertT(q, coordinates);

	  const real_t GValue = __g(q);

	  typename FiniteElement::ElementaryVector W;
	  size_t indices[FiniteElement::NumberOfDOF];

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    W[l] = Q1.W(l,coordinates);
	    indices[l] = __bc.mesh().vertexNumber(H(l));
	  }

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I = __bc.__degreeOfFreedomSet(__equationNumber,
						       indices[l]);
	    __b[I] += weight * GValue * W[l];
	  }
	}
      }
    }

    __SetVariationalBoundaryConditionsFV(const UserFunction& g,
					 const size_t equationNumber,
					 VectorType& b,
					 const BoundaryConditionFDMDiscretization& bc)
      : __g(g),
	__equationNumber(equationNumber),
	__b(b),
	__bc(bc)
    {
      ;
    }

    __SetVariationalBoundaryConditionsFV(const __SetVariationalBoundaryConditionsFV& S)
      : __g(S.__g),
	__equationNumber(S.__equationNumber),
	__b(S.__b),
	__bc(S.__bc)
    {
      ;
    }

    ~__SetVariationalBoundaryConditionsFV()
    {
      ;
    }
  };

  template <typename VectorType>
  friend class __VariationalBoundaryConditionsAlphaUVTimesX
  {
  private:
    const UserFunction& __alpha;

    const size_t __equationNumber;

    const size_t __unknownNumber;

    const VectorType& __x;

    VectorType& __z;

    const BoundaryConditionFDMDiscretization<MeshType>& __bc;

  public:


    template <typename SurfaceMeshType>
    void eval(SurfaceMeshType& surfaceMesh) const
    {
      typedef FiniteElementTraits<typename SurfaceMeshType::ElementsGeometry>
	FEType;

      typedef typename FEType::Transformation ConformTransformation;

      const Q1FiniteElement& Q1
	= Q1FiniteElement::instance();

      AutoPointer<ConformTransformationQ1StructuredHexahedra> pT;

      const CartesianHexahedron* currentCell = 0;

      for (typename SurfaceMeshType::const_iterator icell = surfaceMesh.begin();
	   icell != surfaceMesh.end(); ++icell) {
	const typename SurfaceMeshType::ElementsGeometry& cell = *icell;
	const ConformTransformation CT(cell);

	const CartesianHexahedron& H
	  = static_cast<const CartesianHexahedron&>(cell.mother());

	if(currentCell != &H) {
	  pT = new ConformTransformationQ1StructuredHexahedra(H);
	  currentCell = &H;
	}

	const ConformTransformationQ1StructuredHexahedra& T = *pT;

	for (size_t k=0; k<CT.numberOfQuadratureVertices(); k++) {
	  TinyVector<3> q = CT.quadratureVertex(k);

	  const real_t weight = CT.quadratureWeight(k); // Suface of SurfElem

	  TinyVector<3> coordinates;
	  T.invertT(q, coordinates);

	  const real_t AlphaValue = __alpha(q);

	  typename FiniteElement::ElementaryVector W;
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) 
	    W[l] = Q1.W(l,coordinates);

	  typename FiniteElement::ElementaryMatrix WiWj;

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++)
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++)
	      WiWj(l,m) = W[l] * W[m];

	  size_t indicesI[FiniteElement::NumberOfDOF];
	  size_t indicesJ[FiniteElement::NumberOfDOF];
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    indicesI[l] = __bc.__degreeOfFreedomSet(__unknownNumber,
						    __bc.mesh().vertexNumber(H(l)));
	    indicesJ[l] = __bc.__degreeOfFreedomSet(__equationNumber,
						    __bc.mesh().vertexNumber(H(l)));
	  }
	    
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I = indicesI[l];
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
	      const size_t J = indicesJ[m];
	      __z[J] += WiWj(l,m) * weight * AlphaValue * __x[I];
	    }
	  }
	}
      }
    }

    __VariationalBoundaryConditionsAlphaUVTimesX(const UserFunction& alpha,
						 const size_t& equationNumber,
						 const size_t& unknownNumber,
						 const VectorType& x,
						 VectorType& z,
						 const BoundaryConditionFDMDiscretization<MeshType>& bc)
      : __alpha(alpha),
	__equationNumber(equationNumber),
	__unknownNumber(unknownNumber),
	__x(x),
	__z(z),
	__bc(bc)
    {
      ;
    }

    __VariationalBoundaryConditionsAlphaUVTimesX(const __VariationalBoundaryConditionsAlphaUVTimesX& V)
      : __alpha(V.__alpha),
	__equationNumber(V.__equationNumber),
	__unknownNumber(V.__unknownNumber),
	__x(V.__x),
	__z(V.__z),
	__bc(V.__bc)
    {
      ;
    }

    ~__VariationalBoundaryConditionsAlphaUVTimesX()
    {
      ;
    }
  };



  template <typename FunctionClass>
  static void __meshWrapper(const SurfaceMesh& surfmesh, const FunctionClass& F)
  {
    switch (surfmesh.type()) {
    case Mesh::surfaceMeshTriangles: {
      const SurfaceMeshOfTriangles& surfTria
	= dynamic_cast<const SurfaceMeshOfTriangles&>(surfmesh);
      F.eval(surfTria);
      break;
    }
    case Mesh::surfaceMeshQuadrangles: {
      const SurfaceMeshOfQuadrangles& surfQuad
	= dynamic_cast<const SurfaceMeshOfQuadrangles&>(surfmesh);
      F.eval(surfQuad);
      break;
    }
    default: {
      fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      std::exit(1);
    }
    }
  }



  template <typename VectorType>
  static void
  __StandardGetDiagonalVariationalBorderBilinearOperator(const BoundaryConditionSurfaceMeshAssociation& __bcMeshAssociation,
							 const BoundaryConditionFDMDiscretization<MeshType>& __bc,
							 VectorType& z)
  {
    for (BoundaryConditionSurfaceMeshAssociation
	   ::BilinearBorderOperatorMeshAssociation
	   ::const_iterator i = __bcMeshAssociation.beginOfBilinear();
	 i != __bcMeshAssociation.endOfBilinear(); ++i) {

      switch ((*(*i).first).type()) {
      case VariationalBilinearBorderOperator::alphaUV: {

	const VariationalBorderOperatorAlphaUV& V
	  = dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*(*i).first);

	const SurfaceMesh& surfMesh = *((*i).second);

	BoundaryConditionFDMDiscretization<MeshType>
	  ::__meshWrapper(surfMesh,
			  BoundaryConditionFDMDiscretization<MeshType>
			  ::__GetDiagonalNaturalBoundaryConditions<VectorType> (V.alpha(),
										V.testFunctionNumber(), z,
										__bc));
	break;
      }
      default: {
	fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }

  template <typename MatrixType>
  static void
  __StandardVariationalBorderBilinearOperator(const BoundaryConditionSurfaceMeshAssociation& __bcMeshAssociation,
					      const BoundaryConditionFDMDiscretization<MeshType>& __bc,
					      MatrixType& A)
  {
    for (BoundaryConditionSurfaceMeshAssociation
	   ::BilinearBorderOperatorMeshAssociation
	   ::const_iterator i = __bcMeshAssociation.beginOfBilinear();
	 i != __bcMeshAssociation.endOfBilinear(); ++i) {

      switch ((*(*i).first).type()) {
      case VariationalBilinearBorderOperator::alphaUV: {

	const VariationalBorderOperatorAlphaUV& V
	  = dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*(*i).first);

	const SurfaceMesh& surfMesh = *((*i).second);

	BoundaryConditionFDMDiscretization<MeshType>
	  ::__meshWrapper(surfMesh,
			  BoundaryConditionFDMDiscretization<MeshType>
			  ::__SetVariationalBoundaryConditionsAlphaUV<MatrixType> (V.alpha(),
										   V.testFunctionNumber(),
										   V.unknownNumber(),
										   A,
										   __bc));
	break;
      }
      default: {
	fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }

  template <typename VectorType>
  static void
  __StandardVariationalBorderLinearOperator(const BoundaryConditionSurfaceMeshAssociation& __bcMeshAssociation,
					    const BoundaryConditionFDMDiscretization<MeshType>& __bc,
					    VectorType& b)
  {
    for (BoundaryConditionSurfaceMeshAssociation
	   ::LinearBorderOperatorMeshAssociation
	   ::const_iterator i = __bcMeshAssociation.beginOfLinear();
	 i != __bcMeshAssociation.endOfLinear(); ++i) {

      switch ((*(*i).first).type()) {
      case VariationalLinearBorderOperator::FV: {

	const VariationalBorderOperatorFV& V
	  = dynamic_cast<const VariationalBorderOperatorFV&>(*(*i).first);

	const SurfaceMesh& surfMesh = *((*i).second);

	BoundaryConditionFDMDiscretization<MeshType>
	  ::__meshWrapper(surfMesh,
			  BoundaryConditionFDMDiscretization<MeshType>
			  ::__SetVariationalBoundaryConditionsFV<VectorType> (V.f(),
									      V.testFunctionNumber(), b,
									      __bc));
	break;
      }
      default: {
	fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }


  template <typename VectorType>
  static void
  __StandardVariationalBorderBilinearOperatorTimesX(BoundaryConditionSurfaceMeshAssociation& __bcMeshAssociation,
						    const BoundaryConditionFDMDiscretization<MeshType>& __bc,
						    const VectorType& x,
						    VectorType& z)
  {
    for (BoundaryConditionSurfaceMeshAssociation
	   ::BilinearBorderOperatorMeshAssociation
	   ::iterator i = __bcMeshAssociation.beginOfBilinear();
	 i != __bcMeshAssociation.endOfBilinear(); ++i) {

      switch ((*(*i).first).type()) {
      case VariationalBilinearBorderOperator::alphaUV: {

	const VariationalBorderOperatorAlphaUV& V
	  = dynamic_cast<const VariationalBorderOperatorAlphaUV&>(*(*i).first);

	const SurfaceMesh& surfMesh = *((*i).second);

	BoundaryConditionFDMDiscretization<MeshType>
	  ::__meshWrapper(surfMesh,
			  __VariationalBoundaryConditionsAlphaUVTimesX<VectorType>(V.alpha(),
										   V.testFunctionNumber(),
										   V.unknownNumber(),
										   x,
										   z,
										   __bc));
	break;
      }
      default: {
	fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }
};

#endif // _BOUNDARY_CONDITION_FDM_DISCRETIZATION_HPP_

