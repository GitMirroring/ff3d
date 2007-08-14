//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2007 Stéphane Del Pino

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

#ifndef SPECTRAL_DISCRETIZATION_HPP
#define SPECTRAL_DISCRETIZATION_HPP

#include <Problem.hpp>
#include <DegreeOfFreedomSet.hpp>

#include <SpectralMesh.hpp>

#include <SpectralFunction.hpp>
#include <ScalarFunctionBase.hpp>

#include <Interval.hpp>
#include <LegendreBasis.hpp>
#include <GaussLobatto.hpp>

#include <SpectralConformTransformation.hpp>

#include <Timer.hpp>

#include <DoubleHashedMatrix.hpp>
#include <UnAssembledMatrix.hpp>

#include <Discretization.hpp>
#include <ScalarDiscretizationTypeSpectral.hpp>

#include <PDE.hpp>
#include <PDEProblem.hpp>
#include <MassOperator.hpp>
#include <FirstOrderOperator.hpp>
#include <DivMuGrad.hpp>
#include <SecondOrderOperator.hpp>

#include <VariationalProblem.hpp>

#include <VariationalOperatorFV.hpp>
#include <VariationalOperatorFdxV.hpp>
#include <VariationalOperatorFdxGV.hpp>
#include <VariationalOperatorFgradGgradV.hpp>

#include <VariationalOperatorAlphaUV.hpp>
#include <VariationalOperatorMuGradUGradV.hpp>
#include <VariationalOperatorAlphaDxUDxV.hpp>
#include <VariationalOperatorNuUdxV.hpp>
#include <VariationalOperatorNuDxUV.hpp>

#include <Mesh.hpp>

#include <ErrorHandler.hpp>

template <ScalarDiscretizationTypeBase::Type typeOfDiscretization>
class SpectralDiscretization
  : public Discretization
{
private:
  // Set of degrees of freedom
  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  const SpectralMesh& __mesh;

  Vector<TinyVector<3,size_t> >  __dofShape;

  TinyVector<3, ConstReferenceCounting<Interval> > __interval;
  Vector<TinyVector<3, ConstReferenceCounting<Interval> > > __intervalU;
  Vector<TinyVector<3, ConstReferenceCounting<Interval> > > __intervalV;
  TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > __transform;
  Vector<TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > > __transformU;
  Vector<TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > >__transformV;
  TinyVector<3, ConstReferenceCounting<GaussLobatto> > __gaussLobatto;
  Vector<TinyVector<3, ConstReferenceCounting<LegendreBasis>  > > __basisU;
  Vector<TinyVector<3, ConstReferenceCounting<LegendreBasis>  > > __basisV;
  
  typedef Vector<Vector<Vector<real_t> > > TensorVector;
  
  void _getAu(const TensorVector& coef,
	      const real_t& detXU, const real_t& detYU, const real_t& detZU,
	      const real_t& detXV, const real_t& detYV, const real_t& detZV,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueU0,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueU1,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueU2,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueV0,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueV1,
	      const Vector<Vector<real_t> >& basisOrDerivativeValueV2,
	      const size_t& unknownNumber, const size_t& testFunctionNumber,
	      const Vector<real_t>& u,
	      Vector<real_t>& v) const
    
    
  {
   

    const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
      = __basisU[unknownNumber];
    
    const TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
      = __basisV[testFunctionNumber];
    
    Vector<Vector<Vector<real_t> >  > u_ijt(unknownBasis[0]->dimension());
    for (size_t i=0; i<unknownBasis[0]->dimension(); ++i) {
      u_ijt[i].resize(unknownBasis[1]->dimension());
      for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
	u_ijt[i][j].resize(__gaussLobatto[2]->numberOfPoints());
	u_ijt[i][j] = 0;
      }
    }
    // const TinyVector<3,size_t>& dofShapeU = __dofShape[unknownNumber];
 
    {
       size_t l=0;
      for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
	for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
	  for (size_t k=0; k< unknownBasis[2]->dimension(); ++k) {
	    //size_t l  = i*dofShapeU[1]*dofShapeU[2] + j*dofShapeU[2] + k;
	     const real_t& u_ijk = u[__degreeOfFreedomSet(unknownNumber,l)];
	    for (size_t t=0; t<__gaussLobatto[2]->numberOfPoints(); ++t) {
	      u_ijt[i][j][t] += u_ijk * basisOrDerivativeValueU2[t][k];
	    }
	    l++;
	  }
	}
      }
    }
    
    Vector<Vector<Vector<real_t> > >  u_ist(unknownBasis[0]->dimension());
    for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
      u_ist[i].resize(__gaussLobatto[1]->numberOfPoints());
      for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	u_ist[i][s].resize(__gaussLobatto[2]->numberOfPoints());
	u_ist[i][s] = 0;
    }
  }
  
  for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
    for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
      for (size_t t=0; t<__gaussLobatto[2]->numberOfPoints(); ++t) {
	const real_t& u_ijt_value = u_ijt[i][j][t];
	for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	  u_ist[i][s][t] += u_ijt_value*basisOrDerivativeValueU1[s][j];
	}
      }
    }
  }
  
  Vector<Vector<Vector<real_t> > > u_rst(__gaussLobatto[0]->numberOfPoints());
  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
    u_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
      u_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
      u_rst[r][s] = 0;
    }
  }
  
  for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
      for (size_t t=0; t<__gaussLobatto[2]->numberOfPoints(); ++t) {
	const real_t& u_ist_value = u_ist[i][s][t];
	for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	  u_rst[r][s][t] += u_ist_value*basisOrDerivativeValueU0[r][i];
	}
      }
    }
  }
      
  Vector<Vector<Vector<real_t> > > v_rsk(__gaussLobatto[0]->numberOfPoints());
  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
    v_rsk[r].resize( __gaussLobatto[1]->numberOfPoints());
    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
      v_rsk[r][s].resize(testBasis[2]->dimension());
	    v_rsk[r][s] = 0;
	  }
	}
            
  {
    for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
      for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
	  const real_t& wt = __gaussLobatto[2]->weight(t);
	  const real_t value_rst = coef[r][s][t]*u_rst[r][s][t]*(__transform[2]->determinant())*wt;
	  for (size_t k=0; k< testBasis[2]->dimension(); ++k) {
	    v_rsk[r][s][k] += value_rst * basisOrDerivativeValueV2[t][k];
	  }
	}
      }
    }
    
    Vector<Vector<Vector<real_t> > >  v_rjk(__gaussLobatto[0]->numberOfPoints());
    for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
      v_rjk[r].resize( testBasis[1]->dimension());
      for (size_t j=0; j< testBasis[1]->dimension(); ++j) {
	v_rjk[r][j].resize( testBasis[2]->dimension());
	v_rjk[r][j] = 0;
      }
    }
    
    {
      for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	  const real_t& ws = __gaussLobatto[1]->weight(s);
	  for (size_t k=0; k < testBasis[2]->dimension(); ++k) {
	    const real_t value_rsk = v_rsk[r][s][k]*(__transform[1]->determinant())*ws;
	    for (size_t j=0; j< testBasis[1]->dimension(); ++j) {
	      v_rjk[r][j][k] += value_rsk * basisOrDerivativeValueV1[s][j];
	    }
	  }
	}
      }
    }

    real_t detUV = detXU *  detYU *detZU *detXV *detYV *detZV;  
    
    {
      const TinyVector<3,size_t>& dofShape = __dofShape[testFunctionNumber];

      for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	const real_t& wr = __gaussLobatto[0]->weight(r);
	for (size_t j=0; j < testBasis[1]->dimension(); ++j) {
	  for (size_t k=0; k < testBasis[2]->dimension(); ++k) {
	    const real_t value_rjk = v_rjk[r][j][k]*(__transform[0]->determinant())*wr;
	    for (size_t i=0; i< testBasis[0]->dimension(); ++i) {

	      size_t dofNumber  = i*dofShape[1]*dofShape[2] + j*dofShape[2] + k;

	      v[__degreeOfFreedomSet(testFunctionNumber, dofNumber)] +=
		detUV * value_rjk * basisOrDerivativeValueV0[r][i];
	    }
	  }
	}
      }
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
    switch ((this->__A).type()) {
    case BaseMatrix::doubleHashedMatrix: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "Spectral Method cannot be used with assembled matrices",
			 ErrorHandler::unexpected);
    }
    case BaseMatrix::unAssembled: {
      UnAssembledMatrix& A = dynamic_cast<UnAssembledMatrix&>(this->__A);
      A.setDiscretization(this);
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "unexpected matrix type",
		       ErrorHandler::unexpected);
    }
    }
  }

  /** 
   *  Applies directly the operator discretization to the vector X.
   * 
   * @param U input vector
   * @param V \f$ v=Au \f$
   */
  void timesX(const BaseVector& U, BaseVector& V) const
  {
    const Vector<real_t>& u = dynamic_cast<const Vector<real_t>&>(U);

    Vector<real_t>& v = dynamic_cast<Vector<real_t>&>(V);
    v=0;
    
    const size_t& numberOfUnknown = this->problem().numberOfUnknown();
    
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseValuesU(numberOfUnknown);
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseDerivativeValuesU(numberOfUnknown);
    
    for (size_t unknownNumber =0; unknownNumber < numberOfUnknown; unknownNumber++){
      
      quadratureBaseValuesU[unknownNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseValuesU[unknownNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseValuesU[unknownNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
      quadratureBaseDerivativeValuesU[unknownNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseDerivativeValuesU[unknownNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseDerivativeValuesU[unknownNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
    }
    
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseValuesV(numberOfUnknown); 
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseDerivativeValuesV(numberOfUnknown); 
    
    for (size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; ++testFunctionNumber){
      
      quadratureBaseValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
      quadratureBaseDerivativeValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseDerivativeValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseDerivativeValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
    }
    
    
    
      for(size_t unknownNumber =0; unknownNumber < numberOfUnknown; ++unknownNumber){
	
	const	TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
	  = __basisU[unknownNumber];
	
	for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	  real_t xiU=(*__transformU[unknownNumber][0]).inverse((*__transform[0])((*__gaussLobatto[0])(i)));
	  	  
	  quadratureBaseValuesU[unknownNumber][0][i].resize(unknownBasis[0]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][0][i].resize(unknownBasis[0]->dimension());
	  unknownBasis[0]->getValues(xiU,quadratureBaseValuesU[unknownNumber][0][i]);
	  unknownBasis[0]->getDerivativeValues(xiU,quadratureBaseDerivativeValuesU[unknownNumber][0][i]);
	}
	
	for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	  
	  real_t yjU= (*__transformU[unknownNumber][1]).inverse((*__transform[1])((*__gaussLobatto[1])(j)));
	 
	  quadratureBaseValuesU[unknownNumber][1][j].resize(unknownBasis[1]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][1][j].resize(unknownBasis[1]->dimension());
	  
	  unknownBasis[1]->getValues(yjU,quadratureBaseValuesU[unknownNumber][1][j]);
	  unknownBasis[1]->getDerivativeValues(yjU,quadratureBaseDerivativeValuesU[unknownNumber][1][j]);
	}
	
	for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	  real_t zkU = (*__transformU[unknownNumber][2]).inverse((*__transform[2])((*__gaussLobatto[2])(k)));
	  
	 
	  
	  quadratureBaseValuesU[unknownNumber][2][k].resize(unknownBasis[2]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][2][k].resize(unknownBasis[2]->dimension());
	  
	  unknownBasis[2]->getValues(zkU,quadratureBaseValuesU[unknownNumber][2][k]);
	  unknownBasis[2]->getDerivativeValues(zkU,quadratureBaseDerivativeValuesU[unknownNumber][2][k]);
	  
	}
      }
            
      for(size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; ++ testFunctionNumber ){
	const TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
	  = __basisV[testFunctionNumber];
	
	for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {	
	  real_t xiV= (*__transformV[testFunctionNumber][0]).inverse((*__transform[0])((*__gaussLobatto[0])(i)));
	  
	  quadratureBaseValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	  testBasis[0]->getValues(xiV,quadratureBaseValuesV[testFunctionNumber][0][i]);
	  testBasis[0]->getDerivativeValues(xiV,quadratureBaseDerivativeValuesV[testFunctionNumber][0][i]);
	}
	
	for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	  real_t yjV = (*__transformV[testFunctionNumber][1]).inverse((*__transform[1])((*__gaussLobatto[1])(j)));
	  
	  quadratureBaseValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	  
	  testBasis[1]->getValues(yjV,quadratureBaseValuesV[testFunctionNumber][1][j]);
	  testBasis[1]->getDerivativeValues(yjV,quadratureBaseDerivativeValuesV[testFunctionNumber][1][j]);
	}
	
	for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	  real_t zkV =   (*__transformV[testFunctionNumber][2]).inverse((*__transform[2])((*__gaussLobatto[2])(k)));
	 
	  quadratureBaseValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	  testBasis[2]->getValues(zkV,quadratureBaseValuesV[testFunctionNumber][2][k]);
	  testBasis[2]->getDerivativeValues(zkV,quadratureBaseDerivativeValuesV[testFunctionNumber][2][k]);
	}
      }
	  
      // Transformations of the nodes 

      Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
      Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
      Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
      
      for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
	nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i)); 
      }
      
      for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
	nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i)); 
      }
      
      for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
	nodesZ[i] =(*__transform[2])((*__gaussLobatto[2])(i)); 
      }
      
      switch (this->problem().type()) {
      case Problem::pdeProblem: {
	const PDESystem& pdeSystem = dynamic_cast<const PDESystem&>(this->problem());
	
	throw ErrorHandler(__FILE__,__LINE__,
			   "not implemented yet!",
			   ErrorHandler::unexpected);
	break;
      }
      case Problem::variationalProblem: {
	const VariationalProblem& P
	  = dynamic_cast<const VariationalProblem&>(this->problem());
	
	for (VariationalProblem::bilinearOperatorConst_iterator
	       iOperator = P.beginBilinearOperator();
	     iOperator != P.endBilinearOperator(); ++iOperator) {
	  
	  switch ((**iOperator).type()) {	 
	  case VariationalBilinearOperator::alphaUV: {
	    const VariationalAlphaUVOperator& alphaUV
	      = dynamic_cast<const VariationalAlphaUVOperator&>(**iOperator);
	    
	    const ScalarFunctionBase& alpha = *alphaUV.alpha();
	    
	    
	    Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
	    for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	      alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	      for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
		alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
		alpha_rst[r][s] = 0;
	      }
	    }
	    
	    for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	      const real_t& x = nodesX[r];
	      for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
		const real_t& y = nodesY[s];
		for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		  const real_t& z = nodesZ[t];
		  alpha_rst[r][s][t] = alpha(x,y,z);
		}
	      }
	    }

	   //  Vector<real_t> u0(u);
