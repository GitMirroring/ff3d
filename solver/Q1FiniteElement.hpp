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

#ifndef Q1FINITEELEMENT_HPP
#define Q1FINITEELEMENT_HPP

#include <TinyVector.hpp>
#include <TinyMatrix.hpp>

#include <QuadratureFormula.hpp>
#include <ConformTransformation.hpp>

#include <StaticBase.hpp>

class Q1FiniteElement
  : public StaticBase<Q1FiniteElement>
{
private:
  const real_t __W  (const size_t i, const size_t j);
  const real_t __dxW(const size_t i, const size_t j);
  const real_t __dyW(const size_t i, const size_t j);
  const real_t __dzW(const size_t i, const size_t j);

  TinyMatrix<8,8> __w;
  TinyMatrix<8,8> __dxw;
  TinyMatrix<8,8> __dyw;
  TinyMatrix<8,8> __dzw;

public:
  const real_t W  (const size_t i, const TinyVector<3>& X) const;
  const real_t dxW(const size_t i, const TinyVector<3>& X) const;
  const real_t dyW(const size_t i, const TinyVector<3>& X) const;
  const real_t dzW(const size_t i, const TinyVector<3>& X) const;

  inline const real_t W(const size_t i, const size_t j) const
  {
    return __w(i,j);
  }

  inline const real_t dxW(const size_t i, const size_t j) const
  {
    return __dxw(i,j);
  }

  inline const real_t dyW(const size_t i, const size_t j) const
  {
    return __dyw(i,j);
  }

  inline const real_t dzW(const size_t i, const size_t j) const
  {
    return __dzw(i,j);
  }

  inline const TinyVector<8,TinyVector<3> >& integrationVertices() const
  {
    return QuadratureFormulaQ1Hexahedra3D::instance().vertices();
  }

  template <typename ConformTransformation>
  inline void integrateWjWi(TinyMatrix<8,8>& matElem,
			    const ConformTransformation& T) const;

  template <typename ConformTransformation>
  inline void integrateDWjWi(TinyMatrix<8,8>& matElem, const int n,
			     const ConformTransformation& T) const;

  template <typename ConformTransformation>
  inline void integrateWjDWi(TinyMatrix<8,8>& matElem, const int n,
			     const ConformTransformation& T) const;

  template <typename ConformTransformation>
  inline void integrateDWjDWi(TinyMatrix<8,8>& matElem, const int n, const int m,
			      const ConformTransformation& T) const;

  template <typename ConformTransformation>
  inline void integrateWj(TinyVector<8>& vectElem,
			  const ConformTransformation& T,
			  const TinyVector<8>& f) const;

  Q1FiniteElement();

  ~Q1FiniteElement()
  {
    ;
  }
};

template <typename ConformTransformation>
inline void Q1FiniteElement::
integrateWjWi(TinyMatrix<8,8>& matElem,
	      const ConformTransformation& T) const
{
  TinyMatrix<8,8> tmp = 0;

  for (size_t k=0; k<8; k++) { // Loop on integration vertices
    for (int j=0; j<8; j++) {
      const real_t& fj
	= W(j,k);
      for (int i=0; i<=j; i++) {
	tmp(i,j)
	  += fj * W(i,k);
      }
    }
  }

  // for this operator, matElem is symetric.
  for (int j=0; j<8; j++)
    for (int i=j+1; i<8; i++)
      tmp(i,j) = tmp(j,i);
  
  tmp /= 8.;
  matElem += tmp;
}

template <typename ConformTransformation>
inline void Q1FiniteElement::
integrateDWjWi(TinyMatrix<8,8>& matElem,
	       const int n,
	       const ConformTransformation& T) const
{
  TinyMatrix<8,8> tmp = 0;

  for (size_t k=0; k<8; k++) { // Loop on integration vertices
    for (int j=0; j<8; j++) {
      const real_t fj
	= dxW(j,k)*T.invJacobian(0,n)
	+ dyW(j,k)*T.invJacobian(1,n)
	+ dzW(j,k)*T.invJacobian(2,n);
      for (int i=0; i<8; i++) {
	tmp(i,j)
	  += fj * W(i,k);
      }
    }
  }
  tmp /= 8.;
  matElem += tmp;
}


template <typename ConformTransformation>
inline void Q1FiniteElement::integrateWjDWi(TinyMatrix<8,8>& matElem,
					    const int n,
					    const ConformTransformation& T) const
{
  TinyMatrix<8,8> tmp = 0;

  for (size_t k=0; k<8; k++) { // Loop on integration vertices
    for (int i=0; i<8; i++) {
      const real_t fi
	= dxW(i,k)*T.invJacobian(0,n)
	+ dyW(i,k)*T.invJacobian(1,n)
	+ dzW(i,k)*T.invJacobian(2,n);
      for (int j=0; j<8; j++) {
	tmp(i,j)
	  += fi * W(j,k);
      }
    }
  }
  tmp /= 8.;
  matElem += tmp;
}

template <typename ConformTransformation>
inline void Q1FiniteElement::
integrateDWjDWi(TinyMatrix<8,8>& matElem,
		const int n, const int m,
		const ConformTransformation& T) const
{
  TinyMatrix<8,8> tmp = 0;

  for (size_t k=0; k<8; k++) { // Loop on integration vertices
    for (int j=0; j<8; j++) {
      const real_t fj
	= dxW(j,k)*T.invJacobian(0,n)
	+ dyW(j,k)*T.invJacobian(1,n)
	+ dzW(j,k)*T.invJacobian(2,n);
      for (int i=0; i<8; i++) {
	tmp(i,j)
	  += fj * (  dxW(i,k)*T.invJacobian(0,m)
		   + dyW(i,k)*T.invJacobian(1,m)
		   + dzW(i,k)*T.invJacobian(2,m) );
      }
    }
  }

  tmp /= 8.;
  matElem += tmp;
}

template <typename ConformTransformation>
inline void Q1FiniteElement::integrateWj(TinyVector<8>& vectElem,
					 const ConformTransformation& T,
					 const TinyVector<8>& f) const
{
  vectElem = 0;

  for (size_t k=0; k<8; ++k)
    for (size_t j=0; j<8; j++) {
      vectElem[j] += W(j,k)*f[k];
    }

  vectElem /= 8.;
}


#endif // Q1FINITEELEMENT_HPP

