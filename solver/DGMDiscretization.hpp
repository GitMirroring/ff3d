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

#ifndef DGM_DISCRETIZATION_HPP
#define DGM_DISCRETIZATION_HPP

#include <FiniteElementTraits.hpp>

#include <BaseDGMDiscretization.hpp>

#include <Mesh.hpp>
#include <Structured3DMesh.hpp>

#include <Timer.hpp>
#include <Q1FiniteElement.hpp>

#include <DoubleHashedMatrix.hpp>
#include <UnAssembledMatrix.hpp>

#include <ConformTransformation.hpp>
#include <Connectivity.hpp>


/**
 * @file   DGMDiscretization.hpp
 * @author Jean-Baptiste Apoung
 * @date   Fr Feb 28 12:30:00 2005
 * 
 * @brief **
 * .
 */



template <typename GivenMeshType>
class DGMDiscretization
  : public BaseDGMDiscretization<GivenMeshType>
{
private:
  /// The type of mesh used for discretization
  typedef GivenMeshType MeshType;

  /// The geometry of finite elements
  typedef typename MeshType::CellType CellType;

  /// The finite element
  typedef typename FiniteElementTraits<CellType>::Type FiniteElement;

  /// Elementary matrices type
  typedef typename FiniteElement::ElementaryMatrix ElementaryMatrixType;

  /// Elementary vector type
  typedef typename FiniteElement::ElementaryVector ElementaryVectorType;

  /// type of transformation from reference element
  typedef typename FiniteElementTraits<CellType>::Transformation ConformTransformation;

  /// Associated jacobian
  typedef typename FiniteElementTraits<CellType>::JacobianTransformation JacobianTransformation;

  std::auto_ptr<DivMuGrad> __divmugrad;
  std::auto_ptr<MassOperator> __massop;
  std::auto_ptr<UserFunction> __f;

public:

  void getDivMuGrad(const DivMuGrad& Operator)
  {
    __divmugrad.reset(new DivMuGrad(Operator));
  }
 void getMassOperator(const MassOperator& Operator)
  {
    __massop.reset(new MassOperator(Operator));
  }
  void getRHS(const UserFunction& f)
  {
    __f.reset(new UserFunction(f));
  }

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
  
    switch ((this->__A).type()) {
    case BaseMatrix::doubleHashedMatrix: {

      DoubleHashedMatrix& A = dynamic_cast<DoubleHashedMatrix&>(this->__A);


      const size_t NumberOfDLinEachElement=
	MeshType::CellType::NumberOfVertices;
      real_t NIPG= 10000.;

      for(typename MeshType::const_iterator icell(this->__mesh);
	  not(icell.end()); ++icell) {
	const CellType& K = *icell;


	TinyMatrix<NumberOfDLinEachElement,2,size_t> IJ;
	
	TinyMatrix<NumberOfDLinEachElement,NumberOfDLinEachElement,real_t > matelem;

	size_t NumberOfFaces = MeshType::CellType::NumberOfFaces;

	generatesElementaryMatrix(*__divmugrad,K,matelem,IJ);
	for(size_t i=0; i<IJ.NumberOfLines;i++)
	  {
	    for(size_t j=0;j<IJ.NumberOfLines;j++) 
	      A(IJ(i,0),IJ(j,1)) += matelem(i,j);
	  }

	for(size_t iface=0; iface<NumberOfFaces;++iface)
	  {
	    generatesBorderElementaryMatrix(*__divmugrad,K,iface,matelem,IJ,true,true,true);
	    for(size_t i=0;i<IJ.NumberOfLines;i++)
	      for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) -= matelem(i,j);
	    
	    generatesBorderElementaryMatrix(*__divmugrad,K,iface,matelem,IJ,true,false,true);
	    for(size_t i=0;i<IJ.NumberOfLines;i++)
	      for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) += matelem(i,j);
	    
	    generatesBorderElementaryMatrix(*__massop,K,iface,matelem,IJ,true,false,true);
	    for(size_t i=0;i<IJ.NumberOfLines;i++)
	      for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) += NIPG*matelem(i,j);
	    
	    if(generatesBorderElementaryMatrix(*__divmugrad,K,iface,matelem,IJ,false,true,true))
	      {
		for(size_t i=0;i<IJ.NumberOfLines;i++)
		  for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) -= matelem(i,j);
		
	      }
	    if(generatesBorderElementaryMatrix(*__divmugrad,K,iface,matelem,IJ,false,false,true))
	      {
		for(size_t i=0;i<IJ.NumberOfLines;i++)
		  for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) -= matelem(i,j);
		
	      }
	    
	    if(generatesBorderElementaryMatrix(*__massop,K,iface,matelem,IJ,false,false,true))
	      {
		for(size_t i=0;i<IJ.NumberOfLines;i++)
		  for(size_t j=0;j<IJ.NumberOfLines;j++)A(IJ(i,0),IJ(j,1)) -=NIPG* matelem(i,j);
		
	      }
	    
	  }

      }
      break;
    }
    case BaseMatrix::unAssembled: {
      fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	       << ':' << "Not implemented\n";
      std::exit(1);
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
    ;
  }

  /** 
   * Computes diagonal of the operator
   * 
   * @param Z diagonal of the operator
   */
  void getDiagonal(BaseVector& Z) const
  {
    ;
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
    Vector<real_t>& b = (static_cast<Vector<real_t>&>(this->__b));
    b = 0;

const size_t NumberOfDLinEachElement=
  MeshType::CellType::NumberOfVertices;
 TinyVector<NumberOfDLinEachElement> eVector;
 TinyVector<NumberOfDLinEachElement,size_t> J;
 for(typename MeshType::const_iterator icell(this->__mesh);
	  not(icell.end()); ++icell) {
	const CellType& K = *icell;
	eVector = 0;

	this->generatesElementaryVector(eVector,K,*__f,J);
	for(size_t i=0; i<J.size();i++)
	{
	  b[J[i]] +=  eVector[i]; 
	}
    }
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
  DGMDiscretization(const Problem& p,
		    MeshType& m,
		    BaseMatrix& a,
		    BaseVector& bb,
		    const DegreeOfFreedomDGMSet& dof,
		    const Connectivity<MeshType>& co )
    : BaseDGMDiscretization<MeshType>(p, m, a, bb, dof,co)
  {
    ;
  }

  /** 
   * Virtual destructor
   * 
   */
  ~DGMDiscretization()
  {
    ;
  }
};





#endif // DGM_DISCRETIZATION_HPP