// 	    u0=0;
// 	    u0[2]=1;
	    _getAu(alpha_rst,
		   1.,1.,1.,
		   1.,1.,1.,
		   quadratureBaseValuesU[alphaUV.unknownNumber()][0],
		   quadratureBaseValuesU[alphaUV.unknownNumber()][1],
		   quadratureBaseValuesU[alphaUV.unknownNumber()][2],
		   quadratureBaseValuesV[alphaUV.testFunctionNumber()][0],
		   quadratureBaseValuesV[alphaUV.testFunctionNumber()][1],
		   quadratureBaseValuesV[alphaUV.testFunctionNumber()][2],
		   alphaUV.unknownNumber(), alphaUV.testFunctionNumber(),
		   u,v);
	    
	    break;	 
	  }
	
	case VariationalBilinearOperator::muGradUGradV: {
	  const VariationalMuGradUGradVOperator& muGradUgradV
	    = dynamic_cast<const VariationalMuGradUGradVOperator&>(**iOperator);
	  const ScalarFunctionBase& mu = *muGradUgradV.mu();
	  

	  Vector<Vector<Vector<real_t> > > mu_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    mu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      mu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      mu_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		mu_rst[r][s][t] = mu(x,y,z);
	      }
	    }
	  }
	  _getAu(mu_rst,
		 __transformU[muGradUgradV.unknownNumber()][0]->inverseDeterminant(),1., 1.,
		 __transformV[muGradUgradV.testFunctionNumber()][0]->inverseDeterminant(),1., 1.,
		 quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][0],
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][1],
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][2],
		 quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][2],
		 muGradUgradV.unknownNumber(), muGradUgradV.testFunctionNumber(),
		 u,v);
	  
	  _getAu(mu_rst,
		 1.,__transformU[muGradUgradV.unknownNumber()][1]->inverseDeterminant(),1.,
		 1.,__transformV[muGradUgradV.unknownNumber()][1]->inverseDeterminant(),1.,
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][0],
		 quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][1],
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][2],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][0],
		 quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][2],
		 muGradUgradV.unknownNumber(), muGradUgradV.testFunctionNumber(),
		 u,v);
	  
	  _getAu(mu_rst,
		 1., 1.,__transformU[muGradUgradV.unknownNumber()][2]->inverseDeterminant(),
		 1., 1.,__transformV[muGradUgradV.testFunctionNumber()][2]->inverseDeterminant(),
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][0],
		 quadratureBaseValuesU[muGradUgradV.unknownNumber()][1],
		 quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][2],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][1],
		 quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][2],
		 muGradUgradV.unknownNumber(), muGradUgradV.testFunctionNumber(),
		 u,v);
	  break;
	}
	case VariationalBilinearOperator::alphaDxUDxV: {
	  const VariationalAlphaDxUDxVOperator& alphaDxUDxV
	    = dynamic_cast<const VariationalAlphaDxUDxVOperator&>(**iOperator);
	  const ScalarFunctionBase& alpha = *alphaDxUDxV.alpha();

	  Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      alpha_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		alpha_rst[r][s][t] = alpha(x,y,z);
	      }
	    }
	  }

	  // sets default determinant values
	  
	  TinyVector<3, real_t> detsU;
	  detsU[0] = 1.;
	  detsU[1] = 1.;
	  detsU[2] = 1.;

	  TinyVector<3, real_t> detsV;
	  detsV[0] = 1.;
	  detsV[1] = 1.;
	  detsV[2] = 1.;

	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
	  
	  // Set default legendre base quadrature values
	  
	  for (size_t i=0; i<3;++i) {
	    pQuadratureUValues[i] = &quadratureBaseValuesU[alphaDxUDxV.unknownNumber()][i];
	    pQuadratureVValues[i] = &quadratureBaseValuesV[alphaDxUDxV.testFunctionNumber()][i];
	  }

	  detsU[alphaDxUDxV.j()] *= __transformU[alphaDxUDxV.unknownNumber()][alphaDxUDxV.j()]->inverseDeterminant();
	  
	  detsV[alphaDxUDxV.i()] *= __transformV[alphaDxUDxV.testFunctionNumber()][alphaDxUDxV.i()]->inverseDeterminant();

	  pQuadratureUValues[alphaDxUDxV.j()] = &quadratureBaseDerivativeValuesU[alphaDxUDxV.unknownNumber()][alphaDxUDxV.j()];
	  
	  pQuadratureVValues[alphaDxUDxV.i()] = &quadratureBaseDerivativeValuesV[alphaDxUDxV.testFunctionNumber()][alphaDxUDxV.i()];
	  
	  _getAu(alpha_rst,
		 detsU[0],detsU[1], detsU[2],
		 detsV[0],detsV[1], detsV[2],
		 *pQuadratureUValues[0],*pQuadratureUValues[1],*pQuadratureUValues[2],
		 *pQuadratureVValues[0],*pQuadratureVValues[1],*pQuadratureVValues[2],
		 alphaDxUDxV.unknownNumber(), alphaDxUDxV.testFunctionNumber(),
		 u,v);
	  
	  break;
	}

	case VariationalBilinearOperator::nuUdxV: {
	  const VariationalNuUdxVOperator& nuUdxV
	    = dynamic_cast<const VariationalNuUdxVOperator&>(**iOperator);

	  const ScalarFunctionBase& nu = *nuUdxV.nu();

	  Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      nu_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		nu_rst[r][s][t] = nu(x,y,z);
	      }
	    }
	  }
	  // sets default determinant values
	  
	  TinyVector<3, real_t> detsV;
	  detsV[0] = 1.;
	  detsV[1] = 1.;
	  detsV[2] = 1.;
	  
	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
	  
	  for (size_t i=0; i<3;++i) {
	    
	    pQuadratureVValues[i] = &quadratureBaseValuesV[nuUdxV.testFunctionNumber()][i];
	  }
	  
	  detsV[nuUdxV.i()] *= __transformV[nuUdxV.testFunctionNumber()][nuUdxV.i()]->inverseDeterminant();

	  pQuadratureVValues[nuUdxV.i()] = &quadratureBaseDerivativeValuesV[nuUdxV.testFunctionNumber()][nuUdxV.i()];

	  _getAu(nu_rst,
		 1.,1.,1.,
		 detsV[0], detsV[1], detsV[2],
		 quadratureBaseValuesU[nuUdxV.unknownNumber()][0], 
		 quadratureBaseValuesU[nuUdxV.unknownNumber()][1], 
		 quadratureBaseValuesU[nuUdxV.unknownNumber()][2],
		 *pQuadratureVValues[0],
		 *pQuadratureVValues[1],
		 *pQuadratureVValues[2],
		 nuUdxV.unknownNumber(), nuUdxV.testFunctionNumber(),
		 u,v);
	  
	  break;
	}


	case VariationalBilinearOperator::nuDxUV: {
	  const VariationalNuDxUVOperator& nuDxUV
	    = dynamic_cast<const VariationalNuDxUVOperator&>(**iOperator);

	  const ScalarFunctionBase& nu = *nuDxUV.nu();

	  Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      nu_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		nu_rst[r][s][t] = nu(x,y,z);
	      }
	    }
	  }
	  // sets default determinant values
	  
	  TinyVector<3, real_t> detsU;
	  detsU[0] = 1.;
	  detsU[1] = 1.;
	  detsU[2] = 1.;

	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
	  
	  // Set default legendre base quadrature values
	  
	  for (size_t i=0; i<3;++i) {
	    pQuadratureUValues[i] = &quadratureBaseValuesU[nuDxUV.unknownNumber()][i];
	    
	  }

	 
	  detsU[nuDxUV.i()] *= __transformU[nuDxUV.unknownNumber()][nuDxUV.i()]->inverseDeterminant();

	  pQuadratureUValues[nuDxUV.i()] = &quadratureBaseDerivativeValuesU[nuDxUV.unknownNumber()][nuDxUV.i()];
	  

	  _getAu(nu_rst,
		 detsU[0], detsU[1], detsU[2],
		 1.,1.,1.,
		 *pQuadratureUValues[0],
		 *pQuadratureUValues[1],
		 *pQuadratureUValues[2],
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][0], 
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][1], 
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][2],
		 nuDxUV.unknownNumber(), nuDxUV.testFunctionNumber(),
		 u,v);
	 
	  break;
	}
	default: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "unexpected operator type",
			     ErrorHandler::unexpected);
	}
      }
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "unexpected problem type",
			 ErrorHandler::unexpected);
    }
    }
  }
    
  /** 
   *  Applies directly the operator discretization to the vector X.
   * 
   * @param X input vector
   * @param Z \f$ z=A^T x \f$
   */
  void transposedTimesX(const BaseVector& X, BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z=0;
    
 


const size_t& numberOfUnknown = this->problem().numberOfUnknown();
    
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseValuesU(numberOfUnknown);
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseDerivativeValuesU(numberOfUnknown);
    
    for (size_t unknownNumber =0; unknownNumber < numberOfUnknown; unknownNumber++){
      
      quadratureBaseValuesU[unknownNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseValuesU[unknownNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseValuesU[unknownNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
      quadratureBaseDerivativeValuesU[unknownNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseDerivativeValuesU[unknownNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseDerivativeValuesU[unknownNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
    }
 
      Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseValuesV(numberOfUnknown); 
      Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseDerivativeValuesV(numberOfUnknown); 
    
      for (size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; testFunctionNumber++){
	
	quadratureBaseValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
	quadratureBaseValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
	quadratureBaseValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
	
	quadratureBaseDerivativeValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
	quadratureBaseDerivativeValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
	quadratureBaseDerivativeValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
      }
      
     
      
      for(size_t unknownNumber =0; unknownNumber < numberOfUnknown; ++unknownNumber){
	
	const	TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
	  = __basisU[unknownNumber];
	
	for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	 real_t xiU= (*__transformU[unknownNumber][0]).inverse((*__transform[0])((*__gaussLobatto[0])(i)));
		  
	  quadratureBaseValuesU[unknownNumber][0][i].resize(unknownBasis[0]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][0][i].resize(unknownBasis[0]->dimension());
	  unknownBasis[0]->getValues(xiU,quadratureBaseValuesU[unknownNumber][0][i]);
	  unknownBasis[0]->getDerivativeValues(xiU,quadratureBaseDerivativeValuesU[unknownNumber][0][i]);
	}
       
	for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	  real_t yjU= (*__transformU[unknownNumber][1]).inverse((*__transform[1])((*__gaussLobatto[1])(j)));
	 	  
	  quadratureBaseValuesU[unknownNumber][1][j].resize(unknownBasis[1]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][1][j].resize(unknownBasis[1]->dimension());
	  
	  unknownBasis[1]->getValues(yjU,quadratureBaseValuesU[unknownNumber][1][j]);
	  unknownBasis[1]->getDerivativeValues(yjU,quadratureBaseDerivativeValuesU[unknownNumber][1][j]);
	}
	
	for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	  real_t zkU= (*__transformU[unknownNumber][2]).inverse((*__transform[2])((*__gaussLobatto[2])(k)));
	  
	  quadratureBaseValuesU[unknownNumber][2][k].resize(unknownBasis[2]->dimension());
	  quadratureBaseDerivativeValuesU[unknownNumber][2][k].resize(unknownBasis[2]->dimension());
	  
	  unknownBasis[2]->getValues(zkU,quadratureBaseValuesU[unknownNumber][2][k]);
	  unknownBasis[2]->getDerivativeValues(zkU,quadratureBaseDerivativeValuesU[unknownNumber][2][k]);
	  
	}
      }
      
      for(size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; ++testFunctionNumber){
	const	TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
	  = __basisV[testFunctionNumber];
	
	for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {	
	  real_t xiV=(*__transformV[testFunctionNumber][0]).inverse((*__transform[0])((*__gaussLobatto[0])(i)));
	  
	  quadratureBaseValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	  testBasis[0]->getValues(xiV,quadratureBaseValuesV[testFunctionNumber][0][i]);
	  testBasis[0]->getDerivativeValues(xiV,quadratureBaseDerivativeValuesV[testFunctionNumber][0][i]);
	}
      
	for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	  real_t yjV= (*__transformV[testFunctionNumber][1]).inverse((*__transform[1])((*__gaussLobatto[1])(j)));
		
	  quadratureBaseValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	  
	  testBasis[1]->getValues(yjV,quadratureBaseValuesV[testFunctionNumber][1][j]);
	  testBasis[1]->getDerivativeValues(yjV,quadratureBaseDerivativeValuesV[testFunctionNumber][1][j]);
	}
      
	for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	  
	  real_t zkV= (*__transformV[testFunctionNumber][2]).inverse((*__transform[2])((*__gaussLobatto[2])(k)));
	  
	  quadratureBaseValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	  quadratureBaseDerivativeValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	  testBasis[2]->getValues(zkV,quadratureBaseValuesV[testFunctionNumber][2][k]);
	  testBasis[2]->getDerivativeValues(zkV,quadratureBaseDerivativeValuesV[testFunctionNumber][2][k]);
	}
      }
	  
      // Transformations of the nodes 

      Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
      Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
      Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
  
      for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
	nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i));
      }
      
	  for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
	    nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i));
	  }
          
	  for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
	    nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
	  }
	  
	  switch (this->problem().type()) {
	  case Problem::pdeProblem: {
	    const PDESystem& pdeSystem = dynamic_cast<const PDESystem&>(this->problem());
	    
	    throw ErrorHandler(__FILE__,__LINE__,
			       "not implemented yet!",
			       ErrorHandler::unexpected);
	    break;
	  }
	  case Problem::variationalProblem: {
	    const VariationalProblem& P
	      = dynamic_cast<const VariationalProblem&>(this->problem());
	    
	    for (VariationalProblem::bilinearOperatorConst_iterator
		   iOperator = P.beginBilinearOperator();
		 iOperator != P.endBilinearOperator(); ++iOperator) {
	      
	      switch ((**iOperator).type()) {	 
	      case VariationalBilinearOperator::alphaUV: {
		const VariationalAlphaUVOperator& alphaUV
		  = dynamic_cast<const VariationalAlphaUVOperator&>(**iOperator);
		
		const ScalarFunctionBase& alpha = *alphaUV.alpha();
		
		Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
		for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
		  alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
		  for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
		    alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
		    alpha_rst[r][s] = 0;
		  }
		}
		
		for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
		  const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		alpha_rst[r][s][t] = alpha(x,y,z);
	      }
	    }
	  }
		_getAu(alpha_rst,
		       1.,1.,1.,
		       1.,1.,1.,
		       quadratureBaseValuesV[alphaUV.testFunctionNumber()][0],
		       quadratureBaseValuesV[alphaUV.testFunctionNumber()][1],
		       quadratureBaseValuesV[alphaUV.testFunctionNumber()][2],
		       quadratureBaseValuesU[alphaUV.unknownNumber()][0],
		       quadratureBaseValuesU[alphaUV.unknownNumber()][1],
		       quadratureBaseValuesU[alphaUV.unknownNumber()][2],
		       alphaUV.testFunctionNumber(), alphaUV.unknownNumber(),
		       x,z);
		break;
	}
	
	      case VariationalBilinearOperator::muGradUGradV: {
		const VariationalMuGradUGradVOperator& muGradUgradV
		  = dynamic_cast<const VariationalMuGradUGradVOperator&>(**iOperator);
		const ScalarFunctionBase& mu = *muGradUgradV.mu();
		
		Vector<Vector<Vector<real_t> > > mu_rst(__gaussLobatto[0]->numberOfPoints());
		for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
		  mu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
		  for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
		    mu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
		    mu_rst[r][s] = 0;
		  }
		}

		for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
		  const real_t& x = nodesX[r];
		  for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
		    const real_t& y = nodesY[s];
		    for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		      const real_t& z = nodesZ[t];
		      mu_rst[r][s][t] = mu(x,y,z);
		    }
		  }
		}
		_getAu(mu_rst,
		       __transformV[muGradUgradV.testFunctionNumber()][0]->inverseDeterminant(),1.,1.,
		       __transformU[muGradUgradV.unknownNumber()][1]->inverseDeterminant(),1.,1.,
		       quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][0],
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][1],
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][2],
		       quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][0],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][1],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][2],
		       muGradUgradV.testFunctionNumber(), muGradUgradV.unknownNumber(),
		       x,z);
		
		_getAu(mu_rst,
		       1.,__transformV[muGradUgradV.testFunctionNumber()][1]->inverseDeterminant(),1.,
		       1.,__transformU[muGradUgradV.unknownNumber()][1]->inverseDeterminant(),1.,
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][0],
		       quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][1],
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][2],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][0],
		       quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][1],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][2],
		       muGradUgradV.testFunctionNumber(), muGradUgradV.unknownNumber(),
		       x,z);
		
		_getAu(mu_rst,
		       1., 1., __transformV[muGradUgradV.testFunctionNumber()][0]->inverseDeterminant(),
		       1., 1., __transformU[muGradUgradV.unknownNumber()][1]->inverseDeterminant(),
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][0],
		       quadratureBaseValuesV[muGradUgradV.testFunctionNumber()][1],
		       quadratureBaseDerivativeValuesV[muGradUgradV.testFunctionNumber()][2],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][0],
		       quadratureBaseValuesU[muGradUgradV.unknownNumber()][1],
		       quadratureBaseDerivativeValuesU[muGradUgradV.unknownNumber()][2],
		       muGradUgradV.testFunctionNumber(), muGradUgradV.unknownNumber(),
		       x,z);
		break;
	      }
	case VariationalBilinearOperator::alphaDxUDxV: {
	  const VariationalAlphaDxUDxVOperator& alphaDxUDxV
	    = dynamic_cast<const VariationalAlphaDxUDxVOperator&>(**iOperator);
	  const ScalarFunctionBase& alpha = *alphaDxUDxV.alpha();
	  
	  Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      alpha_rst[r][s] = 0;
	    }
	  }
	  
	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		alpha_rst[r][s][t] = alpha(x,y,z);
	      }
	    }
	  }
	  
	  // sets default determinant values
	  TinyVector<3, real_t> detsU;
	  detsU[0] = 1.;
	  detsU[1] = 1.;
	  detsU[2] = 1.;

	  TinyVector<3, real_t> detsV;
	  detsV[0] = 1.;
	  detsV[1] = 1.;
	  detsV[2] = 1.;
	  
	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
	  
	  // Set default legendre base quadrature values
	  for (size_t i=0; i<3;++i) {
	    pQuadratureUValues[i] = &quadratureBaseValuesU[alphaDxUDxV.unknownNumber()][i];
	    pQuadratureVValues[i] = &quadratureBaseValuesV[alphaDxUDxV.testFunctionNumber()][i];
	  }

	  detsU[alphaDxUDxV.j()] *= __transformU[alphaDxUDxV.unknownNumber()][alphaDxUDxV.j()]->inverseDeterminant();
	  
	  detsV[alphaDxUDxV.i()] *= __transformV[alphaDxUDxV.testFunctionNumber()][alphaDxUDxV.i()]->inverseDeterminant();

	  pQuadratureUValues[alphaDxUDxV.j()] = &quadratureBaseDerivativeValuesU[alphaDxUDxV.unknownNumber()][alphaDxUDxV.j()];
	  
	  pQuadratureVValues[alphaDxUDxV.i()] = &quadratureBaseDerivativeValuesV[alphaDxUDxV.testFunctionNumber()][alphaDxUDxV.i()];
	  
	  _getAu(alpha_rst,
		 detsV[0], detsV[1], detsV[2],
		 detsU[0], detsU[1], detsU[2],
		 *pQuadratureUValues[0],*pQuadratureUValues[1],*pQuadratureUValues[2],
		 *pQuadratureVValues[0],*pQuadratureVValues[1],*pQuadratureVValues[2],
		 alphaDxUDxV.testFunctionNumber(), alphaDxUDxV.unknownNumber(),
		 x,z);
	  break;
	}

	case VariationalBilinearOperator::nuUdxV: {
	  const VariationalNuUdxVOperator& nuUdxV
	    = dynamic_cast<const VariationalNuUdxVOperator&>(**iOperator);
	  
	  const ScalarFunctionBase& nu = *nuUdxV.nu();

	  Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      nu_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		nu_rst[r][s][t] = nu(x,y,z);
	      }
	    }
	  }
		  
	  TinyVector<3, real_t> detsV;
	  detsV[0] = 1.;
	  detsV[1] = 1.;
	  detsV[2] = 1.;

	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
	  	  
	  for (size_t i=0; i<3;++i) {
	  
	    pQuadratureVValues[i] = &quadratureBaseValuesV[nuUdxV.testFunctionNumber()][i];
	  }

	  detsV[nuUdxV.i()] *= __transformV[nuUdxV.testFunctionNumber()][nuUdxV.i()]->inverseDeterminant();
	  pQuadratureVValues[nuUdxV.i()] = &quadratureBaseDerivativeValuesV[nuUdxV.testFunctionNumber()][nuUdxV.i()];
	  
	  _getAu(nu_rst,
		 detsV[0], detsV[1], detsV[2],
		 1.,1.,1.,
		 *pQuadratureVValues[0],
		 *pQuadratureVValues[1], 
		 *pQuadratureVValues[2],
		 quadratureBaseValuesU[ nuUdxV.unknownNumber()][0],
		 quadratureBaseValuesU[ nuUdxV.unknownNumber()][1],
		 quadratureBaseValuesU[ nuUdxV.unknownNumber()][2],
		 nuUdxV.testFunctionNumber(), nuUdxV.unknownNumber(),
		 x,z);
	  break;
	}
	      case VariationalBilinearOperator::nuDxUV: {
		const VariationalNuDxUVOperator& nuDxUV
		  = dynamic_cast<const VariationalNuDxUVOperator&>(**iOperator);
		
		const ScalarFunctionBase& nu = *nuDxUV.nu();
		
		Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      nu_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		nu_rst[r][s][t] = nu(x,y,z);
	      }
	    }
	  }
	  // sets default determinant values
	  
	  TinyVector<3, real_t> detsU;
	  detsU[0] = 1.;
	  detsU[1] = 1.;
	  detsU[2] = 1.;

	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
	  
	  
	  
	  for (size_t i=0; i<3;++i) {
	    pQuadratureUValues[i] = &quadratureBaseValuesU[nuDxUV.unknownNumber()][i];
	    
	  }
	  
	  detsU[nuDxUV.i()] *= __transformU[nuDxUV.unknownNumber()][nuDxUV.i()]->inverseDeterminant();
	  
	  pQuadratureUValues[nuDxUV.i()] = &quadratureBaseDerivativeValuesU[nuDxUV.unknownNumber()][nuDxUV.i()];
	  
	  _getAu(nu_rst,
		 detsU[0], detsU[1], detsU[2],
		 1.,1.,1.,
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][0], 
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][1], 
		 quadratureBaseValuesV[nuDxUV.testFunctionNumber()][2],
		 *pQuadratureUValues[0],
		 *pQuadratureUValues[1],
		 *pQuadratureUValues[2],
		 nuDxUV.testFunctionNumber(),nuDxUV.unknownNumber(),
		 x,z);
	  break;
	}
	      default: {
		throw ErrorHandler(__FILE__,__LINE__,
				   "unexpected operator type",
				   ErrorHandler::unexpected);
	      }
	      }
	    }
	    break;
	  }
	  default: {
	    throw ErrorHandler(__FILE__,__LINE__,
			       "unexpected problem type",
			       ErrorHandler::unexpected);
	  }
	  }
  }
  
  
  /** 
   * Computes diagonal of the operator
   * 
   * @param Z diagonal of the operator
   */

 //  void _getD(const TensorVector& coef,
