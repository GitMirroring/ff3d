//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2005 Jean-Baptiste Apoung Kamga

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

#ifndef BASE_DGM_DISCRETIZATION_HPP
#define BASE_DGM_DISCRETIZATION_HPP

#include <FiniteElementTraits.hpp>
#include <Discretization.hpp>

#include <DiscretizedOperators.hpp>
#include <DegreeOfFreedomSet.hpp>

#include <PDE.hpp>
#include <PDEProblem.hpp>
#include <MassOperator.hpp>
#include <FirstOrderOperator.hpp>
#include <DivMuGrad.hpp>
#include <SecondOrderOperator.hpp>

#include <VariationalProblem.hpp>

#include <VariationalOperatorFV.hpp>
#include <VariationalOperatorFdxGV.hpp>

#include <ConformTransformation.hpp>
#include <Connectivity.hpp>


/**
 * @file   BaseDGMDiscretization.hpp
 * @author Jean-Baptiste Apoung
 * @date   Fr Feb 11 18:30:00 2005
 * 
 * @brief  Discontinuous Finite element base class
 * 
 * This class is used to define finite element method standard tools
 * [elementary matrices generation...]. It main particularity is 
 * to generate the elmenatary matrix on particular element
 * .
 */
template <typename CellType>
struct Cellface{
 
  size_t numberOfVertices;

  Cellface();

  size_t size()const{return numberOfVertices;};
  size_t operator()(const size_t& facenum,const size_t& vertexnum)const{

    return face.at(facenum).at(vertexnum);
  }

  std::vector < std::vector<size_t> > face;
};

template <typename CellType>
Cellface<CellType>::Cellface(){
  face.resize(CellType::NumberOfFaces);
  for(size_t i=0;i<CellType::NumberOfFaces;i++)
    face[i].resize(CellType::BorderType::NumberOfVertices);
  if(CellType::NumberOfFaces==4){
    numberOfVertices=3;
    face[0][0] = 1;
    face[0][1] = 2;
    face[0][2] = 3;
    face[1][0] = 3;
    face[1][1] = 2;
    face[1][2] = 0;
    face[2][0] = 0;
    face[2][1] = 1;
    face[2][2] = 3;
    face[3][0] = 2;
    face[3][1] = 1;
    face[3][2] = 0;
  
  }else{
    numberOfVertices=4;
    face[0][0] = 4;
    face[0][1] = 7;
    face[0][2] = 3;
    face[0][3] = 0;
 
    face[1][0] = 1;
    face[1][1] = 2;
    face[1][2] = 6;
    face[1][3] = 5;
 
    face[2][0] = 4;
    face[2][1] = 5;
    face[2][2] = 1;
    face[2][3] = 0;
 
    face[3][0] = 3;
    face[3][1] = 2;
    face[3][2] = 6;
    face[3][3] = 7;
 
    face[4][0] = 0;
    face[4][1] = 1;
    face[4][2] = 2;
    face[4][3] = 3;
 
    face[5][0] = 7;
    face[5][1] = 6;
    face[5][2] = 5;
    face[5][3] = 4;
  }

}

