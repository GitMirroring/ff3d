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

#include <ThreadStaticCenter.hpp>
#include <ThreadStaticBase.hpp>

#include <StreamCenter.hpp>
#include <Console.hpp>

#include <QuadratureFormula.hpp>

#include <Q1HexahedronFiniteElement.hpp>
#include <Q2HexahedronFiniteElement.hpp>
#include <P1TetrahedronFiniteElement.hpp>
#include <P2TetrahedronFiniteElement.hpp>

#include <Q1Quadrangle3DFiniteElement.hpp>
#include <Q2Quadrangle3DFiniteElement.hpp>
#include <P1Triangle3DFiniteElement.hpp>
#include <P2Triangle3DFiniteElement.hpp>

#include <config.h>

#ifdef HAVE_PTHREAD
#include <pthread.h>
#endif // HAVE_PTHREAD

#include <ReferenceCounting.hpp>

#include <Information.hpp>
#include <ParameterCenter.hpp>
#include <DegreeOfFreedomSetManager.hpp>
#include <NormalManager.hpp>

ThreadStaticCenter::ThreadStaticCenter()
{
  Console::create();
  StreamCenter::create();

  ReferenceCountingCenter::create();

  /// Quadrature formulae
  QuadratureFormulaQ1Hexahedron::create();
  QuadratureFormulaP1Tetrahedron::create();
  QuadratureFormulaQ2Hexahedron::create();
  QuadratureFormulaP2Tetrahedron::create();

  QuadratureFormulaP1Triangle3D::create();
  QuadratureFormulaQ1Quadrangle3D::create();
  QuadratureFormulaP2Triangle3D::create();
  QuadratureFormulaQ2Quadrangle3D::create();

  /// Finite elements
  Q1HexahedronFiniteElement::create();
  Q2HexahedronFiniteElement::create();
  P1TetrahedronFiniteElement::create();
  P2TetrahedronFiniteElement::create();

  Q1Quadrangle3DFiniteElement::create();
  Q2Quadrangle3DFiniteElement::create();
  P1Triangle3DFiniteElement::create();
  P2Triangle3DFiniteElement::create();
  /// Language utils
  Information::create();
  ParameterCenter::create();
  DegreeOfFreedomSetManager::create();
  NormalManager::create();
}

ThreadStaticCenter::~ThreadStaticCenter()
{
  NormalManager::destroy();
  DegreeOfFreedomSetManager::destroy();
  /// Language utils
  ParameterCenter::destroy();
  Information::destroy();

  /// Finite elements
  Q1HexahedronFiniteElement::destroy();
  Q2HexahedronFiniteElement::destroy();
  P1TetrahedronFiniteElement::destroy();
  P2TetrahedronFiniteElement::destroy();

  Q1Quadrangle3DFiniteElement::destroy();
  Q2Quadrangle3DFiniteElement::destroy();
  P1Triangle3DFiniteElement::destroy();
  P2Triangle3DFiniteElement::destroy();

  /// Quadrature formulae
  QuadratureFormulaP1Tetrahedron::destroy();
  QuadratureFormulaP2Tetrahedron::destroy();
  QuadratureFormulaQ1Hexahedron::destroy();
  QuadratureFormulaQ2Hexahedron::destroy();

  QuadratureFormulaP1Triangle3D::destroy();
  QuadratureFormulaP2Triangle3D::destroy();
  QuadratureFormulaQ1Quadrangle3D::destroy();
  QuadratureFormulaQ2Quadrangle3D::destroy();

  ReferenceCountingCenter::destroy();

  StreamCenter::destroy();
  Console::destroy();
}