// 	     const real_t& detXU, const real_t& detYU, const real_t& detZU,
// 	     const real_t& detXV, const real_t& detYV, const real_t& detZV,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueU0,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueU1,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueU2,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueV0,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueV1,
// 	     const Vector<Vector<real_t> >& basisOrDerivativeValueV2,
// 	     const size_t& unknownNumber,
// 	     Vector<real_t>& v) const
//   {
    
//     Vector<real_t> diagX(__gaussLobatto[0]->numberOfPoints());
//     Vector<real_t> diagY(__gaussLobatto[1]->numberOfPoints());
//     Vector<real_t> diagZ(__gaussLobatto[2]->numberOfPoints());
    
//     diagX=0;
//     diagY=0;
//     diagZ=0;
    
//     for (size_t i=0; i < __basis[0]->dimension(); ++i){
//       for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	const real_t& wr = __gaussLobatto[0]->weight(r);
// 	diagX[i] += basisOrDerivativeValueU0[r][i]* basisOrDerivativeValueV0[r][i]* wr;
//       }
//     }
    
//     for (size_t j=0; j < __basis[1]->dimension(); ++j){
//       for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	const real_t& ws = __gaussLobatto[1]->weight(s);
// 	diagY[j] += basisOrDerivativeValueU1[s][j]* basisOrDerivativeValueV1[s][j]* ws;
//       }
//     }
    
