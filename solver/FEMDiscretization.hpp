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


#ifndef FEM_DISCRETIZATION_HPP
#define FEM_DISCRETIZATION_HPP

/**
 * @file   FEMDiscretization.hpp
 * @author Stephane Del Pino
 * @date   Sat Apr 12 18:17:18 2003
 * 
 * @brief  PDE discretization using finite element method.
 * 
 * Partial Differential Equation discretization using finite element
 * method. The trick here is that elementary matrices assembling is
 * factorized in order to optimize the process.
 *
 * @warning variational formula is not complete for right hand side
 * containing partial differential operators.
 * @todo re-implement rhs discretization using the same design than
 * for left part.
 */

#include <ElementaryMatrixSet.hpp>

#include <Discretization.hpp>

#include <Mesh.hpp>
#include <Structured3DMesh.hpp>

#include <DiscretizedOperators.hpp>
#include <DegreeOfFreedomSet.hpp>

#include <FiniteElementTraits.hpp>

#include <PDE.hpp>
#include <PDEProblem.hpp>
#include <MassOperator.hpp>
#include <FirstOrderOperator.hpp>
#include <DivMuGrad.hpp>
#include <SecondOrderOperator.hpp>

#include <Timer.hpp>
#include <Q1FiniteElement.hpp>

#include <DoubleHashedMatrix.hpp>
#include <UnAssembledMatrix.hpp>

#include <VariationalProblem.hpp>

#include <VariationalOperatorFV.hpp>
#include <VariationalOperatorFdxGV.hpp>
#include <VariationalOperatorFgradGgradV.hpp>

#include <ConformTransformation.hpp>

#warning Should not use language classes here
#include <FunctionExpression.hpp>
#include <MeshExpression.hpp>


