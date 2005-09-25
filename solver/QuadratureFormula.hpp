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

#ifndef QUADRATURE_FORMULA_HPP
#define QUADRATURE_FORMULA_HPP

#include <TinyVector.hpp>
#include <StaticBase.hpp>

#include <ErrorHandler.hpp>

class QuadratureFormulaP1Triangle3D
  : public StaticBase<QuadratureFormulaP1Triangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 3
  };

private:
  TinyVector<numberOfQuadraturePoints,
	     TinyVector<3> > __integrationVertices;

public:
  const TinyVector<3, real_t>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints, TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaP1Triangle3D()
  {
    this->__setQuadratureVertices();
  }
private:
  void __setQuadratureVertices()
  {
    __integrationVertices[0][0] = 0;
    __integrationVertices[0][1] = 0.5;
    __integrationVertices[0][2] = 0;

    __integrationVertices[1][0] = 0.5;
    __integrationVertices[1][1] = 0;
    __integrationVertices[1][2] = 0;

    __integrationVertices[2][0] = 0.5;
    __integrationVertices[2][1] = 0.5;
    __integrationVertices[2][2] = 0;
  }
};

class QuadratureFormulaP2Triangle3D
  : public StaticBase<QuadratureFormulaP2Triangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 6
  };

private:
  TinyVector<numberOfQuadraturePoints,
	     TinyVector<3, real_t> > __integrationVertices;

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints,
		   TinyVector<3, real_t> >&
  vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaP2Triangle3D()
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": not implemented yet\n";
    this->__setQuadratureVertices();
  }
private:
  void __setQuadratureVertices()
  {
    __integrationVertices[0][0] = 0;
    __integrationVertices[0][1] = 0.5;
    __integrationVertices[0][2] = 0;

    __integrationVertices[1][0] = 0.5;
    __integrationVertices[1][1] = 0;
    __integrationVertices[1][2] = 0;

    __integrationVertices[2][0] = 0.5;
    __integrationVertices[2][1] = 0.5;
    __integrationVertices[2][2] = 0;
  }
};

class QuadratureFormulaQ1Quadrangle3D
  : public StaticBase<QuadratureFormulaQ1Quadrangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 4
  };

private:
  TinyVector<numberOfQuadraturePoints,
	     TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints, TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaQ1Quadrangle3D()
  {
    this->__setQuadratureVertices();
  }

private:
  void __setQuadratureVertices()
  {
    TinyVector<2, real_t> X;
    
    X[0] = 0.5 - std::sqrt(3.)/6.;
    X[1] = 0.5 + std::sqrt(3.)/6.;

    for (size_t i=0; i<numberOfQuadraturePoints; ++i) {
      __integrationVertices[i][0] = X[i%2];
      __integrationVertices[i][1] = X[(i/2)%2];
      __integrationVertices[i][2] = 0;
    }
  }
};

class QuadratureFormulaQ2Quadrangle3D
  : public StaticBase<QuadratureFormulaQ2Quadrangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 9
  };

private:
  TinyVector<numberOfQuadraturePoints, TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints, TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaQ2Quadrangle3D()
  {
    this->__setQuadratureVertices();
  }

private:
  void __setQuadratureVertices()
  {
    TinyVector<3, real_t> X;

    X[0] = 0.5 - std::sqrt(15.)/10.;
    X[1] = 0.5;
    X[2] = 0.5 + std::sqrt(15.)/10.;

    for (size_t i=0; i<numberOfQuadraturePoints; ++i) {
      __integrationVertices[i][0] = X[i%3];
      __integrationVertices[i][1] = X[(i/3)%3];
      __integrationVertices[i][2] = 0;
    }
  }
};



class QuadratureFormulaQ1Hexahedron
  : public StaticBase<QuadratureFormulaQ1Hexahedron>
{
public:
  enum {
    numberOfQuadraturePoints = 8
  };

private:
  TinyVector<numberOfQuadraturePoints,TinyVector<3> > __integrationVertices;

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaQ1Hexahedron()
  {
    this->__setQuadratureVertices();
  }

private:
  void __setQuadratureVertices()
  {
    TinyVector<2, real_t> X;
    
    X[0] = 0.5 - std::sqrt(3.)/6.;
    X[1] = 0.5 + std::sqrt(3.)/6.;

    for (size_t i=0; i<numberOfQuadraturePoints; ++i) {
      __integrationVertices[i][0] = X[i%2];
      __integrationVertices[i][1] = X[(i/2)%2];
      __integrationVertices[i][2] = X[(i/4)%2];
    }
  }
};