//     for (size_t k=0; k < __basis[2]->dimension(); ++k){
//       for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 	const real_t& wt = __gaussLobatto[2]->weight(t);
// 	diagZ[k] += basisOrDerivativeValueU2[t][k]* basisOrDerivativeValueV2[t][k]* wt;
//       }
//     }
    
//     for (size_t i=0; i < __basis[0]->dimension(); ++i){
//       const real_t  diag1= diagX[i]*__transform[0]->inverseDeterminant()* 
// 	__transform[1]->inverseDeterminant()* __transform[2]->inverseDeterminant() ;
//       for (size_t j=0; j < __basis[1]->dimension(); ++j){
// 	const real_t diag2 = diag1 *diagY[j];
// 	for (size_t k=0; k < __basis[2]->dimension(); ++k){
//   	  v[__degreeOfFreedomSet(unknownNumber, __mesh.dofNumber(i,j,k))]
// 	    += diag2*diagZ[k];
// 	}
//       }
//     }
//   }  

  void getDiagonal(BaseVector& Z) const
  {
  }
//     Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
//     z=0;
    
//     TinyVector<3,Vector<Vector<real_t> > > quadratureBaseValues;
//     quadratureBaseValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
//     quadratureBaseValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
//     quadratureBaseValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
    
//     TinyVector<3,Vector<Vector<real_t> > > quadratureBaseDerivativeValues;
//     quadratureBaseDerivativeValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
//     quadratureBaseDerivativeValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
//     quadratureBaseDerivativeValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
    
