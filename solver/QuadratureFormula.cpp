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

#include <QuadratureFormula.hpp>

/// Static instanciations.
QuadratureFormulaQ1Hexahedron*
StaticBase<QuadratureFormulaQ1Hexahedron>::__pInstance;

QuadratureFormulaP1Tetrahedron*
StaticBase<QuadratureFormulaP1Tetrahedron>::__pInstance;

QuadratureFormulaQ1Quadrangle3D*
StaticBase<QuadratureFormulaQ1Quadrangle3D>::__pInstance;

QuadratureFormulaP1Triangle3D*
StaticBase<QuadratureFormulaP1Triangle3D>::__pInstance;

/// Lets go

QuadratureFormulaQ1Hexahedron::QuadratureFormulaQ1Hexahedron()
{
  setQuadratureVertices();
}

void
QuadratureFormulaQ1Hexahedron::
setQuadratureVertices()
{
  const real_t xm =  0;
  const real_t ym =  0;
  const real_t zm =  0;

  static const real_t minus = 0.5 - std::sqrt(3.)/6.;
  static const real_t plus  = 0.5 + std::sqrt(3.)/6.;

  // Computes integration vertices.
  const real_t Xm = xm + minus;
  const real_t Xp = xm + plus;
  const real_t Ym = ym + minus;
  const real_t Yp = ym + plus;
  const real_t Zm = zm + minus;
  const real_t Zp = zm + plus;

  __integrationVertices[0][0] = Xm;
  __integrationVertices[0][1] = Ym;
  __integrationVertices[0][2] = Zm;

  __integrationVertices[1][0] = Xp;
  __integrationVertices[1][1] = Ym;
  __integrationVertices[1][2] = Zm;

  __integrationVertices[2][0] = Xp;
  __integrationVertices[2][1] = Yp;
  __integrationVertices[2][2] = Zm;

  __integrationVertices[3][0] = Xm;
  __integrationVertices[3][1] = Yp;
  __integrationVertices[3][2] = Zm;

  __integrationVertices[4][0] = Xm;
  __integrationVertices[4][1] = Ym;
  __integrationVertices[4][2] = Zp;

  __integrationVertices[5][0] = Xp;
  __integrationVertices[5][1] = Ym;
  __integrationVertices[5][2] = Zp;

  __integrationVertices[6][0] = Xp;
  __integrationVertices[6][1] = Yp;
  __integrationVertices[6][2] = Zp;

  __integrationVertices[7][0] = Xm;
  __integrationVertices[7][1] = Yp;
  __integrationVertices[7][2] = Zp;
}

QuadratureFormulaP1Tetrahedron::QuadratureFormulaP1Tetrahedron()
{
  setQuadratureVertices();
}

void
QuadratureFormulaP1Tetrahedron::
setQuadratureVertices()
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

QuadratureFormulaP1Triangle3D::
QuadratureFormulaP1Triangle3D()
{
  setQuadratureVertices();
}

void
QuadratureFormulaP1Triangle3D::
setQuadratureVertices()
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


QuadratureFormulaQ1Quadrangle3D::QuadratureFormulaQ1Quadrangle3D()
{
  setQuadratureVertices();
}

void
QuadratureFormulaQ1Quadrangle3D::
setQuadratureVertices()
{
  const real_t xm =  0;
  const real_t ym =  0;

  static const real_t minus = 0.5 - std::sqrt(3.)/6.;
  static const real_t plus  = 0.5 + std::sqrt(3.)/6.;

  // Computes integration vertices.
  const real_t Xm = xm + minus;
  const real_t Xp = xm + plus;
  const real_t Ym = ym + minus;
  const real_t Yp = ym + plus;

  __integrationVertices[0][0] = Xm;
  __integrationVertices[0][1] = Ym;
  __integrationVertices[0][2] = 0;

  __integrationVertices[1][0] = Xp;
  __integrationVertices[1][1] = Ym;
  __integrationVertices[1][2] = 0;

  __integrationVertices[2][0] = Xp;
  __integrationVertices[2][1] = Yp;
  __integrationVertices[2][2] = 0;

  __integrationVertices[3][0] = Xm;
  __integrationVertices[3][1] = Yp;
  __integrationVertices[3][2] = 0;
}

