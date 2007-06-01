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

#include <Interval.hpp>
#include <LegendreBasis.hpp>
#include <GaussLobatto.hpp>

#include <SpectralConformTransformation.hpp>

#include <Timer.hpp>

#include <DoubleHashedMatrix.hpp>
#include <UnAssembledMatrix.hpp>

#include <Discretization.hpp>


#include <PDE.hpp>
#include <PDEProblem.hpp>
#include <MassOperator.hpp>
#include <FirstOrderOperator.hpp>
#include <DivMuGrad.hpp>
#include <SecondOrderOperator.hpp>

#include <VariationalProblem.hpp>

#include <VariationalOperatorFV.hpp>
#include <VariationalOperatorFdxGV.hpp>
#include <VariationalOperatorFgradGgradV.hpp>

#include <VariationalOperatorAlphaUV.hpp>
#include <VariationalOperatorMuGradUGradV.hpp>
#include <VariationalOperatorAlphaDxUDxV.hpp>
#include <Mesh.hpp>

#include <ErrorHandler.hpp>

template <DiscretizationType::Type discretization>
class SpectralDiscretization
  : public Discretization
{
private:
  /// Set of degrees of freedom
  const DegreeOfFreedomSet& __degreeOfFreedomSet;

  const SpectralMesh& __mesh;


  TinyVector<3, ConstReferenceCounting<Interval> > __interval;
  TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > __transform;
  TinyVector<3, ConstReferenceCounting<GaussLobatto> > __gaussLobatto;
  TinyVector<3, ConstReferenceCounting<LegendreBasis> > __basis;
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

      DoubleHashedMatrix& A = dynamic_cast<DoubleHashedMatrix&>(this->__A);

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
	       i = P.beginBilinearOperator();
	     i != P.endBilinearOperator(); ++i) {

	
	  TinyVector<3,Vector<Vector<real_t> > > quadratureBaseValues;
	  quadratureBaseValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
	  quadratureBaseValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
	  quadratureBaseValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
	
	  TinyVector<3,Vector<Vector<real_t> > > quadratureBaseDerivativeValues;
	  quadratureBaseDerivativeValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
	  quadratureBaseDerivativeValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
	  quadratureBaseDerivativeValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
	
	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    real_t xi= (*__gaussLobatto[0])(i);
	    quadratureBaseValues[0][i].resize((*__basis[0]).dimension());
	    quadratureBaseDerivativeValues[0][i].resize((*__basis[0]).dimension());
	  
	    (*__basis[0]).getValues(xi,quadratureBaseValues[0][i]);
	    (*__basis[0]).getDerivativeValues(xi,quadratureBaseDerivativeValues[0][i]);
	  }
	
	  for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	    real_t yj= (*__gaussLobatto[1])(j);
	    quadratureBaseValues[1][j].resize((*__basis[1]).dimension());
	    quadratureBaseDerivativeValues[1][j].resize((*__basis[1]).dimension());
	    (*__basis[1]).getValues(yj,quadratureBaseValues[1][j]);
	    (*__basis[1]).getDerivativeValues(yj,quadratureBaseDerivativeValues[1][j]);
	  }
	  
	  for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	    real_t zk= (*__gaussLobatto[2])(k);
	    quadratureBaseValues[2][k].resize((*__basis[2]).dimension());
	    quadratureBaseDerivativeValues[2][k].resize((*__basis[2]).dimension());
	    (*__basis[2]).getValues(zk,quadratureBaseValues[2][k]);
	    (*__basis[2]).getDerivativeValues(zk,quadratureBaseDerivativeValues[2][k]);
	  }
	  
	  //construction des nodes
	  Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i));
	  }
	  Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
	    nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i));
	  }
	  Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
	    nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
	  }

	  switch ((**i).type()) {

	 
	  case VariationalBilinearOperator::alphaUV: {


 std::cout<<__FILE__<<" "<<__LINE__ <<"\n";

	    const VariationalAlphaUVOperator& alphaUV
	      = dynamic_cast<const VariationalAlphaUVOperator&>(**i);

	    const ScalarFunctionBase& alpha = *alphaUV.alpha();

	    for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	      const real_t& x = nodesX[i];
	      const real_t& wi = (*__gaussLobatto[0]).weight(i);
	    
	      for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
		const real_t& y = nodesY[j];
		const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
		for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		  const real_t& z = nodesZ[k];
		  const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		
		  const real_t alphaweight = alpha(x,y,z)* wijk;
		
		  size_t l=0;
		  for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		    for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		      for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {
			size_t m = 0;
		  
			for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			  const real_t p1= 1./(*__transform[0]).inverseDeterminant()*
			    quadratureBaseValues[0][i][ml] * quadratureBaseValues[0][i][mm];
			  for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {
			    const real_t p2 = 1./(*__transform[1]).inverseDeterminant()*
			      quadratureBaseValues[1][j][pl] * quadratureBaseValues[1][j][pm];
			    for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
			      const real_t p3= 1./(*__transform[2]).inverseDeterminant()* 
				quadratureBaseValues[2][k][ql] * quadratureBaseValues[2][k][qm];
			     

			      A(__degreeOfFreedomSet(alphaUV.testFunctionNumber(),m),
				__degreeOfFreedomSet(alphaUV.unknownNumber(),l)) 
				+= p1 *p2 *p3*  alphaweight;
			
						      m++;
			    }            
			  }
			}
			l++;
		      }
		    }
		  }
		}
	      }
	    }
	  
 	    break;
	  }
	 std::cout<<__FILE__<<" "<<__LINE__ <<"\n";
	  case VariationalBilinearOperator::muGradUGradV: {
	    const VariationalMuGradUGradVOperator& muGradUGradV
	      = dynamic_cast<const VariationalMuGradUGradVOperator&>(*(*i));
	    const ScalarFunctionBase& mu = *muGradUGradV.mu();

	    for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	      const real_t& x = nodesX[i];
	      const real_t& wi = (*__gaussLobatto[0]).weight(i);

	      for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
		const real_t& y = nodesY[j];
		const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
		for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		  const real_t& z = nodesZ[k];
		  const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		
		  const real_t muweight = mu(x,y,z)* wijk;
		  size_t l=0;
		  for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		    for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		      for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {

			size_t m = 0;

			for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			  const real_t p1= 1./(*__transform[0]).inverseDeterminant()*
			    quadratureBaseValues[0][i][ml] * quadratureBaseValues[0][i][mm];
			  const real_t dp1= (*__transform[0]).inverseDeterminant()*
			    quadratureBaseDerivativeValues[0][i][ml]*  
			    quadratureBaseDerivativeValues[0][i][mm];
			
			  for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {
			    const real_t p2 = 1./(*__transform[1]).inverseDeterminant()*
			      quadratureBaseValues[1][j][pl] * quadratureBaseValues[1][j][pm];
			    const real_t dp2= (*__transform[1]).inverseDeterminant()*
			      quadratureBaseDerivativeValues[1][j][pl] * 
			      quadratureBaseDerivativeValues[1][j][pm];
			  
			    for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
			      const real_t p3= 1./(*__transform[2]).inverseDeterminant()* 
				quadratureBaseValues[2][k][ql] * quadratureBaseValues[2][k][qm];
			      const real_t dp3= (*__transform[2]).inverseDeterminant()*
				quadratureBaseDerivativeValues[2][k][ql] * 
				quadratureBaseDerivativeValues[2][k][qm];
			      A(__degreeOfFreedomSet(muGradUGradV.testFunctionNumber(),m)
				,__degreeOfFreedomSet(muGradUGradV.unknownNumber(),l)) 
			  
				+= (dp1 *p2 *p3 + p1*dp2*p3 +p1*p2*dp3) *muweight  ;		
			      m++;
			    }
			  }
			}
			l++;
		      }
		    }
		  }
		}
	      }
	    }


 	    break;
	  }

	  case VariationalBilinearOperator::alphaDxUDxV: {
	    const VariationalAlphaDxUDxVOperator& alphaDxUDxV
	      = dynamic_cast<const VariationalAlphaDxUDxVOperator&>(*(*i));
	    const ScalarFunctionBase& alpha = *alphaDxUDxV.alpha();
	 	  
	    for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	      const real_t& x = nodesX[i];
	      const real_t& wi = (*__gaussLobatto[0]).weight(i);
	    
	      for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
		const real_t& y = nodesY[j];
		const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
		for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		  const real_t& z = nodesZ[k];
		  const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		  const real_t alphaweight = alpha(x,y,z)* wijk;
		
		  size_t l=0;
		  for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		    real_t l0=0;
		    if (alphaDxUDxV.i() == 0) {
		      l0 = quadratureBaseDerivativeValues[0][i][ml]* (*__transform[0]).inverseDeterminant();
		    } else {
		      l0 = quadratureBaseValues[0][i][ml]*1/ (*__transform[0]).inverseDeterminant();
		    }
		    for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		      real_t l1 = 0;
		      if (alphaDxUDxV.i() == 1) {
			l1 = quadratureBaseDerivativeValues[1][j][pl]* (*__transform[1]).inverseDeterminant();
		      } else {
			l1= quadratureBaseValues[1][j][pl]*1/ (*__transform[1]).inverseDeterminant();
		      }
		      for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {
			real_t l2 = 0;
			if (alphaDxUDxV.i() == 2) {
			  l2 = quadratureBaseDerivativeValues[2][k][ql]* (*__transform[2]).inverseDeterminant();
			} else {
			  l2= quadratureBaseValues[2][k][ql]*1./ (*__transform[2]).inverseDeterminant();
			}
		      
			size_t m = 0;
			for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			  real_t m0=0;
			  if (alphaDxUDxV.i() == 0) {
			    m0 = quadratureBaseDerivativeValues[0][i][mm]* (*__transform[0]).inverseDeterminant();
			  } else {
			    m0= quadratureBaseValues[0][i][mm]*1./ (*__transform[0]).inverseDeterminant();
			  }

			  for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {

			    real_t m1=0;
			    if (alphaDxUDxV.i() == 1) {
			      m1 = quadratureBaseDerivativeValues[1][j][pm]* (*__transform[1]).inverseDeterminant();
			    } else {
			      m1 = quadratureBaseValues[1][j][pm]*1./ (*__transform[1]).inverseDeterminant();
			    }

			    for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
		    
			      real_t m2=0;
			      if (alphaDxUDxV.i() == 2) {
				m2 = quadratureBaseDerivativeValues[2][k][qm]* (*__transform[2]).inverseDeterminant();
			      } else {
				m2= quadratureBaseValues[2][k][qm]*1./ (*__transform[2]).inverseDeterminant();
			      }
			 
			      A(__degreeOfFreedomSet(alphaDxUDxV.testFunctionNumber(),m),
				__degreeOfFreedomSet(alphaDxUDxV.unknownNumber(),l)) 
				+= l0*l1*l2*m0*m1*m2*alphaweight;
			      m++;
			    }
			  }
			}
			l++;
		      }
		    }
		  }
		}
	      }
	    }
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
      break;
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
	     i = P.beginBilinearOperator();
	   i != P.endBilinearOperator(); ++i) {

	TinyVector<3,Vector<Vector<real_t> > > quadratureBaseValues;
	quadratureBaseValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
	quadratureBaseValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
	quadratureBaseValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
	
	TinyVector<3,Vector<Vector<real_t> > > quadratureBaseDerivativeValues;
	quadratureBaseDerivativeValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
	quadratureBaseDerivativeValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
	quadratureBaseDerivativeValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
	
	for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	  real_t xi= (*__gaussLobatto[0])(i);
	  quadratureBaseValues[0][i].resize((*__basis[0]).dimension());
	  quadratureBaseDerivativeValues[0][i].resize((*__basis[0]).dimension());
	  
	  (*__basis[0]).getValues(xi,quadratureBaseValues[0][i]);
	  (*__basis[0]).getDerivativeValues(xi,quadratureBaseDerivativeValues[0][i]);
	}
	
	for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	  real_t yj= (*__gaussLobatto[1])(j);
	  quadratureBaseValues[1][j].resize((*__basis[1]).dimension());
	  quadratureBaseDerivativeValues[1][j].resize((*__basis[1]).dimension());
	  (*__basis[1]).getValues(yj,quadratureBaseValues[1][j]);
	  (*__basis[1]).getDerivativeValues(yj,quadratureBaseDerivativeValues[1][j]);
	}
	  
	for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	  real_t zk= (*__gaussLobatto[2])(k);
	  quadratureBaseValues[2][k].resize((*__basis[2]).dimension());
	  quadratureBaseDerivativeValues[2][k].resize((*__basis[2]).dimension());
	  (*__basis[2]).getValues(zk,quadratureBaseValues[2][k]);
	  (*__basis[2]).getDerivativeValues(zk,quadratureBaseDerivativeValues[2][k]);
	}
	  
	//construction des nodes
	Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
	for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
	  nodesX[i] =(*__transform[0])((*__gaussLobatto[0])(i));
	}
	Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
	for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
	  nodesY[i] =(*__transform[1])((*__gaussLobatto[1])(i));
	}
	Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
	for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
	  nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
	}

	switch ((**i).type()) {

	 
	case VariationalBilinearOperator::alphaUV: {
	  const VariationalAlphaUVOperator& alphaUV
	    = dynamic_cast<const VariationalAlphaUVOperator&>(**i);

	  const ScalarFunctionBase& alpha = *alphaUV.alpha();

	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    const real_t& x = nodesX[i];
	    const real_t& wi = (*__gaussLobatto[0]).weight(i);
	    
	    for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	      const real_t& y = nodesY[j];
	      const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
	      for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		const real_t& z = nodesZ[k];
		const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		
		const real_t alphaweight = alpha(x,y,z)* wijk;
		
		size_t l=0;
		for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		  for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		    for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {
		      size_t m = 0;
		  
		      for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			const real_t p1= 1./(*__transform[0]).inverseDeterminant()*
			  quadratureBaseValues[0][i][ml] * quadratureBaseValues[0][i][mm];
			for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {
			  const real_t p2 = 1./(*__transform[1]).inverseDeterminant()*
			    quadratureBaseValues[1][j][pl] * quadratureBaseValues[1][j][pm];
			  for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
			    const real_t p3= 1./(*__transform[2]).inverseDeterminant()* 
			      quadratureBaseValues[2][k][ql] * quadratureBaseValues[2][k][qm];
			    v[__degreeOfFreedomSet(alphaUV.testFunctionNumber(),m)]
			      += p1 *p2 *p3*  alphaweight
			      *u[__degreeOfFreedomSet(alphaUV.unknownNumber(),l)]; 
			    m++;
			  }
			}
		      }
		      l++;
		    }
		  }
		}
	      }
	    }
	  }
	  
	  break;
	}
	
	case VariationalBilinearOperator::muGradUGradV: {
	  const VariationalMuGradUGradVOperator& muGradUgradV
	    = dynamic_cast<const VariationalMuGradUGradVOperator&>(*(*i));
	  const ScalarFunctionBase& mu = *muGradUgradV.mu();



	  std::cout<<__FILE__<<" "<<__LINE__ <<"\n";
	 

	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    const real_t& x = nodesX[i];
	    const real_t& wi = (*__gaussLobatto[0]).weight(i);

	    for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	      const real_t& y = nodesY[j];
	      const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
	      for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		const real_t& z = nodesZ[k];
		const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		
		const real_t muweight = mu(x,y,z)* wijk;
		
		size_t l=0;
		for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		  for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		    for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {

		      size_t m = 0;

		      for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			const real_t p1= 1./(*__transform[0]).inverseDeterminant()*
			  quadratureBaseValues[0][i][ml] * quadratureBaseValues[0][i][mm];
			const real_t dp1= (*__transform[0]).inverseDeterminant()*
			  quadratureBaseDerivativeValues[0][i][ml] * quadratureBaseDerivativeValues[0][i][mm];
			
			for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {
			  const real_t p2 = 1./(*__transform[1]).inverseDeterminant()*
			    quadratureBaseValues[1][j][pl] * quadratureBaseValues[1][j][pm];
			  const real_t dp2= (*__transform[1]).inverseDeterminant()*
			    quadratureBaseDerivativeValues[1][j][pl] * 
			    quadratureBaseDerivativeValues[1][j][pm];
			  
			  for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
			    const real_t p3= 1./(*__transform[2]).inverseDeterminant()* 
			      quadratureBaseValues[2][k][ql] * quadratureBaseValues[2][k][qm];
			    const real_t dp3= (*__transform[2]).inverseDeterminant()*
			      quadratureBaseDerivativeValues[2][k][ql] * 
			      quadratureBaseDerivativeValues[2][k][qm];
			    v[__degreeOfFreedomSet(muGradUgradV.testFunctionNumber(),m)] 
			      += (dp1 *p2 *p3 + p1*dp2*p3 +p1*p2*dp3) *muweight 
			      *u[__degreeOfFreedomSet(muGradUgradV.unknownNumber(),l)]; 
			    m++;
			  }
			}
		      }
		      l++;
		    }
		  }
		}
	      }
	    }
	  }
	  break;
	}

	case VariationalBilinearOperator::alphaDxUDxV: {
	  const VariationalAlphaDxUDxVOperator& alphaDxUDxV
	    = dynamic_cast<const VariationalAlphaDxUDxVOperator&>(*(*i));
	  const ScalarFunctionBase& alpha = *alphaDxUDxV.alpha();
	 	  
	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    const real_t& x = nodesX[i];
	    const real_t& wi = (*__gaussLobatto[0]).weight(i);
	    
	    for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	      const real_t& y = nodesY[j];
	      const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
	      for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		const real_t& z = nodesZ[k];
		const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		const real_t alphaweight = alpha(x,y,z)* wijk;
		
		size_t l=0;
		for (size_t ml=0; ml<(*__basis[0]).dimension(); ++ml) {
		  real_t l0=0;
		  if (alphaDxUDxV.i() == 0) {
		    l0 = quadratureBaseDerivativeValues[0][i][ml]* (*__transform[0]).inverseDeterminant();
		  } else {
		    l0 = quadratureBaseValues[0][i][ml]*1/ (*__transform[0]).inverseDeterminant();
		  }
		  for (size_t pl=0; pl<(*__basis[1]).dimension(); ++pl) {
		    real_t l1 = 0;
		    if (alphaDxUDxV.i() == 1) {
		      l1 = quadratureBaseDerivativeValues[1][j][pl]* (*__transform[1]).inverseDeterminant();
		    } else {
		      l1= quadratureBaseValues[1][j][pl]*1/ (*__transform[1]).inverseDeterminant();
		    }
		    for (size_t ql=0; ql<(*__basis[2]).dimension(); ++ql) {
		      real_t l2 = 0;
		      if (alphaDxUDxV.i() == 2) {
			l2 = quadratureBaseDerivativeValues[2][k][ql]* (*__transform[2]).inverseDeterminant();
		      } else {
			l2= quadratureBaseValues[2][k][ql]*1./ (*__transform[2]).inverseDeterminant();
		      }
		      
		      size_t m = 0;
		      for (size_t mm=0; mm<(*__basis[0]).dimension(); ++mm) {
			real_t m0=0;
			if (alphaDxUDxV.i() == 0) {
			  m0 = quadratureBaseDerivativeValues[0][i][mm]* (*__transform[0]).inverseDeterminant();
			} else {
			  m0= quadratureBaseValues[0][i][mm]*1./ (*__transform[0]).inverseDeterminant();
			}

			for (size_t pm=0; pm<(*__basis[1]).dimension(); ++pm) {

			  real_t m1=0;
			  if (alphaDxUDxV.i() == 1) {
			    m1 = quadratureBaseDerivativeValues[1][j][pm]* (*__transform[1]).inverseDeterminant();
			  } else {
			    m1 = quadratureBaseValues[1][j][pm]*1./ (*__transform[1]).inverseDeterminant();
			  }

			  for (size_t qm=0; qm<(*__basis[2]).dimension(); ++qm) {
		    
			    real_t m2=0;
			    if (alphaDxUDxV.i() == 2) {
			      m2 = quadratureBaseDerivativeValues[2][k][qm]* (*__transform[2]).inverseDeterminant();
			    } else {
			      m2= quadratureBaseValues[2][k][qm]*1./ (*__transform[2]).inverseDeterminant();
			    }
			 
			    v[__degreeOfFreedomSet(alphaDxUDxV.testFunctionNumber(),m)] 
			      += l0*l1*l2*m0*m1*m2*alphaweight 
			      *u[__degreeOfFreedomSet(alphaDxUDxV.unknownNumber(),l)]; 
			    m++;
			  }
			}
		      }
		      l++;
		    }
		  }
		}
	      }
	    }
	  }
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

    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented yet!",
		       ErrorHandler::unexpected);
  }

  /** 
   * Computes diagonal of the operator
   * 
   * @param Z diagonal of the operator
   */
  void getDiagonal(BaseVector& Z) const
  {
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);

    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented yet!",
		       ErrorHandler::unexpected);
  }

  /** 
   * Second member assembling
   * 
   */
  void assembleSecondMember()
  {
    Timer t;
    t.start();

    ffout(2) << "- assembling second member\n";

    //! The elementary vector
    Vector<real_t>& b = (static_cast<Vector<real_t>&>(this->__b));
    b = 0;
    const DegreeOfFreedomPositionsSet& dofPositions
      = this->__degreeOfFreedomSet.positionsSet();
  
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
	  ffout(0) << "\tassemble int(f*v)\n";

	  const ScalarFunctionBase& f = fv.f();
	  const size_t testFunctionNumber = fv.testFunctionNumber();

	  TinyVector<3,Vector<Vector<real_t> > > quadratureBaseValues;
	  quadratureBaseValues[0].resize((*__gaussLobatto[0]).numberOfPoints());
	  quadratureBaseValues[1].resize((*__gaussLobatto[1]).numberOfPoints());
	  quadratureBaseValues[2].resize((*__gaussLobatto[2]).numberOfPoints());
	  
 	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    real_t xi= (*__gaussLobatto[0])(i);
	    quadratureBaseValues[0][i].resize((*__basis[0]).dimension());
	    (*__basis[0]).getValues(xi,quadratureBaseValues[0][i]);
	  }

	  for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	    real_t yj= (*__gaussLobatto[1])(j);
	    quadratureBaseValues[1][j].resize((*__basis[1]).dimension());
	    (*__basis[1]).getValues(yj,quadratureBaseValues[1][j]);
	  }

	  for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {
	    real_t zk= (*__gaussLobatto[2])(k);
	    quadratureBaseValues[2][k].resize((*__basis[2]).dimension());
	    (*__basis[2]).getValues(zk,quadratureBaseValues[2][k]);
	  }
	  
	  //construction des nodes
	  Vector<real_t> nodesX((*__gaussLobatto[0]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    nodesX[i] = (*__transform[0])((*__gaussLobatto[0])(i));
	  }
	  Vector<real_t> nodesY((*__gaussLobatto[1]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[1]).numberOfPoints(); ++i) {
	    nodesY[i] = (*__transform[1])((*__gaussLobatto[1])(i));
	  }
	  Vector<real_t> nodesZ((*__gaussLobatto[2]).numberOfPoints());
	  for (size_t i=0; i<(*__gaussLobatto[2]).numberOfPoints(); ++i) {
	    nodesZ[i] = (*__transform[2])((*__gaussLobatto[2])(i));
	  }

	  for (size_t i=0; i < (*__gaussLobatto[0]).numberOfPoints(); ++i) {
	    const real_t& x = nodesX[i];
	    const real_t& wi = (*__gaussLobatto[0]).weight(i);
	    
	    for (size_t j=0; j < (*__gaussLobatto[1]).numberOfPoints(); ++j) {
	      const real_t& y = nodesY[j];
	      const real_t& wij = (*__gaussLobatto[1]).weight(j)*wi;
	      
	      for (size_t k=0; k < (*__gaussLobatto[2]).numberOfPoints(); ++k) {	  
		const real_t& z = nodesZ[k];
		const real_t& wijk = (*__gaussLobatto[2]).weight(k)*wij;
		
		const real_t fweight = f(x,y,z)*
		  wijk * 
		  1./(*__transform[0]).inverseDeterminant()*  
		  1./(*__transform[1]).inverseDeterminant()*
		  1./(*__transform[2]).inverseDeterminant();

		size_t l=0;
		for (size_t m=0; m<(*__basis[0]).dimension(); ++m) {
		  const real_t p1= fweight * quadratureBaseValues[0][i][m] ;
		  for (size_t p=0; p<(*__basis[1]).dimension(); ++p) {
		    const real_t p2 = quadratureBaseValues[1][j][p] * p1;
		    for (size_t q=0; q<(*__basis[2]).dimension(); ++q) {
		      const real_t p3 =p2 *  quadratureBaseValues[2][k][q];
		      b[__degreeOfFreedomSet(fv.testFunctionNumber(),l)] +=p3 ;
		      l++;
		    }
		  }
		}
	      }
	    }
	  }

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
			 const DegreeOfFreedomSet& dof)
    : Discretization(Discretization::spectral,
		     p, a, bb),
      __degreeOfFreedomSet(dof),
      __mesh(m),
      __interval(new Interval(__mesh.shape().a()[0],__mesh.shape().b()[0]),
		 new Interval(__mesh.shape().a()[1],__mesh.shape().b()[1]),
		 new Interval(__mesh.shape().a()[2],__mesh.shape().b()[2])),
      __transform(new SpectralConformTransformation(*__interval[0]),
		  new SpectralConformTransformation(*__interval[1]),
		  new SpectralConformTransformation(*__interval[2])),
      __gaussLobatto(new GaussLobatto(__mesh.degree(0)+1),
		     new GaussLobatto(__mesh.degree(1)+1),
		     new GaussLobatto(__mesh.degree(2)+1)),
      __basis(new LegendreBasis(__mesh.degree(0)),
	      new LegendreBasis(__mesh.degree(1)),
	      new LegendreBasis(__mesh.degree(2)))
  {
    ;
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

    
#endif // FEM_DISCRETIZATION_HPP
