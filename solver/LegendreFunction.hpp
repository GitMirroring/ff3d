//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001-2005 Stéphane Del Pino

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


#ifndef LEGENDRE_FUNCTION_HPP
#define LEGENDRE_FUNCTION_HPP

#include <ScalarFunctionBase.hpp>


#include <SpectralMesh.hpp>
#include <Vector.hpp>
#include <Interval.hpp>
#include <LegendreBasis.hpp>

#include <GaussLobattoManager.hpp>

#include <SpectralConformTransformation.hpp>

#include <ScalarFunctionConstant.hpp>

/**
 * @file   LegendreFunction.hpp
 * @author Stephane Del Pino & Driss Yakoubi
 
 * @date   Sun Apr  1 18:25:10 2007
 * 
 * @brief This class manages legendre functions 
 */
class LegendreFunction
  : public ScalarFunctionBase
{
private:
  Vector<real_t> __values;	/**< coefficients in the legendre
				   basis */
   
  ConstReferenceCounting<SpectralMesh>
  __mesh;			/**< the mesh where the function
				   leaves */
  
  const ScalarDiscretizationTypeBase::Type
  __discretizationType;		/**< type of discretization*/
  
  const Interval __intervalX;	/**< interval in the @f$ x @f$ direction */
  const Interval __intervalY;	/**< interval in the @f$ y @f$ direction */
  const Interval __intervalZ;	/**< interval in the @f$ z @f$ direction */
  
  const SpectralConformTransformation
    __transformX;			/**< geometric transformation of
  // 				   @f$ (-1,1) @f$ to @f$ (a_x,b_x) @f$*/
    const SpectralConformTransformation
     __transformY;			/**< geometric transformation of
  // 				   @f$ (-1,1) @f$ to @f$ (a_y,b_y) @f$*/
     const SpectralConformTransformation
     __transformZ;			/**< geometric transformation of
  // 				   @f$ (-1,1) @f$ to @f$ (a_z,b_z) @f$*/
  const GaussLobatto&
  __gaussLobattoX;		/**< Quadrature points for @f$ (a_x,b_x) @f$ */
  const GaussLobatto&
  __gaussLobattoY;		/**< Quadrature points for @f$ (a_y,b_y) @f$ */
  const GaussLobatto&
  __gaussLobattoZ;		/**< Quadrature points for @f$ (a_z,b_z) @f$ */
  
  const LegendreBasis __basisX;	/**< Basis in the @f$ x @f$ direction */
  const LegendreBasis __basisY;	/**< Basis in the @f$ y @f$ direction */
  const LegendreBasis __basisZ;	/**< Basis in the @f$ z @f$ direction */

  TinyVector<3, ConstReferenceCounting<Interval> > __interval;
  TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > __transform;
  TinyVector<3, ConstReferenceCounting<GaussLobatto> > __gaussLobatto;
  TinyVector<3, ConstReferenceCounting<LegendreBasis> > __basis;
  
  /** 
   * Overloading of the __put function
   * 
   * @param os given stream
   * 
   * @return os
   */
  std::ostream& __put(std::ostream& os) const
  {
    os << "{sfunction}";
    return os;
  }

  size_t __dofNumber(const size_t i,
		     const size_t j,
		     const size_t k) const
  {
    ASSERT((i<__basisX.dimension())and(j<__basisY.dimension())and(k<__basisZ.dimension()));
    return (i*__basisY.dimension()+j)*__basisZ.dimension() + k;
  }
  
public:
  /** 
   * Read-only access to the set of values
   * 
   * @return __values
   */
  const Vector<real_t>& values() const
  {
    return __values;
  }

  /** 
   * access to the value at the ith degree of freedom
   * 
   * @param i number of the degree of freedom
   * 
   * @return __values[i]
   */
  inline real_t& operator[](const size_t& i)
  {
    return __values[i];
  }

  /** 
   * Read only Access to the value at the ith degree of freedom
   * 
   * @param i number of the degree of freedom
   * 
   * @return __values[i]
   */
  inline const real_t& operator[](const size_t& i) const
  {
    return __values[i];
  }

  /** 
   * real-only access to the spectral mesh
   * 
   * @return __mesh
   */
  ConstReferenceCounting<SpectralMesh> mesh() const
  {
    return __mesh;
  }

  /** 
   * Checks if the function can be simplified
   * 
   * @return true
   */
  bool canBeSimplified() const
  {
    return false;//true;
  }

  /** 
   * The type of the legendre function
   * 
   * @return __discretizationType
   */
  const ScalarDiscretizationTypeBase::Type& discretizationType() const
  {
    return __discretizationType;
  }

  /** 
   * Evaluates the LegendreFunction at point @a x.
   * 
   * @param x the position of evaluation
   * 
   * @return @f$ f(x) @f$
   */
  real_t operator()(const TinyVector<3,real_t>& x) const
  {    

        Vector<real_t> baseValuesX(__basisX.dimension());
        Vector<real_t> baseValuesY(__basisY.dimension());
        Vector<real_t> baseValuesZ(__basisZ.dimension());
    
        __basisX.getValues(__transformX.inverse(x[0]),baseValuesX);
        __basisY.getValues(__transformY.inverse(x[1]),baseValuesY);
        __basisZ.getValues(__transformZ.inverse(x[2]),baseValuesZ);
    	
	size_t l = 0;
	real_t sum = 0; 
	for (size_t i=0; i<__basisX.dimension(); ++i) {
	  const real_t vi = baseValuesX[i];
	  for (size_t j=0;j<__basisY.dimension(); ++j) { 
	    const real_t vj = baseValuesY[j];
	    const real_t vi_vj = vi*vj;
	    for (size_t k=0; k<__basisZ.dimension(); ++k) {
	      const real_t vk = baseValuesZ[k];
	      const real_t vi_vj_vk = vi_vj * vk;
	      sum += vi_vj_vk*__values[l];
	      l++;
	    }
	  }
	}
	
	return sum;
  }
  
  /** 
   * Affects a function to a LegendreFunction
   * 
   * @param f original function
   */
  void operator=(const ScalarFunctionBase& f)
  {
    __values = 0;

    // Construction of the nodes
    Vector<real_t> nodesX(__gaussLobattoX.numberOfPoints());
    for (size_t i=0; i<__gaussLobattoX.numberOfPoints(); ++i) {
      nodesX[i] = __transformX(__gaussLobattoX(i));
    }
    
    Vector<real_t> nodesY(__gaussLobattoY.numberOfPoints());
    for (size_t i=0; i<__gaussLobattoY.numberOfPoints(); ++i) {
      nodesY[i] = __transformY(__gaussLobattoY(i));
    }
    
    Vector<real_t> nodesZ(__gaussLobattoZ.numberOfPoints());
    for (size_t i=0; i<__gaussLobattoZ.numberOfPoints(); ++i) {
      nodesZ[i] = __transformZ(__gaussLobattoZ(i));
    }
    
    /** calculation of the value of function f at the nodes
     *
     */
    Vector<Vector<Vector<real_t> > > f_rst(__gaussLobattoX.numberOfPoints());
    for (size_t r=0; r<__gaussLobattoX.numberOfPoints(); ++r) {
      f_rst[r].resize(__gaussLobattoY.numberOfPoints());
      for (size_t s=0; s<__gaussLobattoY.numberOfPoints(); ++s) {
	f_rst[r][s].resize(__gaussLobattoZ.numberOfPoints());
	f_rst[r][s] = 0;
      }
    }
    
    for (size_t r=0; r < __gaussLobattoX.numberOfPoints(); ++r) {
      const real_t& x = nodesX[r];
      for (size_t s=0; s < __gaussLobattoY.numberOfPoints(); ++s) {
	const real_t& y = nodesY[s];
	for (size_t t=0; t < __gaussLobattoZ.numberOfPoints(); ++t) {
	  const real_t& z = nodesZ[t];
	  f_rst[r][s][t] = f(x,y,z);
	}
      }
    }
    
    /** calculation of the value of Legendre polynomials at the nodes
     * 
     */
    Vector<Vector<real_t> > quadratureBaseValuesX(__gaussLobattoX.numberOfPoints());
    for (size_t i=0; i < __gaussLobattoX.numberOfPoints(); ++i) {
      real_t xi= __gaussLobattoX(i);
      quadratureBaseValuesX[i].resize(__basisX.dimension());
      __basisX.getValues(xi,quadratureBaseValuesX[i]);
    }
    
    Vector<Vector<real_t> > quadratureBaseValuesY(__gaussLobattoY.numberOfPoints());
    for (size_t j=0; j < __gaussLobattoY.numberOfPoints(); ++j) {
      real_t yj= __gaussLobattoY(j);
      quadratureBaseValuesY[j].resize(__basisY.dimension());
      __basisY.getValues(yj,quadratureBaseValuesY[j]);
    }
    
    Vector<Vector<real_t> > quadratureBaseValuesZ(__gaussLobattoZ.numberOfPoints());
    for (size_t k=0; k < __gaussLobattoZ.numberOfPoints(); ++k) {
      real_t zk= __gaussLobattoZ(k);
      quadratureBaseValuesZ[k].resize(__basisZ.dimension());
      __basisZ.getValues(zk,quadratureBaseValuesZ[k]);
    }
    
    /** calculation of the L^2-projection of the function F
     *
     */
    Vector<Vector<Vector<real_t> > > values_rsk(__gaussLobattoX.numberOfPoints());
    for (size_t r=0; r<__gaussLobattoX.numberOfPoints(); ++r) {
      values_rsk[r].resize( __gaussLobattoY.numberOfPoints());
      for (size_t s=0; s<__gaussLobattoY.numberOfPoints(); ++s) {
	values_rsk[r][s].resize( __basisZ.dimension());
	values_rsk[r][s] = 0;
      }
    }
    
    {
      for (size_t r=0; r < __gaussLobattoX.numberOfPoints(); ++r) {
	for (size_t s=0; s < __gaussLobattoY.numberOfPoints(); ++s) {
	  for (size_t t=0; t < __gaussLobattoZ.numberOfPoints(); ++t) {
	    const real_t& wt = __gaussLobattoZ.weight(t);
	    const real_t value_rst = f_rst[r][s][t]* wt;
	    for (size_t k=0; k<__basisZ.dimension(); ++k) {
	      values_rsk[r][s][k] += value_rst * quadratureBaseValuesZ[t][k];
	    }
	  }
	}
      }
    }

    Vector<Vector<Vector<real_t> > > values_rjk(__gaussLobattoX.numberOfPoints());
    for (size_t r=0; r<__gaussLobattoX.numberOfPoints(); ++r) {
      values_rjk[r].resize( __basisY.dimension());
      for (size_t j=0; j<__basisY.dimension(); ++j) {
	values_rjk[r][j].resize( __basisZ.dimension());
	values_rjk[r][j] = 0;
      }
    }
    
    {
      for (size_t r=0; r < __gaussLobattoX.numberOfPoints(); ++r) {
	for (size_t s=0; s < __gaussLobattoY.numberOfPoints(); ++s) {
	  const real_t& ws = __gaussLobattoY.weight(s);
	  for (size_t k=0; k < __basisZ.dimension(); ++k) {
	    const real_t value_rsk = values_rsk[r][s][k]* ws;
	    for (size_t j=0; j<__basisY.dimension(); ++j) {
	      values_rjk[r][j][k] += value_rsk * quadratureBaseValuesY[s][j];
	    }
	  }
	}
      }
    }
    
    {
      
      for (size_t r=0; r < __gaussLobattoX.numberOfPoints(); ++r) {
	const real_t& wr = __gaussLobattoX.weight(r);
	for (size_t j=0; j < __basisY.dimension(); ++j) {
	  for (size_t k=0; k < __basisZ.dimension(); ++k) {
	    const real_t value_rjk = values_rjk[r][j][k]* wr;
	    for (size_t i=0; i<__basisX.dimension(); ++i) {
	      __values[__dofNumber(i,j,k)] +=
		value_rjk * quadratureBaseValuesX[r][i];
	    }
	  }
	}
      }
    }
    
    /** Taking into account of the renormalization of the legendre polynomials
     *
     */    
    for (size_t i=0; i<__basisX.dimension(); ++i) {
      const real_t wi_8 = 1./8. * (2*i+1);
      for (size_t j=0;j<__basisY.dimension(); ++j) { 
	const real_t wi_wj_8 = wi_8 * (2*j+1);
	for (size_t k=0; k<__basisZ.dimension(); ++k) {
	  const real_t wi_wj_wk_8 = wi_wj_8 * (2*k+1);
	  __values[__dofNumber(i,j,k)] *= wi_wj_wk_8;
	}
      }
    }
  }
  
  /** 
   * Evaluates first derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_x f at position x @f$
   */
  real_t dx(const TinyVector<3>& x) const
  {
    Vector<real_t> baseDerivativeValuesX(__basisX.dimension());
    Vector<real_t> baseValuesY(__basisY.dimension());
    Vector<real_t> baseValuesZ(__basisZ.dimension());

    __basisX.getDerivativeValues(__transformX.inverse(x[0]),baseDerivativeValuesX);
    __basisY.getValues(__transformY.inverse(x[1]),baseValuesY);
    __basisZ.getValues(__transformZ.inverse(x[2]),baseValuesZ);

    size_t l = 0;
    real_t sum = 0;
    for (size_t i=0; i<__basisX.dimension(); ++i) {
      const real_t vi = baseDerivativeValuesX[i];
      for (size_t j=0;j<__basisY.dimension(); ++j) { 
	const real_t vj = baseValuesY[j];
	const real_t vi_vj = vi*vj;
    	for (size_t k=0; k<__basisZ.dimension(); ++k) {
	  const real_t vk = baseValuesZ[k];
	  const real_t vi_vj_vk = vi_vj * vk;
 	  sum += vi_vj_vk*__values[l];
	  l++;
	}
      }
    }
    
    return sum * __transformX.inverseDeterminant();
  }
  
  /** 
   * Evaluates second derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_y f at position x @f$
   */
  real_t dy(const TinyVector<3>& x) const
  {
    Vector<real_t> baseValuesX(__basisX.dimension());
    Vector<real_t> baseDerivativeValuesY(__basisY.dimension());
    Vector<real_t> baseValuesZ(__basisZ.dimension());

    __basisX.getValues(__transformX.inverse(x[0]),baseValuesX);
    __basisY.getDerivativeValues(__transformY.inverse(x[1]),baseDerivativeValuesY);
    __basisZ.getValues(__transformZ.inverse(x[2]),baseValuesZ);

    size_t l = 0;
    real_t sum = 0;
    for (size_t i=0; i<__basisX.dimension(); ++i) {
      const real_t vi = baseValuesX[i];
      for (size_t j=0;j<__basisY.dimension(); ++j) { 
	const real_t vj = baseDerivativeValuesY[j];
	const real_t vi_vj = vi*vj;
    	for (size_t k=0; k<__basisZ.dimension(); ++k) {
	  const real_t vk = baseValuesZ[k];
	  const real_t vi_vj_vk = vi_vj * vk;
 	  sum += vi_vj_vk*__values[l];
	  l++;
	}
      }
    }
    
    return sum * __transformY.inverseDeterminant();
  }
  
  /** 
   * Evaluates third derivative of the function
   * 
   * @param x position of evaluation
   * 
   * @return @f$ \partial_z f at position x @f$
   */
  real_t dz(const TinyVector<3>& x) const
  {
    Vector<real_t> baseValuesX(__basisX.dimension());
    Vector<real_t> baseValuesY(__basisY.dimension());
    Vector<real_t> baseDerivativeValuesZ(__basisZ.dimension());
   
    __basisX.getValues(__transformX.inverse(x[0]),baseValuesX);
    __basisY.getValues(__transformY.inverse(x[1]),baseValuesY);
    __basisZ.getDerivativeValues(__transformZ.inverse(x[2]),baseDerivativeValuesZ);
  
    size_t l = 0;
    real_t sum = 0;
    for (size_t i=0; i<__basisX.dimension(); ++i) {
      const real_t vi = baseValuesX[i];
      for (size_t j=0;j<__basisY.dimension(); ++j) { 
	const real_t vj = baseValuesY[j];
	const real_t vi_vj = vi*vj;
    	for (size_t k=0; k<__basisZ.dimension(); ++k) {
	  const real_t vk = baseDerivativeValuesZ[k];
	  const real_t vi_vj_vk = vi_vj * vk;
 	  sum += vi_vj_vk*__values[l];
	  l++;
	}
      }
    }
    
    return sum * __transformZ.inverseDeterminant();
  }
  
  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   */
  LegendreFunction(ConstReferenceCounting<SpectralMesh> mesh) 
    
    : ScalarFunctionBase(ScalarFunctionBase::legendre),
      __values((mesh->degree(0)+1)*(mesh->degree(1)+1)*(mesh->degree(2)+1)),
      __mesh(mesh),
      __discretizationType(ScalarDiscretizationTypeBase::spectralLegendre),
      __intervalX(__mesh->shape().a()[0],__mesh->shape().b()[0]),
      __intervalY(__mesh->shape().a()[1],__mesh->shape().b()[1]),
      __intervalZ(__mesh->shape().a()[2],__mesh->shape().b()[2]),
      __transformX(__intervalX),
      __transformY(__intervalY),
      __transformZ(__intervalZ),
      __gaussLobattoX(GaussLobattoManager::instance().get(__mesh->degree(0)+1)),
      __gaussLobattoY(GaussLobattoManager::instance().get(__mesh->degree(1)+1)),
      __gaussLobattoZ(GaussLobattoManager::instance().get(__mesh->degree(2)+1)),
      __basisX(__mesh->degree(0)),
      __basisY(__mesh->degree(1)),
      __basisZ(__mesh->degree(2))
  {
    ;
  }
  
  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   * @param f function of initialization
   */
  LegendreFunction(ConstReferenceCounting<SpectralMesh> mesh, 
		   const ScalarFunctionBase& f)
    : ScalarFunctionBase(ScalarFunctionBase::legendre),
      __values((mesh->degree(0)+1)*(mesh->degree(1)+1)*(mesh->degree(2)+1)),
      __mesh(mesh),
      __discretizationType(ScalarDiscretizationTypeBase::spectralLegendre),
      __intervalX(__mesh->shape().a()[0],__mesh->shape().b()[0]),
      __intervalY(__mesh->shape().a()[1],__mesh->shape().b()[1]),
      __intervalZ(__mesh->shape().a()[2],__mesh->shape().b()[2]),
      __transformX(__intervalX),
      __transformY(__intervalY),
      __transformZ(__intervalZ),
      __gaussLobattoX(GaussLobattoManager::instance().get(__mesh->degree(0)+1)),
      __gaussLobattoY(GaussLobattoManager::instance().get(__mesh->degree(1)+1)),
      __gaussLobattoZ(GaussLobattoManager::instance().get(__mesh->degree(2)+1)),
      __basisX(__mesh->degree(0)),
      __basisY(__mesh->degree(1)),
      __basisZ(__mesh->degree(2))
  {
    (*this) = f;
  }

  /** 
   * Copy constructor
   * 
   * @param f given function
   * @note must be explicitly called
   */
  explicit LegendreFunction(const LegendreFunction& f)
    : ScalarFunctionBase(f),
      __values(f.__values),
      __mesh(f.__mesh),
      __discretizationType(f.__discretizationType),
      __intervalX(f.__intervalX),
      __intervalY(f.__intervalY),
      __intervalZ(f.__intervalZ),
      __transformX(f.__transformX),
      __transformY(f.__transformY),
      __transformZ(f.__transformZ),
      __gaussLobattoX(f.__gaussLobattoX),
      __gaussLobattoY(f.__gaussLobattoY),
      __gaussLobattoZ(f.__gaussLobattoZ),
      __basisX(f.__basisX),
      __basisY(f.__basisY),
      __basisZ(f.__basisZ)
  {
    ;
  }

  /** 
   * Constructor
   * 
   * @param mesh mesh supporting the function
   * @param d value of initialization
   */
  LegendreFunction(ConstReferenceCounting<SpectralMesh> mesh,
		   const real_t& d)
    : ScalarFunctionBase(ScalarFunctionBase::legendre),
      __values((mesh->degree(0)+1)*(mesh->degree(1)+1)*(mesh->degree(2)+1)),
      __mesh(mesh),
      __discretizationType(ScalarDiscretizationTypeBase::spectralLegendre),
      __intervalX(__mesh->shape().a()[0],__mesh->shape().b()[0]),
      __intervalY(__mesh->shape().a()[1],__mesh->shape().b()[1]),
      __intervalZ(__mesh->shape().a()[2],__mesh->shape().b()[2]),
      __transformX(__intervalX),
      __transformY(__intervalY),
      __transformZ(__intervalZ),
      __gaussLobattoX(GaussLobattoManager::instance().get(__mesh->degree(0)+1)),
      __gaussLobattoY(GaussLobattoManager::instance().get(__mesh->degree(1)+1)),
      __gaussLobattoZ(GaussLobattoManager::instance().get(__mesh->degree(2)+1)),
      __basisX(__mesh->degree(0)),
      __basisY(__mesh->degree(1)),
      __basisZ(__mesh->degree(2))
  {
    (*this) = ScalarFunctionConstant(d);
  }
  
  /** 
   * Constructor
   * 
   * @param mesh given mesh
   * @param values given values
   */
  LegendreFunction(ConstReferenceCounting<SpectralMesh> mesh,
		   const Vector<real_t>& values)
    
    : ScalarFunctionBase(ScalarFunctionBase::legendre),
      __values((mesh->degree(0)+1)*(mesh->degree(1)+1)*(mesh->degree(2)+1)),
      __mesh(mesh),
      __discretizationType(ScalarDiscretizationTypeBase::spectralLegendre),
      __intervalX(__mesh->shape().a()[0],__mesh->shape().b()[0]),
      __intervalY(__mesh->shape().a()[1],__mesh->shape().b()[1]),
      __intervalZ(__mesh->shape().a()[2],__mesh->shape().b()[2]),
      __transformX(__intervalX),
      __transformY(__intervalY),
      __transformZ(__intervalZ),
      __gaussLobattoX(GaussLobattoManager::instance().get(__mesh->degree(0)+1)),
      __gaussLobattoY(GaussLobattoManager::instance().get(__mesh->degree(1)+1)),
      __gaussLobattoZ(GaussLobattoManager::instance().get(__mesh->degree(2)+1)),
      __basisX(__mesh->degree(0)),
      __basisY(__mesh->degree(1)),
      __basisZ(__mesh->degree(2))/*((__mesh->degree(2))*/
  {
    ASSERT(__values.size() == values.size());
    __values = values;
  }
  
  /** 
   * Destructor
   * 
   */
  ~LegendreFunction()
  {
    ;
  }
};
#endif // LEGENDRE_FUNCTION_HPP

