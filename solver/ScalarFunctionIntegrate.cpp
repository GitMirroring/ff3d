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

#include <ScalarFunctionIntegrate.hpp>
#include <ErrorHandler.hpp>

#include <Structured3DMesh.hpp>

std::ostream& 
ScalarFunctionIntegrate::
put(std::ostream& os) const
{
  switch(__direction) {
  case ScalarFunctionIntegrate::x: {
    os << "int[x](";
    break;
  }
  case ScalarFunctionIntegrate::y: {
    os << "int[y](";
    break;
  }
  case ScalarFunctionIntegrate::z: {
    os << "int[z](";
    break;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unknown integrate direction",
		       ErrorHandler::unexpected);
  }
  }
  os << *__functionToIntegrate << ')';
  return os;
}


real_t
ScalarFunctionIntegrate::
operator()(const TinyVector<3, real_t>& X) const
{
  const Mesh& baseMesh = *__functionToIntegrate->baseMesh();
  if (baseMesh.type() != Mesh::cartesianHexahedraMesh) {
    throw ErrorHandler(__FILE__,__LINE__,
		       "Can only evaluate integrate functions on cartesian structured meshes",
		       ErrorHandler::normal);
  }
  const Structured3DMesh& mesh
    = static_cast<const Structured3DMesh&>(baseMesh);

  TinyVector<3, real_t> a = 0;

  TinyVector<3, real_t> h = 0;
  double hval = 0;
  size_t n = 0;

  switch (__direction) {
  case x: {
    a[0] = mesh.shape().a()[0];
    a[1]=X[1];
    a[2]=X[2];
    h[0] = mesh.shape().hx();
    hval = mesh.shape().hx();
    n = mesh.shape().nx()-1;
    break;
  }
  case y: {
    a[0] = X[0];
    a[1] = mesh.shape().a()[1];
    a[2] = X[2];
    h[1] = mesh.shape().hy();
    hval = mesh.shape().hy();
    n = mesh.shape().ny()-1;
    break;
  }
  case z: {
    a[0] = X[0];
    a[1] = X[1];
    a[2] = mesh.shape().a()[2];
    h[2] = mesh.shape().hz();
    hval = mesh.shape().hz();
    n = mesh.shape().nz()-1;
    break;
  }
  }

  const FEMFunctionBase& f = *__functionToIntegrate;

  double integrale = 0;
  for (size_t i=0; i<n; ++i) {
    TinyVector<3,real_t> b = a;
    a+=h;
    integrale += f(0.5*(a+b));
  }
  integrale *= hval;
  return integrale;
}

ScalarFunctionIntegrate::
ScalarFunctionIntegrate(const ScalarFunctionIntegrate::Direction& direction,
			 ConstReferenceCounting<ScalarFunctionBase> functionToIntegrate)
  : ScalarFunctionBase(ScalarFunctionBase::integrate),
    __direction(direction)
{
  if (functionToIntegrate->type() != ScalarFunctionBase::femfunction) {
    std::stringstream errorMsg;

    errorMsg << "cannot compute 1D integrale of non FEM functions :-(\n";
    errorMsg << "the function " << (*functionToIntegrate) << " is not of that kind"
	     << std::ends;

    throw ErrorHandler(__FILE__,__LINE__,
		       errorMsg.str(),
		       ErrorHandler::normal);

  }
  const ScalarFunctionBase* f = functionToIntegrate;
  __functionToIntegrate = dynamic_cast<const FEMFunctionBase*>(f);
}

ScalarFunctionIntegrate::
ScalarFunctionIntegrate(const ScalarFunctionIntegrate& f)
  : ScalarFunctionBase(f),
    __direction(f.__direction),
    __functionToIntegrate(f.__functionToIntegrate)
{
  ;
}
    
ScalarFunctionIntegrate::
~ScalarFunctionIntegrate()
{
  ;
}