class QuadratureFormulaQ2Hexahedron
  : public StaticBase<QuadratureFormulaQ2Hexahedron>
{
public:
  enum {
    numberOfQuadraturePoints = 27
  };
private:
  TinyVector<numberOfQuadraturePoints,TinyVector<3> > __integrationVertices;

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaQ2Hexahedron()
  {
    this->__setQuadratureVertices();
  }

private:
  void __setQuadratureVertices()
  {
    TinyVector<3, real_t> X;
    
    X[0] = 0.5 - std::sqrt(15.)/10.;
    X[1] = 0.5;
    X[2] = 0.5 + std::sqrt(15.)/10.;

    for (size_t i=0; i<numberOfQuadraturePoints; ++i) {
      __integrationVertices[i][0] = X[i%3];
      __integrationVertices[i][1] = X[(i/3)%3];
      __integrationVertices[i][2] = X[(i/9)%3];
    }
  }
};

class QuadratureFormulaP1Tetrahedron
  : public StaticBase<QuadratureFormulaP1Tetrahedron>
{
public:
  enum {
    numberOfQuadraturePoints = 4
  };

private:
  TinyVector<numberOfQuadraturePoints, TinyVector<3> > __integrationVertices;

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaP1Tetrahedron()
  {
    this->__setQuadratureVertices();
  }
private:
  void __setQuadratureVertices()
  {
    TinyVector<4, real_t> mu;
    mu[0] = 0.585410196624969;
    mu[1] = 0.138196601125011;
    mu[2] = 0.138196601125011;
    mu[3] = 0.138196601125011;

    TinyVector<4, TinyVector<3,real_t> > vertex;
    vertex[0] = TinyVector<3, real_t>(0,0,0);
    vertex[1] = TinyVector<3, real_t>(1,0,0);
    vertex[2] = TinyVector<3, real_t>(0,1,0);
    vertex[3] = TinyVector<3, real_t>(0,0,1);

    for (size_t i=0; i<4; ++i) {
      __integrationVertices[i] = 0;
      for (size_t j=0; j<4; ++j) {
	__integrationVertices[i] += mu[(i-j)%4]*vertex[j];
      }
    }
  }
};

class QuadratureFormulaP2Tetrahedron
  : public StaticBase<QuadratureFormulaP2Tetrahedron>
{
public:
  enum {
    numberOfQuadraturePoints = 10
  };

private:
  TinyVector<numberOfQuadraturePoints, TinyVector<3> > __integrationVertices;

public:
  const TinyVector<3>& operator[](const size_t& i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<numberOfQuadraturePoints,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  size_t numberOfVertices() const
  {
    return numberOfQuadraturePoints;
  }

  real_t weight(const size_t& i) const
  {
    return 1./numberOfQuadraturePoints;
  }

  QuadratureFormulaP2Tetrahedron()
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": not implemented yet\n";
    this->__setQuadratureVertices();
  }
private:
  void __setQuadratureVertices()
  {
    TinyVector<4, real_t> mu;
    mu[0] = 0.585410196624969;
    mu[1] = 0.138196601125011;
    mu[2] = 0.138196601125011;
    mu[3] = 0.138196601125011;

    TinyVector<4, TinyVector<3,real_t> > vertex;
    vertex[0] = TinyVector<3, real_t>(0,0,0);
    vertex[1] = TinyVector<3, real_t>(1,0,0);
    vertex[2] = TinyVector<3, real_t>(0,1,0);
    vertex[3] = TinyVector<3, real_t>(0,0,1);

    for (size_t i=0; i<4; ++i) {
      __integrationVertices[i] = 0;
      for (size_t j=0; j<4; ++j) {
	__integrationVertices[i] += mu[(i-j)%4]*vertex[j];
      }
    }
  }
};

#endif // QUADRATURE_FORMULA_HPP