//     for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
//       real_t xi= (*__gaussLobatto[0])(i);
//       quadratureBaseValues[0][i].resize((*__basis[0]).dimension());
//       quadratureBaseDerivativeValues[0][i].resize((*__basis[0]).dimension());
	  
//       (*__basis[0]).getValues(xi,quadratureBaseValues[0][i]);
//       (*__basis[0]).getDerivativeValues(xi,quadratureBaseDerivativeValues[0][i]);
//     }
	
//     for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
//       real_t yj= (*__gaussLobatto[1])(j);
//       quadratureBaseValues[1][j].resize((*__basis[1]).dimension());
//       quadratureBaseDerivativeValues[1][j].resize((*__basis[1]).dimension());
//       (*__basis[1]).getValues(yj,quadratureBaseValues[1][j]);
//       (*__basis[1]).getDerivativeValues(yj,quadratureBaseDerivativeValues[1][j]);
//     }
    
//     for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
//       real_t zk= (*__gaussLobatto[2])(k);
//       quadratureBaseValues[2][k].resize((*__basis[2]).dimension());
//       quadratureBaseDerivativeValues[2][k].resize((*__basis[2]).dimension());
//       (*__basis[2]).getValues(zk,quadratureBaseValues[2][k]);
//       (*__basis[2]).getDerivativeValues(zk,quadratureBaseDerivativeValues[2][k]);
//     }
    
//     Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
//     for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
//       nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i));
//     }
//     Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
//     for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
//       nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i));
//     }
//     Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
//     for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
//       nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
//     }
    
//     switch (this->problem().type()) {
//     case Problem::pdeProblem: {
//       const PDESystem& pdeSystem = dynamic_cast<const PDESystem&>(this->problem());
      
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "not implemented yet!",
// 			 ErrorHandler::unexpected);
//       break;
//     }
//     case Problem::variationalProblem: {
//       const VariationalProblem& P
// 	= dynamic_cast<const VariationalProblem&>(this->problem());
      
//       for (VariationalProblem::bilinearOperatorConst_iterator
// 	     iOperator = P.beginBilinearOperator();
// 	   iOperator != P.endBilinearOperator(); ++iOperator) {
	
// 	switch ((**iOperator).type()) {	 
// 	case VariationalBilinearOperator::alphaUV: {
// 	  const VariationalAlphaUVOperator& alphaUV
// 	    = dynamic_cast<const VariationalAlphaUVOperator&>(**iOperator);
	  
// 	  const ScalarFunctionBase& alpha = *alphaUV.alpha();
	  
// 	  Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
// 	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
// 	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
// 	      alpha_rst[r][s] = 0;
// 	    }
// 	  }
	  