template <typename GivenMeshType>
class FEMDiscretization
  : public Discretization
{
public:
  /// The type of mesh used for discretization
  typedef GivenMeshType MeshType;

  /// The geometry of finite elements
  typedef typename MeshType::ElementsGeometry ElementsGeometry;

  /// The finite element
  typedef FiniteElementTraits<ElementsGeometry> FiniteElement;

  /// Finite element type
  typedef typename FiniteElement::Type FiniteElementType;

  /// Elementary matrices type
  typedef typename FiniteElement::ElementaryMatrix         ElementaryMatrixType;

  /// Elementary vector type
  typedef typename FiniteElement::ElementaryVector         ElementaryVectorType;

  /// type of transformation from reference element
  typedef typename FiniteElement::Transformation           ConformTransformation;

  /// Associated jacobian
  typedef typename FiniteElement::JacobianTransformation   JacobianTransformation;

private:
  /// Mesh used to perform discretization
  MeshType& __mesh;

  /// Set of elementary matrices
  mutable ElementaryMatrixSet <ElementaryMatrixType> __eSet;

  /// Operators that are discretized
  mutable DiscretizedOperators<ElementaryMatrixType> __discretizedOperators;

  /// Set of degrees of freedom
  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  /** 
   * Generates elementary vector
   * 
   * @param eVector the generated elementary vector
   * @param J the jacobian of the transformation
   * @param f the function to discretize
   */
  void
  generatesElementaryVector(ElementaryVectorType& eVector,
			    const JacobianTransformation& J,
			    const ElementaryVectorType& f) const
  {
    FiniteElementType::instance().integrateWj(eVector,J,f);
  }

  /** 
   * Generates elementary matrices set for a given element
   * 
   * @param eSet the set of elementary matrices
   * @param J the jacobian of the transformation
   */
  void
  generatesElementaryMatrix(ElementaryMatrixSet<ElementaryMatrixType>& eSet,
			    const JacobianTransformation& J) const
  {
    if (eSet.isMassOperator()) {
      generatesElementaryMatrix(PDEOperator::massop,
				J, eSet.massOperator());
    }
    if (eSet.isFirstOrderOperator()) {
      for (size_t i=0; i<3; ++i) {
	if (eSet.isFirstOrderUdxV(i)) {
	  generatesElementaryMatrix(PDEOperator::firstorderopTransposed,
				    J,eSet.firstOrderOperatorUdxV(i),i);
	}
	if (eSet.isFirstOrderDxUV(i)) {
	  generatesElementaryMatrix(PDEOperator::firstorderop, J,
				    eSet.firstOrderOperatorDxUV(i),i);
	}
      }
    }
    if (eSet.isSecondOrderOperator()) {
      for (size_t i=0; i<3; ++i)
	for (size_t j=0; j<3; ++j) {
	  if (eSet.isSecondOrderOperator(i,j)) {
	    generatesElementaryMatrix(PDEOperator::secondorderop, J,
				      eSet.secondOrderOperator(i,j),i,j);
	  }
	}
    }
    if (eSet.isDivMuGrad()) {
      generatesElementaryMatrix(PDEOperator::divmugrad, J, eSet.divMuGrad());
    }
  }

  /** 
   * Generates an elementary matrix for a given operator in an
   * element. The row and column number can be specified when operator
   * is not scalar: \f$ \partial x_i(w_l)\partial x_j(w_k)\f$ for instance.
   * 
   * @param operatorType type of the operator
   * @param J jacobian of the transformation
   * @param matelem generated elementary matrix
   * @param i row number
   * @param j column number
   */
  void
  generatesElementaryMatrix(const PDEOperator::Type operatorType,
			    const JacobianTransformation& J,
			    ElementaryMatrixType& matelem,
			    const size_t i = 0, const size_t j = 0) const
  {
    matelem = 0;
    switch(operatorType) {
    case PDEOperator::firstorderop: {
      FiniteElementType::instance().integrateDWjWi(matelem,i,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::firstorderopTransposed: {
      FiniteElementType::instance().integrateWjDWi(matelem,i,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::divmugrad: {
      FiniteElementType::instance().integrateDWjDWi(matelem,0,0,J);
      FiniteElementType::instance().integrateDWjDWi(matelem,1,1,J);
      FiniteElementType::instance().integrateDWjDWi(matelem,2,2,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::secondorderop: {
      FiniteElementType::instance().integrateDWjDWi(matelem,i,j,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::massop: {
      FiniteElementType::instance().integrateWjWi(matelem,J);
      matelem *= J.jacobianDet();
      break;
    }
    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
    }
    }
  }

public:
  /** 
   * Assembles the matrix associated to the PDE operators of the PDE
   * problem.
   * 
   */
  void assembleMatrix()
  {
    Timer t;

    ffout(2) << "Assembling matrix\n";
    t.start();
  
    switch ((__A).type()) {
    case BaseMatrix::doubleHashedMatrix: {

      DoubleHashedMatrix& A = dynamic_cast<DoubleHashedMatrix&>(__A);

      for(typename MeshType::const_iterator icell=__mesh.begin();
	  icell != __mesh.end(); ++icell) {
	const ElementsGeometry& K = *icell;

	size_t indices[FiniteElement::NumberOfDOF];
	for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	  indices[l] = __mesh.vertexNumber(K(l));
	}

	ConformTransformation T(K);
	JacobianTransformation J(T);
	generatesElementaryMatrix(__eSet,J);

	TinyVector<3> massCenter;
	T.value(0.5,0.5,0.5, massCenter);

	for(typename DiscretizedOperators<ElementaryMatrixType>
	      ::iterator iOperator = __discretizedOperators.begin();
	    iOperator != __discretizedOperators.end(); ++iOperator) {
	  const real_t coef = ((*iOperator).second)(massCenter);

	  const ElementaryMatrixType& elementaryMatrix
	    = (*(*iOperator).first);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I // Index of Ith value
	      = __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
	      const size_t J // Index of Jth value
		= __degreeOfFreedomSet(((*iOperator).second).j(), indices[m]);
	      A(I,J) += coef*elementaryMatrix(l,m);
	    }
	  }
	}
      }
      break;
    }
    case BaseMatrix::unAssembled: {
      UnAssembledMatrix& A = dynamic_cast<UnAssembledMatrix&>(__A);
      A.setDiscretization(this);
      break;
    }

    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
    }
    }
    ffout(2) << "done\n";
    t.stop();
    ffout(3) << "Assembling cost: " << t << '\n';
  }

  /** 
   *  Applies directly the operator discretization to the vector X.
   * 
   * @param X input vector
   * @param Z \f$ z=Ax \f$
   */
  void timesX(const BaseVector& X, BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z=0;

    for(typename MeshType::const_iterator icell=__mesh.begin();
	icell != __mesh.end(); ++icell) {
      const ElementsGeometry& K = *icell;

      ConformTransformation T(K);
      JacobianTransformation J(T);
      generatesElementaryMatrix(__eSet,J);

      size_t indices[FiniteElement::NumberOfDOF];
      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	indices[l] = __mesh.vertexNumber(K(l));
      }

      TinyVector<3> massCenter;
      T.value(0.5,0.5,0.5,massCenter);

      for (size_t i=0; i<problem().numberOfUnknown(); ++i) {

	for(typename DiscretizedOperators<ElementaryMatrixType>
	      ::iterator iOperator = __discretizedOperators.begin();
	    iOperator != __discretizedOperators.end(); ++iOperator) {
	  const real_t coef = ((*iOperator).second)(massCenter);
	  const ElementaryMatrixType& elementaryMatrix
	    = (*(*iOperator).first);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I1 // Index of Ith value
	      = __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	    for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
	      const size_t I2 // Index of Jth value
		= __degreeOfFreedomSet(((*iOperator).second).j(), indices[m]);
	      z[I2] += coef*elementaryMatrix(l,m)*x[I1];
	    }
	  }
	}
      }
    }
  }

  /** 
   * Computes diagonal of the operator
   * 
   * @param Z diagonal of the operator
   */
  void getDiagonal(BaseVector& Z) const
  {
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z=0;

    for(typename MeshType::const_iterator icell = __mesh.begin();
	icell != __mesh.end(); ++icell) {
      const ElementsGeometry& K = *icell;

      ConformTransformation T(K);
      JacobianTransformation J(T);
      generatesElementaryMatrix(__eSet,J);

      size_t indices[FiniteElement::NumberOfDOF];
      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	indices[l] = __mesh.vertexNumber(K(l));
      }

      TinyVector<3> massCenter;
      T.value(0.5,0.5,0.5,massCenter);

      for (size_t i=0; i<problem().numberOfUnknown(); ++i) {

	for(typename DiscretizedOperators<ElementaryMatrixType>
	      ::iterator iOperator = __discretizedOperators.begin();
	    iOperator != __discretizedOperators.end(); ++iOperator) {
	  const real_t coef = ((*iOperator).second)(massCenter);

	  const ElementaryMatrixType& elementaryMatrix
	    = (*(*iOperator).first);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I // Index of Ith value
	      = __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	    z[I] += coef*elementaryMatrix(l,l);
	  }
	}
      }
    }
  }

  /** 
   * Second member assembling
   * 
   */
  void assembleSecondMember()
  {
    ffout(2) << "Assembling Second Member\n";
    //! The elementary vector
    ElementaryVectorType eVect;
    Vector<real_t>& b = (static_cast<Vector<real_t>&>(__b));
    b = 0;

    switch(problem().type()) {
    case Problem::pdeProblem: {
      const PDESystem& pdeSystem
	= static_cast<const PDESystem&>(problem());

      for(typename MeshType::const_iterator icell = __mesh.begin();
	  icell != __mesh.end(); ++icell) {

	const ElementsGeometry& K = *icell;
	eVect = 0;
	ConformTransformation T(K);
	JacobianTransformation J(T);
	TinyVector<FiniteElement::NumberOfDOF, int> index;
	TinyVector<FiniteElement::NumberOfDOF, TinyVector<3> > quadrature;

	for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	  quadrature[l] = T.quadratureVertex(l);
	  index[l] = __mesh.vertexNumber(K(l));
	}

	for (size_t i=0; i<problem().numberOfUnknown(); ++i) {
	  ElementaryVectorType f;
	  const UserFunction& F = pdeSystem.secondMember(i);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l)
	    f[l] = F(quadrature[l]);

	  generatesElementaryVector(eVect,J,f);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    const size_t dof = __degreeOfFreedomSet(i,index[l]);
	    b[dof] += eVect[l]*J.jacobianDet();
	  }
	}
      }
      break;
    }
    case Problem::variationalProblem: {
      fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      std::exit(1);
      break;
    }
    default: {
      fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      std::exit(1);
    }
    }
  }

  /** 
   * Access function to the discretization mesh
   * 
   * @return the mesh
   */
  Mesh& mesh()
  {
    return (__mesh);
  }

  /** 
   * Read only access to the discretization mesh
   * 
   * @return the mesh
   */
  const Mesh& mesh() const
  {
    return (__mesh);
  }


