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

#ifndef QUADRATUREFORMULA_HPP
#define QUADRATUREFORMULA_HPP

#include <TinyVector.hpp>
#include <StaticBase.hpp>

class QuadratureFormulaQ1Hexahedra3D
  : public StaticBase<QuadratureFormulaQ1Hexahedra3D>
{
private:
  TinyVector<8,TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

public:
  const TinyVector<3>& operator[](const size_t i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<8,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  const size_t numberOfVertices() const
  {
    return 8;
  }

  const real_t weight(const size_t i) const
  {
    return 1./8.;
  }

  QuadratureFormulaQ1Hexahedra3D();
};

class QuadratureFormulaP1Triangle3D
  : public StaticBase<QuadratureFormulaP1Triangle3D>
{
private:
  TinyVector<3,TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

public:
  const TinyVector<3>& operator[](const size_t i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<3,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  const size_t numberOfVertices() const
  {
    return 3;
  }

  const real_t weight(const size_t i) const
  {
    return 1./3.;
  }

  QuadratureFormulaP1Triangle3D();
};

class QuadratureFormulaQ1Quadrangle3D
  : public StaticBase<QuadratureFormulaQ1Quadrangle3D>
{
private:
  TinyVector<4,TinyVector<3> > __integrationVertices;

  void setQuadratureVertices();

public:
  const TinyVector<3>& operator[](const size_t i) const
  {
    return __integrationVertices[i];
  }

  const TinyVector<4,TinyVector<3> >& vertices() const
  {
    return __integrationVertices;
  }

  const size_t numberOfVertices() const
  {
    return 4;
  }

  const real_t weight(const size_t i) const
  {
    return 1./4.;
  }

  QuadratureFormulaQ1Quadrangle3D();
};

#endif

