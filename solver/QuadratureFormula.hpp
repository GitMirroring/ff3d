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

class QuadratureFormulaQ1Hexahedron
  : public StaticBase<QuadratureFormulaQ1Hexahedron>
{
public:
  enum {
    numberOfQuadraturePoints = 8
  };
private:
  TinyVector<numberOfQuadraturePoints,TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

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

  QuadratureFormulaQ1Hexahedron();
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

  void setQuadratureVertices();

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

  QuadratureFormulaP1Tetrahedron();
};

class QuadratureFormulaP1Triangle3D
  : public StaticBase<QuadratureFormulaP1Triangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 3
  };

private:
  TinyVector<3,TinyVector<3> > __integrationVertices;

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

  QuadratureFormulaP1Triangle3D();
};

class QuadratureFormulaQ1Quadrangle3D
  : public StaticBase<QuadratureFormulaQ1Quadrangle3D>
{
public:
  enum {
    numberOfQuadraturePoints = 4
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

  QuadratureFormulaQ1Quadrangle3D();
};

#endif // QUADRATURE_FORMULA_HPP

