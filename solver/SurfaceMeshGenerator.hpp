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

class Structured3DMesh;
class SurfaceMesh;

class SurfaceMeshOfTriangles;
class SurfaceMeshOfQuadrangles;


#include <Edge.hpp>
class Shape;

class Boundary;
class BoundaryConditionSurfaceMeshAssociation;

class POVRayReferences;

class Problem;

#include <map>
#include <vector>

#include <Reference.hpp>
#include <TinyVector.hpp>

class SurfaceMeshGenerator
{
private:
  struct __ltv
  {
    bool operator()(const TinyVector<3,real_t>& s1, const TinyVector<3,real_t>& s2) const
    {
      if (s1[0]<s2[0])
	return true;
      if (s1[1]<s2[1])
	return true;
      if (s1[1]<s2[1])
	return true;
      return false;
    }
  };

  typedef std::map<TinyVector<3,real_t>,
		   std::vector<SurfaceMesh*>, __ltv> VRRefMesh;

  TinyVector<3>
  __splitEdge(const Edge& e,
	      const Reference::Representation& ref,
	      const Shape& S);

public:

  void SurfaceMeshGenerator::
  generatesAllSufaceMeshes(const Problem& problem,
			   BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation,
			   Mesh& M);

  void setBoundaryType(const Boundary& B,
		       POVRayReferences&  povReferences,
		       TinyVector<6,bool>& faces);

  void generateSurfacicMesh(const Shape& S,
			    SurfaceMeshOfTriangles& s_mesh,
			    Structured3DMesh& Mesh,
			    const Reference::Representation& ref);

  SurfaceMeshGenerator()
  {
    ;
  }

  ~SurfaceMeshGenerator()
  {
    ;
  }
};
#endif // SURFACE_MESH_GENERATOR_HPP