// 	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    const real_t& x = nodesX[r];
// 	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      const real_t& y = nodesY[s];
// 	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 		const real_t& z = nodesZ[t];
// 		alpha_rst[r][s][t] = alpha(x,y,z);
// 	      }
// 	    }
// 	  }
// 	  _getD(alpha_rst,
// 		1./__transform[0]->inverseDeterminant(),
// 		1./__transform[1]->inverseDeterminant(),
// 		1./__transform[2]->inverseDeterminant(),
// 		quadratureBaseValues[0],quadratureBaseValues[1],quadratureBaseValues[2],
// 		quadratureBaseValues[0],quadratureBaseValues[1],quadratureBaseValues[2],
// 		alphaUV.unknownNumber(),
// 		z);
// 	  break;
// 	}
	
// 	case VariationalBilinearOperator::muGradUGradV: {
// 	  const VariationalMuGradUGradVOperator& muGradUgradV
// 	    = dynamic_cast<const VariationalMuGradUGradVOperator&>(**iOperator);
// 	  const ScalarFunctionBase& mu = *muGradUgradV.mu();
	  
// 	  Vector<Vector<Vector<real_t> > > mu_rst(__gaussLobatto[0]->numberOfPoints());
// 	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    mu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
// 	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      mu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
// 	      mu_rst[r][s] = 0;
// 	    }
// 	  }
	  
// 	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    const real_t& x = nodesX[r];
// 	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      const real_t& y = nodesY[s];
// 	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 		const real_t& z = nodesZ[t];
// 		mu_rst[r][s][t] = mu(x,y,z);
// 	      }
// 	    }
// 	  }
// 	  _getD(mu_rst,
// 		 __transform[0]->inverseDeterminant(),
// 		1./__transform[1]->inverseDeterminant(),
// 		1./__transform[2]->inverseDeterminant(),
// 		quadratureBaseDerivativeValues[0],quadratureBaseValues[1],quadratureBaseValues[2],
// 		quadratureBaseDerivativeValues[0],quadratureBaseValues[1],quadratureBaseValues[2],
// 		muGradUgradV.unknownNumber(),
// 		z);
	  
// 	  _getD(mu_rst,
// 		1./__transform[0]->inverseDeterminant(),
// 		__transform[1]->inverseDeterminant(),
// 		1./__transform[2]->inverseDeterminant(),
// 		quadratureBaseValues[0],quadratureBaseDerivativeValues[1],quadratureBaseValues[2],
// 		quadratureBaseValues[0],quadratureBaseDerivativeValues[1],quadratureBaseValues[2],
// 		muGradUgradV.unknownNumber(),
// 		z);
	  
// 	  _getD(mu_rst,
// 		1./__transform[0]->inverseDeterminant(),
// 		1./__transform[1]->inverseDeterminant(),
// 		__transform[2]->inverseDeterminant(),
// 		quadratureBaseValues[0],quadratureBaseValues[1],quadratureBaseDerivativeValues[2],
// 		quadratureBaseValues[0],quadratureBaseValues[1],quadratureBaseDerivativeValues[2],
// 		muGradUgradV.unknownNumber(),
// 		z);
// 	  break;
// 	}
// 	case VariationalBilinearOperator::alphaDxUDxV: {
// 	  const VariationalAlphaDxUDxVOperator& alphaDxUDxV
// 	    = dynamic_cast<const VariationalAlphaDxUDxVOperator&>(**iOperator);
// 	  const ScalarFunctionBase& alpha = *alphaDxUDxV.alpha();
	  
// 	  Vector<Vector<Vector<real_t> > > alpha_rst(__gaussLobatto[0]->numberOfPoints());
// 	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    alpha_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
// 	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      alpha_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
// 	      alpha_rst[r][s] = 0;
// 	    }
// 	  }
	  
// 	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    const real_t& x = nodesX[r];
// 	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      const real_t& y = nodesY[s];
// 	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 		const real_t& z = nodesZ[t];
// 		alpha_rst[r][s][t] = alpha(x,y,z);
// 	      }
// 	    }
// 	  }
	  
// 	  // sets default determinant values
// 	  TinyVector<3, real_t> dets;
// 	  dets[0] = 1./ __transform[0]->inverseDeterminant();
// 	  dets[1] = 1./ __transform[1]->inverseDeterminant();
// 	  dets[2] = 1./ __transform[2]->inverseDeterminant();
	  
// 	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
// 	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
// 	  // Set default legendre base quadrature values
// 	  for (size_t i=0; i<3;++i) {
// 	    pQuadratureUValues[i] = &quadratureBaseValues[i];
// 	    pQuadratureVValues[i] = &quadratureBaseValues[i];
// 	  }
	  
// 	  dets[alphaDxUDxV.j()] *= __transform[alphaDxUDxV.j()]->inverseDeterminant();
// 	  dets[alphaDxUDxV.i()] *= __transform[alphaDxUDxV.i()]->inverseDeterminant();
	  
// 	  pQuadratureUValues[alphaDxUDxV.j()] = &quadratureBaseDerivativeValues[alphaDxUDxV.j()];
// 	  pQuadratureVValues[alphaDxUDxV.i()] = &quadratureBaseDerivativeValues[alphaDxUDxV.i()];
	  
// 	  _getD(alpha_rst,
// 		 dets[0], dets[1], dets[2],
// 		 *pQuadratureUValues[0],*pQuadratureUValues[1],*pQuadratureUValues[2],
// 		 *pQuadratureVValues[0],*pQuadratureVValues[1],*pQuadratureVValues[2],
// 		 alphaDxUDxV.unknownNumber(),
// 		 z);
// 	  break;
// 	}

// 	case VariationalBilinearOperator::nuUdxV: {
// 	  const VariationalNuUdxVOperator& nuUdxV
// 	    = dynamic_cast<const VariationalNuUdxVOperator&>(**iOperator);
	  
// 	  const ScalarFunctionBase& nu = *nuUdxV.nu();
	  
// 	  Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
// 	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
// 	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
// 	      nu_rst[r][s] = 0;
// 	    }
// 	  }
	  
// 	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    const real_t& x = nodesX[r];
// 	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      const real_t& y = nodesY[s];
// 	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 		const real_t& z = nodesZ[t];
// 		nu_rst[r][s][t] = nu(x,y,z);
// 	      }
// 	    }
// 	  }
	  
// 	  TinyVector<3, real_t> dets;
// 	  dets[0] = 1./ __transform[0]->inverseDeterminant();
// 	  dets[1] = 1./ __transform[1]->inverseDeterminant();
// 	  dets[2] = 1./ __transform[2]->inverseDeterminant();
	  
// 	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureVValues(0,0,0);
	  	  
// 	  for (size_t i=0; i<3;++i) {
	    
// 	    pQuadratureVValues[i] = &quadratureBaseValues[i];
// 	  }
	  
// 	  dets[nuUdxV.i()] *= __transform[nuUdxV.i()]->inverseDeterminant();
// 	  pQuadratureVValues[nuUdxV.i()] = &quadratureBaseDerivativeValues[nuUdxV.i()];
	  
// 	  _getD(nu_rst,
// 		 dets[0], dets[1], dets[2],
// 		 *pQuadratureVValues[0],  *pQuadratureVValues[1],  *pQuadratureVValues[2],
// 		 quadratureBaseValues[0], quadratureBaseValues[1], quadratureBaseValues[2],
// 		 nuUdxV.unknownNumber(),
// 		 z);
// 	  break;
// 	}
// 	case VariationalBilinearOperator::nuDxUV: {
// 	  const VariationalNuDxUVOperator& nuDxUV
// 	    = dynamic_cast<const VariationalNuDxUVOperator&>(**iOperator);

// 	  const ScalarFunctionBase& nu = *nuDxUV.nu();

// 	  Vector<Vector<Vector<real_t> > > nu_rst(__gaussLobatto[0]->numberOfPoints());
// 	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    nu_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
// 	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      nu_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
// 	      nu_rst[r][s] = 0;
// 	    }
// 	  }

// 	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
// 	    const real_t& x = nodesX[r];
// 	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
// 	      const real_t& y = nodesY[s];
// 	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
// 		const real_t& z = nodesZ[t];
// 		nu_rst[r][s][t] = nu(x,y,z);
// 	      }
// 	    }
// 	  }
// 	  // sets default determinant values
	  
// 	  TinyVector<3, real_t> dets;
// 	  dets[0] = 1./ __transform[0]->inverseDeterminant();
// 	  dets[1] = 1./ __transform[1]->inverseDeterminant();
// 	  dets[2] = 1./ __transform[2]->inverseDeterminant();

// 	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureUValues(0,0,0);
	  
	
	  
// 	  for (size_t i=0; i<3;++i) {
// 	    pQuadratureUValues[i] = &quadratureBaseValues[i];
	
// 	  }
	
// 	  dets[nuDxUV.i()] *= __transform[nuDxUV.i()]->inverseDeterminant();

// 	  pQuadratureUValues[nuDxUV.i()] = &quadratureBaseDerivativeValues[nuDxUV.i()];

