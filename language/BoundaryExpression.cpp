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

#include <MeshExpression.hpp>

#include <Mesh.hpp>
#include <SurfaceMeshOfTriangles.hpp>

#include <BoundaryExpression.hpp>

#include <Boundary.hpp>
#include <BoundaryStructured3DMesh.hpp>
#include <BoundaryPOVRay.hpp>
#include <BoundarySurfaceMesh.hpp>

ReferenceCounting<Boundary>
BoundaryExpression::boundary()
{
  return __boundary;
}

BoundaryExpression::BoundaryExpression(const BoundaryExpression& e)
  : Expression(Expression::boundary),
    __boundaryType(e.__boundaryType)
{
  ;
}

BoundaryExpression::BoundaryExpression(const BoundaryExpression::BoundaryType& t)
  : Expression(Expression::boundary),
    __boundaryType(t)
{
  ;
}

BoundaryExpression::~BoundaryExpression()
{
  ;
}

std::ostream& BoundaryExpressionSurfaceMesh::put(std::ostream& os) const
{
  os << "Surface Mesh";
  return os;
}

void BoundaryExpressionSurfaceMesh::execute()
{
  (*__surfaceMeshExpression).execute();

  Mesh* m = (*__surfaceMeshExpression).mesh();

  assert((*m).type() == Mesh::surfaceMeshTriangles);
  __boundary
    = new BoundarySurfaceMesh(dynamic_cast<SurfaceMeshOfTriangles*>(m));
}

BoundaryExpressionSurfaceMesh::
BoundaryExpressionSurfaceMesh(ReferenceCounting<MeshExpression> m)
  : BoundaryExpression(BoundaryExpression::surfaceMesh),
    __surfaceMeshExpression(m)
{
  ;
}

BoundaryExpressionSurfaceMesh::
BoundaryExpressionSurfaceMesh(const BoundaryExpressionSurfaceMesh& m)
  : BoundaryExpression(m),
    __surfaceMeshExpression(m.__surfaceMeshExpression)
{
  ;
}

BoundaryExpressionSurfaceMesh::
~BoundaryExpressionSurfaceMesh()
{
  ;
}


std::ostream& BoundaryExpressionStructured3DMesh::put(std::ostream& os) const
{
  os << "Structured3DMesh (";
  for (size_t i=0; i<6; ++i)
    if (__faces[i])
      os << i << ' ';
  os << ')';
  return os;
}

void BoundaryExpressionStructured3DMesh::execute()
{
  BoundaryStructured3DMesh* b = new BoundaryStructured3DMesh();
  for (size_t i=0;i<6; ++i)
    (*b).structMesh(i) = __faces[i];
  __boundary = b;
}


std::ostream& BoundaryExpressionPOVRay::put(std::ostream& os) const
{
  os << (*__povrayReference);
  return os;
}

void BoundaryExpressionPOVRay::execute()
{
  (*__povrayReference).execute();

  BoundaryPOVRay* b = new BoundaryPOVRay();

  TinyVector<3> ref;
  for (size_t i=0; i<3; ++i)
    ref[i] = (*__povrayReference).value(i);

  (*b).addPOVRef(ref);
  __boundary = b;
}