template <typename GivenMeshType>
class BaseDGMDiscretization
  : public Discretization
{
protected:
  /// The type of mesh used for discretization
  typedef GivenMeshType MeshType;

  /// The geometry of finite elements
  typedef typename MeshType::CellType CellType;
 
  /// Border type of the element
  typedef typename CellType::BorderType BorderType;

  /// Finite element type
  typedef typename FiniteElementTraits<CellType>::Type FiniteElement;

   /// Elementary matrices type
  typedef typename FiniteElement::ElementaryMatrix ElementaryMatrixType;

  /// Elementary vector type
  typedef typename FiniteElement::ElementaryVector ElementaryVectorType;

  /// type of transformation from reference element
  typedef
  typename FiniteElementTraits<CellType>::Transformation
  ConformTransformation;

 typedef 
 typename FiniteElementTraits<BorderType>::Transformation 
 BorderTransformation;

  /// Associated jacobian
  typedef
  typename FiniteElementTraits<CellType>::JacobianTransformation  
  JacobianTransformation;

 
  /// Cell to cell connectivity
  typedef 
  typename Connectivity<MeshType>::CellToCellsType 
  CellToCellsConnectivity ;

  /// Mesh used to perform discretization
  MeshType& __mesh;

  /// The Connectivity
 const  Connectivity<MeshType>& __connectivity;

  /// Set of elementary matrices
  mutable ElementaryMatrixSet <ElementaryMatrixType> __eSet;

  /// Operators that are discretized
  mutable DiscretizedOperators<ElementaryMatrixType> __discretizedOperators;

  /// Set of degrees of freedom
  const DegreeOfFreedomDGMSet& __degreeOfFreedomDGMSet;

  public:

  /** 
   * Generates elementary vector
   * 
   * @param eVector the generated elementary vector
   * @param K the element
   * @param f the function to discretize
   * @param Index the global number of dof 
   * @param VariableNum the component number
   */
  void
  generatesElementaryVector(ElementaryVectorType& eVector,
			    const CellType& K,
			    const UserFunction& f,
			    TinyVector<CellType::NumberOfVertices,size_t >& Index,
			    const size_t VariableNum = 0) const
  {
    eVector = 0;
    ConformTransformation T(K);
    JacobianTransformation J(T);
    size_t numK =__mesh.cellNumber(K);
    size_t sizeI = __degreeOfFreedomDGMSet.numberOfDF(VariableNum,numK);
    for(size_t i=0;i<sizeI;i++) 
      {
	Index[i]  = __degreeOfFreedomDGMSet(VariableNum,i,numK);
      }

    FiniteElement DGFEM;
    for (unsigned q = 0; q<T.numberOfQuadratureVertices(); ++q)
	    {
	      
	      real_t weight = T.quadratureWeight(q);   
	      TinyVector< 3, real_t > v = T.quadratureVertex (q); 
	      TinyVector< 3, real_t > Xhat;
	      T.invertT (v,Xhat);
	      for(size_t i=0;i<sizeI;i++)
		eVector[i] += weight * DGFEM.W(i,Xhat) * f(v);
	    }
  }

 
  /** 
   * Generates an elementary matrix for a given operator in an
   * element. The row and column number can be specified when operator
   * is not scalar: \f$ \partial_{x_i}(w_l)\partial_{x_j}(w_k)\f$ for instance.
   * 
   * @param operatorType type of the operator
   * @param K the element
   * @param matelem generated elementary matrix
   * @param Index the global number of dof 
   * @param EquationNum the component number of the unknown
   * @param VariableNum the component number of the test function
   * @param l row number
   * @param m column number
   */
  void
  generatesElementaryMatrix(const PDEOperator& Operator,
			    const CellType& K,
			    ElementaryMatrixType& matelem,
			    TinyMatrix<CellType::NumberOfVertices,2,size_t >& Index,
			    const size_t EquationNum = 0,
			    const size_t VariableNum = 0,
			    const size_t l = 0, const size_t m = 0) const
  {
    matelem = 0;
    ConformTransformation T(K);
    JacobianTransformation J(T);
    size_t numK =__mesh.cellNumber(K);
    size_t sizeI = __degreeOfFreedomDGMSet.numberOfDF(VariableNum,numK);
    for(size_t i=0;i<sizeI;i++) 
      {
	Index(i,0)  = __degreeOfFreedomDGMSet(VariableNum,i,numK);
	Index(i,1)  = __degreeOfFreedomDGMSet(EquationNum,i,numK);
      }
    FiniteElement DGFEM;

    TinyVector<3> massCenter;
    T.value(FiniteElement::massCenter(), massCenter);
    
    switch(Operator.type()) {
    case PDEOperator::firstorderop: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }
    case PDEOperator::firstorderopTransposed: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
    }
    case PDEOperator::divmugrad: {
      const DivMuGrad& divmugrad = static_cast<const DivMuGrad&>(Operator);
      real_t coef = divmugrad.mu()(massCenter);
      FiniteElement::instance().integrateDWjDWi(matelem,0,0,J);
      FiniteElement::instance().integrateDWjDWi(matelem,1,1,J);
      FiniteElement::instance().integrateDWjDWi(matelem,2,2,J);
      matelem *= coef * J.jacobianDet();
      break;
    }
    case PDEOperator::secondorderop: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }
    case PDEOperator::massop: {
      const MassOperator& massop = static_cast<const MassOperator&>(Operator);
      real_t coef = massop.alpha()(massCenter);
      FiniteElement::instance().integrateWjWi(matelem,J);
      matelem *=coef *  J.jacobianDet();
      break;
    }
    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }
    }
  }


