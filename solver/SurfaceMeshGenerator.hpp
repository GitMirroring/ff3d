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

#ifndef SURFACE_MESH_GENERATOR_HPP
#define SURFACE_MESH_GENERATOR_HPP

class Mesh;

class Problem;
class Structured3DMesh;
class SurfaceMesh;

class SurfaceMeshOfTriangles;
class SurfaceMeshOfQuadrangles;

class BoundaryConditionSurfaceMeshAssociation;

#include <Reference.hpp>
#include <TinyVector.hpp>

#include <Domain.hpp>
#include <Shape.hpp>

#include <set>

class SurfaceMeshGenerator
{
private:
  class Internals;
  ReferenceCounting<Internals> __internals;

public:

  void SurfaceMeshGenerator::
  generatesAllSufaceMeshes(const Problem& problem,
			   BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation,
			   Mesh& M);

  void generateSurfacicMesh(const Object& O,
			    const Domain& Omega,
			    SurfaceMeshOfTriangles& s_mesh,
			    Structured3DMesh& Mesh,
			    const Reference::Representation& ref,
			    const std::set<Reference::Representation>& refList);

  SurfaceMeshGenerator();

  ~SurfaceMeshGenerator();
};
#endif // SURFACE_MESH_GENERATOR_HPP