public:

  /** 
   * Constructor of the discretization
   * 
   * @param p the problem
   * @param m the mesh used for discretization
   * @param a matrix storing discretization
   * @param bb vector that stores second member discretization
   * @param dof degrees of freedom set
   * 
   */
  FEMDiscretization(const Problem& p,
		    MeshType& m,
		    BaseMatrix& a,
		    BaseVector& bb,
		    const DegreeOfFreedomSet& dof)
    : Discretization(Discretization::FEM,p,a,bb),
      __mesh(m),
      __eSet(problem()),
      __discretizedOperators(__eSet,problem()),
      __degreeOfFreedomSet(dof)
  {
    ;
  }

  /** 
   * Virtual destructor
   * 
   */
  virtual ~FEMDiscretization()
  {
    ;
  }
};


/**
 * This is specialisation in the particular case of Cartesian grids.
 * It is an important specialization since the elementary matrices are
 * computed \bf once for all!
 */
template <>
class FEMDiscretization<Structured3DMesh>
  : public Discretization
{
public:
  /// The type of mesh used for discretization
  typedef Structured3DMesh MeshType;

  /// The geometry of finite elements
  typedef MeshType::ElementsGeometry ElementsGeometry;

  /// The finite element
  typedef FiniteElementTraits<ElementsGeometry> FiniteElement; /**< The Q1 finite element */

  /// Finite element type
  typedef FiniteElement::Type FiniteElementType;

  /// Elementary matrices type
  typedef FiniteElement::ElementaryMatrix         ElementaryMatrixType;

  /// Elementary vector type
  typedef FiniteElement::ElementaryVector         ElementaryVectorType;

  /// type of transformation from reference element
  typedef FiniteElement::Transformation           ConformTransformation;

  /// Associated jacobian
  typedef FiniteElement::JacobianTransformation   JacobianTransformation;

private:
  /// Mesh used to perform discretization
  MeshType& __mesh;

  /// Set of elementary matrices
  mutable ElementaryMatrixSet <ElementaryMatrixType> __eSet;

  /// Operators that are discretized
  mutable DiscretizedOperators<ElementaryMatrixType> __discretizedOperators;

  /// Set of degrees of freedom
  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  /** 
   * Generates elementary vector
   * 
   * @param eVector the generated elementary vector
   * @param J the jacobian of the transformation
   * @param f the function to discretize
   */
  void
  generatesElementaryVector(ElementaryVectorType& eVector,
			    const JacobianTransformation& J,
			    const ElementaryVectorType& f) const
  {
    FiniteElementType::instance().integrateWj(eVector,J,f);
  }

  /** 
   * Generates elementary matrices set for a given element
   * 
   * @param eSet the set of elementary matrices
   * @param J the jacobian of the transformation
   */
  void
  generatesElementaryMatrix(ElementaryMatrixSet<TinyMatrix<8,8> >& eSet,
			    const JacobianTransformation& J) const
  {
    if (eSet.isMassOperator()) {
      generatesElementaryMatrix(PDEOperator::massop,
				J, eSet.massOperator());
    }
    if (eSet.isFirstOrderOperator()) {
      for (size_t i=0; i<3; ++i) {
	if (eSet.isFirstOrderUdxV(i)) {
	  generatesElementaryMatrix(PDEOperator::firstorderopTransposed,
				    J,eSet.firstOrderOperatorUdxV(i),i);
	}
	if (eSet.isFirstOrderDxUV(i)) {
	  generatesElementaryMatrix(PDEOperator::firstorderop, J,
				    eSet.firstOrderOperatorDxUV(i),i);
	}
      }
    }
    if (eSet.isSecondOrderOperator()) {
      for (size_t i=0; i<3; ++i)
	for (size_t j=0; j<3; ++j) {
	  if (eSet.isSecondOrderOperator(i,j)) {
	    generatesElementaryMatrix(PDEOperator::secondorderop, J,
				      eSet.secondOrderOperator(i,j),i,j);
	  }
	}
    }
    if (eSet.isDivMuGrad()) {
      generatesElementaryMatrix(PDEOperator::divmugrad, J, eSet.divMuGrad());
    }
  }

  /** 
   * Generates an elementary matrix for a given operator in an
   * element. The row and column number can be specified when operator
   * is not scalar: \f$ \partial x_i(w_l)\partial x_j(w_k)\f$ for instance.
   * 
   * @param operatorType type of the operator
   * @param J jacobian of the transformation
   * @param matelem generated elementary matrix
   * @param i row number
   * @param j column number
   */
  void
  generatesElementaryMatrix(const PDEOperator::Type operatorType,
			    const JacobianTransformation& J,
			    ElementaryMatrixType& matelem,
			    const size_t i = 0, const size_t j = 0) const
  {
    matelem = 0;
    switch(operatorType) {
    case PDEOperator::firstorderop: {
      FiniteElementType::instance().integrateDWjWi(matelem,i,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::firstorderopTransposed: {
      FiniteElementType::instance().integrateWjDWi(matelem,i,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::divmugrad: {
      FiniteElementType::instance().integrateDWjDWi(matelem,0,0,J);
      FiniteElementType::instance().integrateDWjDWi(matelem,1,1,J);
      FiniteElementType::instance().integrateDWjDWi(matelem,2,2,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::secondorderop: {
      FiniteElementType::instance().integrateDWjDWi(matelem,i,j,J);
      matelem *= J.jacobianDet();
      break;
    }
    case PDEOperator::massop: {
      FiniteElementType::instance().integrateWjWi(matelem,J);
      matelem *= J.jacobianDet();
      break;
    }
    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
    }
    }
  }

public:
  /** 
   * Assembles the matrix associated to the PDE operators of the PDE
   * problem.
   * 
   */
  void assembleMatrix()
  {
    Timer t;

    ffout(3) << "Assembling matrix\n";
    t.start();
    
    switch ((__A).type()) {
    case BaseMatrix::doubleHashedMatrix: {

      DoubleHashedMatrix& A = dynamic_cast<DoubleHashedMatrix&>(__A);

      ConformTransformation T0(*(__mesh.begin()));
      JacobianTransformation J(T0);
	generatesElementaryMatrix(__eSet,J);

	for(MeshType::const_iterator icell = __mesh.begin();
	    icell != __mesh.end(); ++icell) {
	  const ElementsGeometry& K = *icell;
	  ConformTransformation T(K);
	  TinyVector<3> massCenter;
	  T.value(0.5,0.5,0.5, massCenter);

	  size_t indices[FiniteElement::NumberOfDOF];
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    indices[l] = __mesh.vertexNumber(K(l));
	  }
	  for(DiscretizedOperators<ElementaryMatrixType>
		::iterator iOperator = __discretizedOperators.begin();
	      iOperator != __discretizedOperators.end(); ++iOperator) {

	    const real_t coef = ((*iOperator).second)(massCenter);

	    const ElementaryMatrixType& elementaryMatrix
	      = (*(*iOperator).first);

	    for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	      const size_t I1 // Index of Ith value
		= __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	      for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
		const size_t I2 // Index of Jth value
		  = __degreeOfFreedomSet(((*iOperator).second).j(), indices[m]);

		A(I1,I2) += coef*elementaryMatrix(l,m);
	      }
	    }
	  }
	}
	break;
    }
    case BaseMatrix::unAssembled: {
      UnAssembledMatrix& A = dynamic_cast<UnAssembledMatrix&>(__A);
      A.setDiscretization(this);
      break;
    }

    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
    }
    }
    ffout(2) << "done\n";
    t.stop();
    ffout(3) << "Assembling cost: " << t << '\n';
  }

  /** 
   *  Applies directly the operator discretization to the vector X.
   * 
   * @param X input vector
   * @param Z \f$ z=Ax \f$
   */
  void timesX(const BaseVector& X, BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);

    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z=0;

    ConformTransformation T0(*(__mesh.begin()));
    JacobianTransformation J(T0);
    generatesElementaryMatrix(__eSet,J);

    for(MeshType::const_iterator icell=__mesh.begin();
	icell != __mesh.end(); ++icell) {
      const ElementsGeometry& K = *icell;
      ConformTransformation T(K);

      size_t indices[FiniteElement::NumberOfDOF];
      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	indices[l] = __mesh.vertexNumber(K(l));
      }

      TinyVector<3> massCenter;
      T.value(0.5,0.5,0.5,massCenter);

      for(DiscretizedOperators<ElementaryMatrixType>
	    ::iterator iOperator = __discretizedOperators.begin();
	  iOperator != __discretizedOperators.end(); ++iOperator) {
	const real_t coef = ((*iOperator).second)(massCenter);

	const ElementaryMatrixType& elementaryMatrix = (*(*iOperator).first);

#warning can optimize this loops by precomputing (i and) j
	for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	  // Number of the degree of freedom
	  const size_t i = __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	  for (size_t m=0; m<FiniteElement::NumberOfDOF; m++) {
	    // Number of the degree of freedom
	    const size_t j = __degreeOfFreedomSet(((*iOperator).second).j(), indices[m]);
	    z[i] += coef*elementaryMatrix(l,m)*x[j];
	  }
	}
      }
    }
  }

  /** 
   * Computes diagonal of the operator
   * 
   * @param Z diagonal of the operator
   */
  void getDiagonal(BaseVector& Z) const
  {
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z=0;
    ConformTransformation T0(*(__mesh.begin()));
    JacobianTransformation J(T0);
    generatesElementaryMatrix(__eSet,J);

    for(MeshType::const_iterator icell=__mesh.begin();
	icell != __mesh.end(); ++icell) {
      const ElementsGeometry& K = *icell;
      ConformTransformation T(K);

      size_t indices[FiniteElement::NumberOfDOF];
      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	indices[l] = __mesh.vertexNumber(K(l));
      }

      TinyVector<3> massCenter;
      T.value(0.5,0.5,0.5,massCenter);

      for (size_t i=0; i<problem().numberOfUnknown(); ++i) {

	for(DiscretizedOperators<ElementaryMatrixType>
	      ::iterator iOperator = __discretizedOperators.begin();
	    iOperator != __discretizedOperators.end(); ++iOperator) {
	  const real_t coef = ((*iOperator).second)(massCenter);

	  const ElementaryMatrixType& elementaryMatrix = (*(*iOperator).first);
	  for (size_t l=0; l<FiniteElement::NumberOfDOF; l++) {
	    const size_t I = // Index of Ith value
	      __degreeOfFreedomSet(((*iOperator).second).i(), indices[l]);
	    z[I] += coef*elementaryMatrix(l,l);
	  }
	}
      }
    }
  }

  /** 
   * Second member assembling
   * 
   */
  void assembleSecondMember()
  {
    ffout(2) << "Assembling Second Member\n";
    //! The elementary vector
    ElementaryVectorType eVect;
    Vector<real_t>& b = (static_cast<Vector<real_t>&>(__b));
    b = 0;

    switch (problem().type()) {
    case Problem::pdeProblem: {
      const PDESystem& pdeSystem
	= static_cast<const PDESystem&>(problem());

      for(MeshType::const_iterator icell=__mesh.begin();
	    icell != __mesh.end(); ++icell) {
	const ElementsGeometry& K = *icell;
	eVect = 0;
	ConformTransformation T(K);
	JacobianTransformation J(T);
	TinyVector<FiniteElement::NumberOfDOF,int> index;
	TinyVector<FiniteElement::NumberOfDOF,TinyVector<3> > quadrature;

	for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	  quadrature[l] = T.quadratureVertex(l);
	  index[l] = __mesh.vertexNumber(K(l));
	}

	for (size_t i=0; i<pdeSystem.numberOfUnknown(); ++i) {
	  const UserFunction& F = pdeSystem.secondMember(i);

	  TinyVector<FiniteElement::NumberOfDOF> f;

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l)
	    f[l] = F(quadrature[l]);

	  generatesElementaryVector(eVect,J,f);

	  for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	    const size_t dof = __degreeOfFreedomSet(i,index[l]);
	    b[dof] += eVect[l]*J.jacobianDet();
	  }
	}
      }
      break;
    }
    case Problem::variationalProblem: {
      const VariationalProblem& variationalProblem
	=  dynamic_cast<const VariationalProblem&>(problem());

      for (VariationalProblem::linearOperatorConst_iterator i
	     = variationalProblem.beginLinearOperator();
	   i != variationalProblem.endLinearOperator(); ++i) {
	switch ((*(*i)).type()) {
	case VariationalLinearOperator::FV: {
	  const VariationalOperatorFV& fv
	    = dynamic_cast<const VariationalOperatorFV&>(*(*i));

	  const UserFunction& F = fv.f();
	  const size_t testFunctionNumber = fv.testFunctionNumber();

	  for(MeshType::const_iterator icell=__mesh.begin();
		icell != __mesh.end(); ++icell) {
	    const ElementsGeometry& K = *icell;
	    eVect = 0;
	    ConformTransformation T(K);
	    JacobianTransformation J(T);
	    TinyVector<FiniteElement::NumberOfDOF,int> index;
	    TinyVector<FiniteElement::NumberOfDOF,TinyVector<3> > quadrature;

	    for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	      quadrature[l] = T.quadratureVertex(l);
	      index[l] = __mesh.vertexNumber(K(l));
	    }

	    ElementaryVectorType f;

	    for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l)
	      f[l] = F(quadrature[l]);

	    generatesElementaryVector(eVect,J,f);

	    for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
	      const size_t dof = __degreeOfFreedomSet(testFunctionNumber,index[l]);
	      b[dof] += eVect[l]*J.jacobianDet();
	    }
	  }
	  break;
	}
	case VariationalLinearOperator::FgradGgradV: {
	  Vector<real_t> tmp(b.size());
	  tmp = 0;

	  const VariationalOperatorFgradGgradV& fv
	    = dynamic_cast<const VariationalOperatorFgradGgradV&>(*(*i));

	  const UserFunction& F = fv.f();
	  const UserFunctionLanguage& G = 
	    dynamic_cast<const UserFunctionLanguage&>(fv.g());

	  const size_t testFunctionNumber = fv.testFunctionNumber();

	    ConformTransformation T0(*(__mesh.begin()));
	    JacobianTransformation J(T0);

	    TinyMatrix<FiniteElement::NumberOfDOF,
	      FiniteElement::NumberOfDOF,
	      TinyVector<3> > eGradV;

	    // Filling the GradV vector
	    //! \warning this uses the fact that mesh is *cartesian*
	    for (size_t i=0; i<FiniteElement::NumberOfDOF; ++i) {
	      for (size_t j=0; j<FiniteElement::NumberOfDOF; ++j) {
		eGradV(i,j)[0] = FiniteElementType::instance().dxW(i,j)
		  * J.invJacobian(0,0);
		eGradV(i,j)[1] = FiniteElementType::instance().dyW(i,j)
		  * J.invJacobian(1,1);
		eGradV(i,j)[2] = FiniteElementType::instance().dzW(i,j)
		  * J.invJacobian(2,2);
	      }
	    }

	    for(MeshType::const_iterator icell=__mesh.begin();
		icell != __mesh.end(); ++icell) {
	      const ElementsGeometry& K = *icell;

	      TinyVector<FiniteElement::NumberOfDOF,int> index;
	      TinyVector<FiniteElement::NumberOfDOF,TinyVector<3> > quadrature;

	      ConformTransformation T(K);

	      TinyVector<3> massCenter;
	      T.value(0.5,0.5,0.5,massCenter);

	      const real_t fValue = F(massCenter);

	      TinyVector<FiniteElement::NumberOfDOF, TinyVector<3> > gradG;

	      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		quadrature[l] = T.quadratureVertex(l);
		index[l] = __mesh.vertexNumber(K(l));
		G.gradient(gradG[l], quadrature[l]);
	      }

	      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		const size_t dof
		  = __degreeOfFreedomSet(testFunctionNumber,index[l]);

		for (size_t m=0; m<FiniteElement::NumberOfDOF; ++m) {
		  tmp[dof] +=
		    eGradV(l,m)*gradG[m]*fValue*J.jacobianDet()
		    / (1.*FiniteElement::NumberOfDOF);
		}
	      }
	    }