// 	  _getD(nu_rst,
// 		 dets[0], dets[1], dets[2],
// 		 quadratureBaseValues[0], quadratureBaseValues[1], quadratureBaseValues[2],
// 		 *pQuadratureUValues[0],*pQuadratureUValues[1],*pQuadratureUValues[2],
// 		 nuDxUV.unknownNumber(),
// 		 z);
// 	  break;
// 	}
// 	default: {
// 	  throw ErrorHandler(__FILE__,__LINE__,
// 			     "unexpected operator type",
// 			     ErrorHandler::unexpected);
// 	}
// 	}
//       }
//       break;
//     }
//     default: {
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "unexpected problem type",
// 			 ErrorHandler::unexpected);
//     }
//     }
//   }
  
//   /** 
//    * Second member assembling
//    * 
//    */
  void assembleSecondMember()
  {
    Timer t;
    t.start();

    ffout(2) << "- assembling second member\n";

    //! The elementary vector
    Vector<real_t>& b = (static_cast<Vector<real_t>&>(this->__b));
    b = 0;
    const ScalarDegreeOfFreedomPositionsSet& dofPositions
      = this->__degreeOfFreedomSet.positionsSet(0);


    const size_t& numberOfUnknown = this->problem().numberOfUnknown();
    
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseValuesV(numberOfUnknown); 
    Vector<TinyVector<3,Vector<Vector<real_t> > > >  quadratureBaseDerivativeValuesV(numberOfUnknown); 
    
    for (size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; testFunctionNumber++){
      
      quadratureBaseValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
      quadratureBaseDerivativeValuesV[testFunctionNumber][0].resize((*__gaussLobatto[0]).numberOfPoints());
      quadratureBaseDerivativeValuesV[testFunctionNumber][1].resize((*__gaussLobatto[1]).numberOfPoints());
      quadratureBaseDerivativeValuesV[testFunctionNumber][2].resize((*__gaussLobatto[2]).numberOfPoints());
      
    }
    
    for(size_t testFunctionNumber =0; testFunctionNumber < numberOfUnknown; ++testFunctionNumber ){
      TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
	= __basisV[testFunctionNumber];
      
      for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {	
	real_t xiV = (*__transformV[testFunctionNumber][0]).inverse((*__transform[0])((*__gaussLobatto[0])(i)));
	
	quadratureBaseValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	quadratureBaseDerivativeValuesV[testFunctionNumber][0][i].resize(testBasis[0]->dimension());
	testBasis[0]->getValues(xiV,quadratureBaseValuesV[testFunctionNumber][0][i]);
	testBasis[0]->getDerivativeValues(xiV,quadratureBaseDerivativeValuesV[testFunctionNumber][0][i]);
      }
	
      for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	real_t yjV= (*__transformV[testFunctionNumber][1]).inverse((*__transform[1])((*__gaussLobatto[1])(j)));

	quadratureBaseValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	quadratureBaseDerivativeValuesV[testFunctionNumber][1][j].resize(testBasis[1]->dimension());
	
	testBasis[1]->getValues(yjV,quadratureBaseValuesV[testFunctionNumber][1][j]);
	testBasis[1]->getDerivativeValues(yjV,quadratureBaseDerivativeValuesV[testFunctionNumber][1][j]);
      }
      
      for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	real_t zkV= (*__transformV[testFunctionNumber][2]).inverse((*__transform[2])((*__gaussLobatto[2])(k)));
	
	quadratureBaseValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	quadratureBaseDerivativeValuesV[testFunctionNumber][2][k].resize(testBasis[2]->dimension());
	testBasis[2]->getValues(zkV,quadratureBaseValuesV[testFunctionNumber][2][k]);
	testBasis[2]->getDerivativeValues(zkV,quadratureBaseDerivativeValuesV[testFunctionNumber][2][k]);
      }
    }
    
	  
    // Transformations of the nodes 
    
    Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
    Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
    Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
    
    for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
      nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i));
    }
    
    for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
      nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i));
    }
    
    for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
      nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
    }
	
    switch(this->problem().type()) {
    case Problem::pdeProblem: {
      const PDESystem& pdeSystem
	= static_cast<const PDESystem&>(this->problem());
      
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented yet!",
			 ErrorHandler::unexpected);
      break;
    }
    case Problem::variationalProblem: {
      const VariationalProblem& variationalProblem
	=  dynamic_cast<const VariationalProblem&>(this->problem());
      
      for (VariationalProblem::linearOperatorConst_iterator i
	     = variationalProblem.beginLinearOperator();
	   i != variationalProblem.endLinearOperator(); ++i) {
	switch ((*(*i)).type()) {
	case VariationalLinearOperator::FV: {
	  const VariationalOperatorFV& fv
	    = dynamic_cast<const VariationalOperatorFV&>(*(*i));
	  
	  const ScalarFunctionBase& f = fv.f();
	  const size_t testFunctionNumber = fv.testFunctionNumber();
	  
	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    const real_t& wr = __gaussLobatto[0]->weight(r);
	    
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      const real_t& wrs = __gaussLobatto[1]->weight(s)*wr;
	      
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {	  
		const real_t& z = nodesZ[t];
		const real_t& wrst = __gaussLobatto[2]->weight(t)*wrs;
		
		const real_t fweight = f(x,y,z)* wrst *
		  (*__transform[0]).determinant()*  
		  (*__transform[1]).determinant()*
		  (*__transform[2]).determinant();
		
		
		size_t l=0;
		for (size_t m=0; m< __basisV[testFunctionNumber][0]->dimension(); ++m) {
		  const real_t p1 = fweight*quadratureBaseValuesV[fv.testFunctionNumber()][0][r][m];
		  for (size_t p=0; p< __basisV[testFunctionNumber][1]->dimension(); ++p) {
		    const real_t p2= quadratureBaseValuesV[fv.testFunctionNumber()][1][s][p] *p1;
		    for (size_t q=0; q< __basisV[testFunctionNumber][2]->dimension(); ++q) {
		      const real_t p3= quadratureBaseValuesV[fv.testFunctionNumber()][2][t][q]*p2;
		      b[__degreeOfFreedomSet(fv.testFunctionNumber(),l)] +=p3;
		      l++;
		    }
		  }
		}
	      }
	    }
	  }

	  break;
      }
	  
	case VariationalLinearOperator::FdxV: {
	  const VariationalOperatorFdxV& fdxV
	    = dynamic_cast<const VariationalOperatorFdxV&>(*(*i));
	  
	  const ScalarFunctionBase& f = fdxV.f();
	  const size_t testFunctionNumber = fdxV.testFunctionNumber();
	  
	  TinyVector<3,real_t> detsV;
	  detsV[0] =1.;
	  detsV[1] =1.;
	  detsV[2] =1.;
	  
	  TinyVector<3,Vector<Vector<real_t> >*>pQuadratureVValues(0,0,0);
	  for (size_t i=0;i<3;i++){
	    pQuadratureVValues[i] = &quadratureBaseValuesV[fdxV.testFunctionNumber()][i];
	  }
	  detsV[fdxV.number()] *= __transformV[fdxV.testFunctionNumber()][fdxV.number()]->inverseDeterminant();
	  pQuadratureVValues[fdxV.number()] = &quadratureBaseDerivativeValuesV[fdxV.testFunctionNumber()][fdxV.number()];
	  
	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    const real_t& wr = __gaussLobatto[0]->weight(r);
	    
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      const real_t& wrs = __gaussLobatto[1]->weight(s)*wr;
	      
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {	  
		const real_t& z = nodesZ[t];
		const real_t& wrst = __gaussLobatto[2]->weight(t)*wrs;
		
		const real_t fweight = f(x,y,z)* wrst * 
		  (*__transform[0]).determinant()*  
		  (*__transform[1]).determinant()*
		  (*__transform[2]).determinant()
		  *detsV[0]*detsV[1]*detsV[2];
		
		size_t l=0;
		for (size_t m=0; m<__basisV[testFunctionNumber][0]->dimension(); ++m) {
		  const real_t p1 = fweight*(*pQuadratureVValues[0])[r][m];
		  for (size_t p=0; p<__basisV[testFunctionNumber][1]->dimension(); ++p) {
		    const real_t p2=(*pQuadratureVValues[1])[s][p] *p1;
		    for (size_t q=0; q<(*__basisV[testFunctionNumber][2]).dimension(); ++q) {
		      const real_t p3= (*pQuadratureVValues[2])[t][q]*p2;
		      b[__degreeOfFreedomSet(fdxV.testFunctionNumber(),l)] +=p3;
		      l++;
		    }
		  }
		}
	      }
	    }
	  }

	  break;	
	}
	case VariationalLinearOperator::FdxGV: {
	  const VariationalOperatorFdxGV& fdxGV
	    = dynamic_cast<const VariationalOperatorFdxGV&>(*(*i));
	 	  
	  const ScalarFunctionBase& f = fdxGV.f();
	  const ScalarFunctionBase& g = fdxGV.g();

	  const size_t testFunctionNumber = fdxGV.testFunctionNumber();
 
	  Vector<Vector<Vector<real_t> > > f_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    f_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      f_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      f_rst[r][s] = 0;
	    }
	  }
	  
	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		f_rst[r][s][t] = f(x,y,z);
	      }
	    }
	  }

	  SpectralFunction gProjection(&__mesh, g);

	   
	  TinyVector<3,real_t> detsV;
	  detsV[0] =1.;
	  detsV[1] =1.;
	  detsV[2] =1.;
	 	 
	  detsV[fdxGV.number()] *= __transformV[testFunctionNumber][fdxGV.number()]->inverseDeterminant();
	 
	  TinyVector<3,Vector<Vector<real_t> >*> pQuadratureGValues(0,0,0);
	  for (size_t i=0; i<3; ++i) {
	    pQuadratureGValues[i] = &quadratureBaseValuesV[fdxGV.testFunctionNumber()][i];
	  }
	  
	  pQuadratureGValues[fdxGV.number()] = &quadratureBaseDerivativeValuesV[fdxGV.testFunctionNumber()][fdxGV.number()];
	  

	  _getAu(f_rst,
		 1.,1.,1.,
		 detsV[0], detsV[1], detsV[2],
		 *pQuadratureGValues[0],
		 *pQuadratureGValues[1],
		 *pQuadratureGValues[2],
		 quadratureBaseValuesV[fdxGV.testFunctionNumber()][0],
		 quadratureBaseValuesV[fdxGV.testFunctionNumber()][1], 
		 quadratureBaseValuesV[fdxGV.testFunctionNumber()][2],
		 fdxGV.testFunctionNumber(),fdxGV.testFunctionNumber(),
		 gProjection.values(),b);
	  
	  break;
	  }
	  
	case VariationalLinearOperator::FgradGgradV: {
	  const VariationalOperatorFgradGgradV& fgradGgradV
	    = dynamic_cast<const VariationalOperatorFgradGgradV&>(*(*i));
	 	  
	  const ScalarFunctionBase& f = fgradGgradV.f();
	  const ScalarFunctionBase& g = fgradGgradV.g();

	  Vector<Vector<Vector<real_t> > > f_rst(__gaussLobatto[0]->numberOfPoints());
	  for (size_t r=0; r<__gaussLobatto[0]->numberOfPoints(); ++r) {
	    f_rst[r].resize(__gaussLobatto[1]->numberOfPoints());
	    for (size_t s=0; s<__gaussLobatto[1]->numberOfPoints(); ++s) {
	      f_rst[r][s].resize(__gaussLobatto[2]->numberOfPoints());
	      f_rst[r][s] = 0;
	    }
	  }

	  for (size_t r=0; r < __gaussLobatto[0]->numberOfPoints(); ++r) {
	    const real_t& x = nodesX[r];
	    for (size_t s=0; s < __gaussLobatto[1]->numberOfPoints(); ++s) {
	      const real_t& y = nodesY[s];
	      for (size_t t=0; t < __gaussLobatto[2]->numberOfPoints(); ++t) {
		const real_t& z = nodesZ[t];
		f_rst[r][s][t] = f(x,y,z);
		  }
	    }
	  }

	  SpectralFunction gProjection(&__mesh, g);

	  _getAu(f_rst,
		 __transformV[fgradGgradV.testFunctionNumber()][0]->inverseDeterminant(),1.,1.,
		 __transformV[fgradGgradV.testFunctionNumber()][0]->inverseDeterminant(),1.,1.,
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][2],
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][2],
		 fgradGgradV.testFunctionNumber(), fgradGgradV.testFunctionNumber(),
		 gProjection.values(),b);
	  
	  _getAu(f_rst,
		 1., __transformV[fgradGgradV.testFunctionNumber()][1]->inverseDeterminant(),1.,
		 1., __transformV[fgradGgradV.testFunctionNumber()][1]->inverseDeterminant(),1.,
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][2],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][2],
		 fgradGgradV.testFunctionNumber(), fgradGgradV.testFunctionNumber(),
		 gProjection.values(),b);
	  
	  _getAu(f_rst,
		 1.,1., (__transformV[fgradGgradV.testFunctionNumber()][2]->inverseDeterminant()),
		 1.,1., (__transformV[fgradGgradV.testFunctionNumber()][2]->inverseDeterminant()),
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][2],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][0],
		 quadratureBaseValuesV[fgradGgradV.testFunctionNumber()][1],
		 quadratureBaseDerivativeValuesV[fgradGgradV.testFunctionNumber()][2],
		 fgradGgradV.testFunctionNumber(), fgradGgradV.testFunctionNumber(),
		 gProjection.values(),b);

	  break;
	}

	default: {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "unknown variational operator",
			     ErrorHandler::unexpected);
	}
	}
      }
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "unknown problem type",
			 ErrorHandler::unexpected);
    }
    }
    ffout(2) << "- assembling second member: done";
    t.stop();
    ffout(3) << " [cost: " << t << ']';
    ffout(2) << '\n';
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
  SpectralDiscretization(const Problem& p,
			 SpectralMesh& m,
			 BaseMatrix& a,
			 BaseVector& bb,
			 const DegreeOfFreedomSet& dof,
			 const DiscretizationType& discretizationType)
    : Discretization(Discretization::spectral,
		     p, a, bb),
      __degreeOfFreedomSet(dof),
      __mesh(m),
      __dofShape(problem().numberOfUnknown()),
      __interval(new Interval(__mesh.shape().a()[0],__mesh.shape().b()[0]),
		 new Interval(__mesh.shape().a()[1],__mesh.shape().b()[1]),
		 new Interval(__mesh.shape().a()[2],__mesh.shape().b()[2])),
      
      __intervalU(problem().numberOfUnknown()),
      __intervalV(problem().numberOfUnknown()),
      
      __transform(new SpectralConformTransformation(*__interval[0]),
		  new SpectralConformTransformation(*__interval[1]),
		  new SpectralConformTransformation(*__interval[2])),
      
      __transformU(problem().numberOfUnknown()),
      __transformV(problem().numberOfUnknown()),
      __gaussLobatto(new GaussLobatto(__mesh.degree(0)+1),
		     new GaussLobatto(__mesh.degree(1)+1),
		     new GaussLobatto(__mesh.degree(2)+1)),
      __basisU(problem().numberOfUnknown()),
      __basisV(problem().numberOfUnknown())
  {
    for (size_t i=0; i < problem().numberOfUnknown(); i++) {
      if (discretizationType[i].type() != ScalarDiscretizationTypeBase::spectralLegendre) {
	throw ErrorHandler(__FILE__,__LINE__,
			   "discretization '"
			   +ScalarDiscretizationTypeBase::name(discretizationType[i])
			   +"' is incompatible with spectral method",
			   ErrorHandler::unexpected);
      }
      const ScalarDiscretizationTypeSpectral& discretization
	= dynamic_cast<const ScalarDiscretizationTypeSpectral&>(discretizationType[i]);

      __dofShape[i] = discretization.degrees()+TinyVector<3,size_t>(1,1,1);

      __intervalU[i][0]= new Interval(discretization.a()[0],discretization.b()[0]);
      __intervalU[i][1]= new Interval(discretization.a()[1],discretization.b()[1]);
      __intervalU[i][2]= new Interval(discretization.a()[2],discretization.b()[2]);
      __intervalV[i][0]= new Interval(discretization.a()[0],discretization.b()[0]);
      __intervalV[i][1]= new Interval(discretization.a()[1],discretization.b()[1]);
      __intervalV[i][2]= new Interval(discretization.a()[2],discretization.b()[2]);
      __transformU[i][0] = new SpectralConformTransformation(*__intervalU[i][0]);
      __transformU[i][1] = new SpectralConformTransformation(*__intervalU[i][1]);
      __transformU[i][2] = new SpectralConformTransformation(*__intervalU[i][2]); 
      __transformV[i][0] = new SpectralConformTransformation(*__intervalV[i][0]);
      __transformV[i][1] = new SpectralConformTransformation(*__intervalV[i][1]);
      __transformV[i][2] = new SpectralConformTransformation(*__intervalV[i][2]);
      __basisU[i][0]= new LegendreBasis(discretization.degrees()[0]);
      __basisU[i][1]= new LegendreBasis(discretization.degrees()[1]);
      __basisU[i][2]= new LegendreBasis(discretization.degrees()[2]);
      __basisV[i][0]= new LegendreBasis(discretization.degrees()[0]);
      __basisV[i][1]= new LegendreBasis(discretization.degrees()[1]);
      __basisV[i][2]= new LegendreBasis(discretization.degrees()[2]);
}

  }

  /** 
   * Virtual destructor
   * 
   */
  ~SpectralDiscretization()
  {
    ;
  }
};

    
#endif // FEM_DISCRETIZATION_HPPyy