/////////////////////////////////////////////////////
 /** 
   * Generates an elementary matrix for a given operator in an
   * element. The row and column number can be specified when operator
   * is not scalar: \f$ \partial_{x_i}(w_l)\partial_{x_j}(w_k)\f$ for instance.
   * 
   * @param Operator  the PDE operator
   * @param K the element
   * @param FaceSide the side of the element
   * @param matelem generated elementary matrix
   * @param Index the global number of dof 
   * @param UnknowInside true if the unknown variable is inside the element
   * @param CoeffOnUnknow true if the coefficient is on the unknow 
   * @param IsJump true if we are evaluating the jump 
   * @param EquationNum the component number of the unknown
   * @param VariableNum the component number of the test function
   * @param l row number
   * @param m column number
   */
  bool
  generatesBorderElementaryMatrix(const PDEOperator& Operator,
				  const CellType& K,
				  const size_t& FaceSide, 
		    		  ElementaryMatrixType& matelem,
				  TinyMatrix<CellType::NumberOfVertices,2,size_t >& Index, 
				  const bool& UnknowInside,
				  const bool& CoeffOnUnknow,
				  const bool& IsJump,
				  const size_t EquationNum = 0,
				  const size_t VariableNum = 0,
				  const size_t l = 0, const size_t m = 0) const
  {
   
    bool evaluated;

    matelem = 0;

    switch(Operator.type()) {
            
    case PDEOperator::firstorderop: {
    
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
       break;
    }
    case PDEOperator::firstorderopTransposed: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }
      
    case PDEOperator::divmugrad: {
      const DivMuGrad& divmugrad = static_cast<const DivMuGrad&>(Operator);
      ConformTransformation T(K);
      JacobianTransformation J(T);
      size_t numK =__mesh.cellNumber(K);
      
      size_t sizeI = __degreeOfFreedomDGMSet.numberOfDF(VariableNum,numK);
      for(size_t i=0;i<sizeI;i++) Index(i,0) = __degreeOfFreedomDGMSet(VariableNum,i,numK);
      FiniteElement DGFEM;
      BorderType t;
      Cellface<CellType> face;
      
      if(t.type() == Cell::triangle3d){
	Triangle t0(K(face(FaceSide,0)),
		    K(face(FaceSide,1)),
		    K(face(FaceSide,2)));
	t=reinterpret_cast<BorderType&>(t0);
      }
      else if(t.type()== Cell::quadrangle3d){
	Quadrangle q0(K(face(FaceSide,0)),
		      K(face(FaceSide,1)),
		      K(face(FaceSide,2)),
		      K(face(FaceSide,3)));
	t=reinterpret_cast<BorderType&>(q0);
      }
      
      
      TinyVector< 3 > nl=t.Normal();
      
      const CellType* const pKext = __connectivity.cells(K)[FaceSide];
      if(pKext!=0){ nl/=2.;	}
      
      BorderTransformation Tb(t);
      
      if(UnknowInside == true)
	{
	  for(size_t i=0;i<sizeI;i++) Index(i,1) = Index(i,0);
	  for (unsigned q = 0; q<Tb.numberOfQuadratureVertices(); ++q)
	    {
	      
	      real_t weight = Tb.quadratureWeight(q);   
	      TinyVector< 3, real_t > v = Tb.quadratureVertex (q); 
	      TinyVector< 3, real_t > Xhat;
	      T.invertT (v,Xhat);
	      real_t coef = divmugrad.mu()(v);
	      if(CoeffOnUnknow == false )
		{
		  for(size_t i=0;i<sizeI;i++)
		    {
		      real_t dwidn = 0.;
		      for(size_t ind=0;ind<3;ind++)
			dwidn +=
			  nl[ind]*(
				   DGFEM.dxW(i,Xhat)*J.invJacobian(0,ind)
				   +DGFEM.dyW(i,Xhat)*J.invJacobian(1,ind)
				   +DGFEM.dzW(i,Xhat)*J.invJacobian(2,ind)
				   );
		      
		      for(size_t j=0;j<sizeI;j++) 
			matelem(i,j) += weight * coef * dwidn* DGFEM.W(j,Xhat);
		    } 
		}
	      else 
		{
		  assert(CoeffOnUnknow == true);
		  for(size_t i=0;i<sizeI;i++)
		    {
		      real_t dwidn = 0.;
		      for(size_t ind=0;ind<3;ind++)
			dwidn +=
			  nl[ind]*(
				   DGFEM.dxW(i,Xhat)*J.invJacobian(0,ind)
				   +DGFEM.dyW(i,Xhat)*J.invJacobian(1,ind)
				   +DGFEM.dzW(i,Xhat)*J.invJacobian(2,ind)
				   );
		      
		      for(size_t j=0;j<sizeI;j++) 
			matelem(j,i) += weight * coef * dwidn* DGFEM.W(j,Xhat);
		    }
		}
	    }
	}
	  
	  else if(UnknowInside == false)
	    {
	      if(pKext ==0);return false;
	      const CellType & Kext = *pKext;
	      size_t numKext = __mesh.cellNumber(Kext);
	      ConformTransformation Text(Kext);
	      JacobianTransformation Jext(Text);
	      size_t sizeJ = __degreeOfFreedomDGMSet.numberOfDF(EquationNum,numKext);
	      
	      for(size_t j = 0;j<sizeJ;j++) 
		Index(j,1) = __degreeOfFreedomDGMSet(EquationNum,j,numKext);
	      
	      for (unsigned q = 0; q<Tb.numberOfQuadratureVertices(); ++q)
		{
		  
		  real_t weight = Tb.quadratureWeight(q);   
		  TinyVector< 3, real_t > v = Tb.quadratureVertex (q); 
		  TinyVector< 3, real_t > Xhat;
		  T.invertT (v,Xhat);
		  TinyVector< 3, real_t > XXhat;
		  Text.invertT (v,XXhat);
		  
		  real_t coef = divmugrad.mu()(v);
		  if(CoeffOnUnknow == false )
		    {
		      for(size_t i=0;i<sizeI;i++)
			{
			  real_t dwidn = 0.;
			  for(size_t ind=0;ind<3;ind++)
			    dwidn +=
			      nl[ind]*(
				       DGFEM.dxW(i,Xhat)*J.invJacobian(0,ind)
				       +DGFEM.dyW(i,Xhat)*J.invJacobian(1,ind)
				       +DGFEM.dzW(i,Xhat)*J.invJacobian(2,ind)
				       );
			  
			  for(size_t j=0;j<sizeJ;j++) 
			    matelem(i,j) += weight * coef * dwidn* DGFEM.W(j,XXhat);
			} 
		    }
		  else 
		    {
		      assert(CoeffOnUnknow == true);
		      for(size_t j=0;j<sizeJ;j++)
			{
			  real_t dwjdn = 0.;
			  for(size_t ind=0;ind<3;ind++)
			    dwjdn +=
			      nl[ind]*(
 				       DGFEM.dxW(j,XXhat)*Jext.invJacobian(0,ind)
				       +DGFEM.dyW(j,XXhat)*Jext.invJacobian(1,ind)
				       +DGFEM.dzW(j,XXhat)*Jext.invJacobian(2,ind)
				       );
			  
			  for(size_t i=0;i<sizeI;i++) 
			    matelem(i,j) += weight * coef * DGFEM.W(i,Xhat)* dwjdn ; 
			}
		    }
		}
	      
	    }
	  evaluated = true;
	 
	  break;
    }

    case PDEOperator::secondorderop: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }

    case PDEOperator::massop: {
      const MassOperator& massop = static_cast<const MassOperator&>(Operator);
      ConformTransformation T(K);
      JacobianTransformation J(T);
      size_t numK =__mesh.cellNumber(K);
      
      size_t sizeI = __degreeOfFreedomDGMSet.numberOfDF(VariableNum,numK);
      for(size_t i=0;i<sizeI;i++) Index(i,0) = __degreeOfFreedomDGMSet(VariableNum,i,numK);
      FiniteElement DGFEM;
      BorderType t;
      Cellface<CellType> face;

	if(t.type() == Cell::triangle3d){
	  Triangle t0(K(face(FaceSide,0)),K(face(FaceSide,1)),K(face(FaceSide,2)));
	  t=reinterpret_cast<BorderType&>(t0);
	}
	else if(t.type()== Cell::quadrangle3d){
	  Quadrangle q0(K(face(FaceSide,0)),K(face(FaceSide,1)),K(face(FaceSide,2)),K(face(FaceSide,3)));
	  t=reinterpret_cast<BorderType&>(q0);
	}


	BorderTransformation Tb(t);
	real_t penal = 1.;
	if(IsJump == true){penal = 1./t.volume();}

	if(UnknowInside == true)
	  {
	    for(size_t i=0;i<sizeI;i++) Index(i,1) = Index(i,0);
	    for (unsigned q = 0; q<Tb.numberOfQuadratureVertices(); ++q)
	      {

		real_t weight = Tb.quadratureWeight(q);   
		TinyVector< 3, real_t > v = Tb.quadratureVertex (q); 
		TinyVector< 3, real_t > Xhat;
		T.invertT (v,Xhat);
                real_t coef = massop.alpha()(v);
		for(size_t i=0;i<sizeI;i++)
		  for(size_t j=0;j<sizeI;j++) 
		    matelem(i,j) += penal * weight*coef*DGFEM.W(i,Xhat)*DGFEM.W(j,Xhat);
		
	      }
	    evaluated = true;
	  }
	else if(UnknowInside == false)
	  {
	    if(__connectivity.cells(K)[FaceSide]== 0) return false;

	    const CellType & Kext = *__connectivity.cells(K)[FaceSide];
	    size_t numKext = __mesh.cellNumber(Kext);
	    ConformTransformation Text(Kext);
	    JacobianTransformation Jext(Text);
	    size_t sizeJ = __degreeOfFreedomDGMSet.numberOfDF(EquationNum,numKext);

	    for(size_t j = 0;j<sizeJ;j++) 
	      Index(j,1) = __degreeOfFreedomDGMSet(EquationNum,j,numKext);
	    for (unsigned q = 0; q<Tb.numberOfQuadratureVertices(); ++q)
	      {
		
		real_t weight = Tb.quadratureWeight(q);   
		TinyVector< 3, real_t > v = Tb.quadratureVertex (q); 

		TinyVector< 3, real_t > Xhat;
		T.invertT (v,Xhat);

		TinyVector< 3, real_t > XXhat;
		Text.invertT (v,XXhat);

                real_t coef = massop.alpha()(v);
		for(size_t i=0;i<sizeI;i++)
		  for(size_t j=0;j<sizeJ;j++)
 
		    matelem(i,j) += penal * weight*coef* DGFEM.W(i,Xhat)*DGFEM.W(j,XXhat);
	      }
	    evaluated = true;

	  }


      break;
    }
    default: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
      break;
    }
    }
  return evaluated;
  }


  /** 
   * Constructor of the discretization
   * 
   * @param p the problem
   * @param m the mesh used for discretization
   * @param a matrix storing discretization
   * @param bb vector that stores second member discretization
   * @param dof degrees of freedom set
   * @param co the connectivity
   * 
   */
  BaseDGMDiscretization(const Problem& p,
			MeshType& m,
			BaseMatrix& a,
			BaseVector& bb,
			const DegreeOfFreedomDGMSet& dof,
			const Connectivity<MeshType>& co )
    : Discretization(Discretization::DGM, p, a, bb),
      __mesh(m),
      __eSet(problem()),
      __discretizedOperators(__eSet,problem()),
      __degreeOfFreedomDGMSet(dof),
      __connectivity(co)
     
  {
    ;
  }

  /** 
   * virtual destructor
   * 
   */
  virtual ~BaseDGMDiscretization()
  {
    ;
  }
};



#endif // BASE_DGM_DISCRETIZATION_HPP
