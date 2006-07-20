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

#include <ScalarFunctionFEM0.hpp>
#include <Structured3DMesh.hpp>

ScalarFunctionFEM0::ScalarFunctionFEM0(ReferenceCounting<Mesh> pmesh,
				       const Vector<real_t>& F)
  : ScalarFunctionBase(ScalarFunctionBase::FEM0),
    __mesh(pmesh),
    __values(F)
{
  assert((*__mesh).numberOfCells() == __values.size());
}

ScalarFunctionFEM0::ScalarFunctionFEM0(ReferenceCounting<Mesh> pmesh,
				       const real_t& d)
  : ScalarFunctionBase(ScalarFunctionBase::FEM0),
    __mesh(pmesh),
    __values((*__mesh).numberOfVertices())
{
  __values = d;
}

ScalarFunctionFEM0::ScalarFunctionFEM0(const ScalarFunctionFEM0& f)
  : ScalarFunctionBase(f),
    __mesh(f.__mesh),
    __values(f.__values)
{
  ;
}

real_t ScalarFunctionFEM0::operator()(const TinyVector<3>& V) const
{
  switch((*__mesh).type()) {
  case Mesh::cartesianHexahedraMesh: {
    const Structured3DMesh& mesh = static_cast<const Structured3DMesh&>(*__mesh);
    Structured3DMesh::const_iterator icell = mesh.find(V);
    if (not(icell.end())) {
      assert(icell.number() < __values.size());
      return __values(icell.number());
    } else {
      return 0;
    }
    break;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
                       "unexpected mesh type",
                       ErrorHandler::unexpected);
  }
  }
  return 0;
}

void ScalarFunctionFEM0::operator=(Vector<real_t>& u)
{
  assert(__values.size() == u.size());
  __values = u;
}

ScalarFunctionFEM0::~ScalarFunctionFEM0()
{
  ;
}