#warning Awfull
	    switch((*const_cast<UserFunctionLanguage&>(G).functionExpression().value()).type()) {
	    case (FunctionExpression::fem): {
	      FunctionExpressionFEM& fe
		= dynamic_cast<FunctionExpressionFEM&>(*const_cast<UserFunctionLanguage&>(G).functionExpression().value());

	      const Mesh& m2 = (*(*fe.mesh()).mesh());
	      if (m2.type() != Mesh::cartesianHexahedraMesh) {
		fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
		std::exit(1);
	      }

	      const Structured3DMesh& M2
		= dynamic_cast<const Structured3DMesh&>(m2);

	      for(Structured3DMesh::const_iterator icell=M2.begin();
		  icell != M2.end(); ++icell) {
		const ElementsGeometry& K2 = *icell;

		TinyVector<FiniteElement::NumberOfDOF,int> index;
		TinyVector<FiniteElement::NumberOfDOF,TinyVector<3> > quadrature;

		ConformTransformation T2(K2);

		TinyVector<3> massCenter;
		T2.value(0.5,0.5,0.5,massCenter);

		const real_t fValue = F(massCenter);

		TinyVector<FiniteElement::NumberOfDOF, TinyVector<3> > gradG;

		for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		  quadrature[l] = T2.quadratureVertex(l);
		  G.gradient(gradG[l], quadrature[l]);
		}

		typedef std::map<size_t, const ElementsGeometry*> CellList;
		CellList cellList;
		for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		  Index I = __mesh.cellIndex(quadrature[l]);
		  if (I.isGood()) {
		    const ElementsGeometry& K
		      = __mesh.cell(I);
		    cellList[l]=&K;
		  }
		}
		for (CellList::iterator h = cellList.begin();
		     h != cellList.end(); ++h) {
		  const ElementsGeometry& K = *(h->second);
		  ConformTransformation T(K);
		  JacobianTransformation J(T);
		  const size_t m = h->first;

		  TinyVector<3> Xhat;
		  T.invertT(quadrature[m],Xhat);

		  for (size_t l = 0; l<FiniteElement::NumberOfDOF; ++l) {
		    index[l] = __mesh.vertexNumber(K(l));
		    TinyVector<3> gradV;

		    gradV[0] = FiniteElementType::instance().dxW(l,Xhat)
		      * J.invJacobian(0,0);
		    gradV[1] = FiniteElementType::instance().dyW(l,Xhat)
		      * J.invJacobian(1,1);
		    gradV[2] = FiniteElementType::instance().dzW(l,Xhat)
		      * J.invJacobian(2,2);

		    const size_t dof
		      = __degreeOfFreedomSet(testFunctionNumber,index[l]);

		    tmp[dof] +=
		      K2.volume()*gradG[m]*gradV*fValue
		      / (1.*FiniteElement::NumberOfDOF);
		  }
		}
	      }
	      break;
	    }
	    default: {
	      fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	      std::exit(1);
	    }
	    }

	    b += 0.5*tmp;
	    break;
	  }
	  case VariationalLinearOperator::FdxGV: {
	    const VariationalOperatorFdxGV& fv
	      = dynamic_cast<const VariationalOperatorFdxGV&>(*(*i));

	    const UserFunction& F = fv.f();
	    const UserFunction& G = fv.g();
	    const size_t testFunctionNumber = fv.testFunctionNumber();

	    Vector<real_t> gValues (__mesh.numberOfVertices());

	    for (size_t i=0; i<__mesh.numberOfVertices(); ++i) {
	      gValues[i] = G(__mesh.vertex(i));
	    }

	    ConformTransformation T0(*(__mesh.begin()));
	    JacobianTransformation J(T0);

	    ElementaryMatrixType edxUV = 0;
	    generatesElementaryMatrix(PDEOperator::firstorderop,
				      J, edxUV, fv.number());

	    for(MeshType::const_iterator icell=__mesh.begin();
		icell != __mesh.end(); ++icell) {
	      const ElementsGeometry& K = *icell;

	      TinyVector<FiniteElement::NumberOfDOF, int> index;
	      TinyVector<FiniteElement::NumberOfDOF, TinyVector<3> > quadrature;

	      ConformTransformation T(K);

	      TinyVector<3> massCenter;
	      T.value(0.5,0.5,0.5,massCenter);

	      const real_t fValue = F(massCenter);

	      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		quadrature[l] = T.quadratureVertex(l);
		index[l] = __mesh.vertexNumber(K(l));
	      }

	      for (size_t l=0; l<FiniteElement::NumberOfDOF; ++l) {
		const size_t dof
		  = __degreeOfFreedomSet(testFunctionNumber,index[l]);

		for (size_t m=0; m<FiniteElement::NumberOfDOF; ++m) {
		  b[dof] += edxUV(l,m)*gValues[index[m]]*fValue;
		}
	      }
	    }
	    break;
	  }
	  default: {
	    fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	    std::exit(1);
	  }
	  }
	}
	break;
      }
      default: {
	fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
  }

  /** 
   * Access function to the discretization mesh
   * 
   * @return the mesh
   */
  Mesh& mesh()
  {
    return (__mesh);
  }

  /** 
   * Read only access to the discretization mesh
   * 
   * @return the mesh
   */
  const Mesh& mesh() const
  {
    return (__mesh);
  }


public:

  /** 
   * Constructor of the discretization
   * 
   * @param p the problem
   * @param m the mesh used for discretization
   * @param a matrix storing discretization
   * @param bb vector that stores second member discretization
   * @param dof degrees of freedom set
   * 
   */
  FEMDiscretization(const Problem& p,
		    Structured3DMesh& m,
		    BaseMatrix& a,
		    BaseVector& bb,
		    const DegreeOfFreedomSet& dof)
    : Discretization(Discretization::FEM,p,a,bb),
      __mesh(m),
      __eSet(problem()),
      __discretizedOperators(__eSet,problem()),
      __degreeOfFreedomSet(dof)
  {
    ;
  }

  /** 
   * Virtual destructor
   * 
   */
  virtual ~FEMDiscretization()
  {
    ;
  }
};


#endif // FEM_DISCRETIZATION_HPP
