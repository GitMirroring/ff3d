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

#ifndef MESH_OF_TETRA_HPP
#define MESH_OF_TETRA_HPP

#include <Mesh.hpp>
#include <Tetrahedron.hpp>
#include <Connectivity.hpp>
#include <Octree.hpp>

#include <list>
#include <map>

#include<SurfaceMeshOfTriangles.hpp>

class MeshOfTetrahedra
  : public Mesh
{
public:
  typedef Tetrahedron ElementsGeometry;
  typedef MeshOfTetrahedra Transformed;

  typedef SurfaceMeshOfTriangles BorderMeshes;
private:

  ReferenceCounting<Vector<Tetrahedron> > __cells; /**< Cells list */

  ReferenceCounting<Connectivity<Tetrahedron> > __connectivity; /**< Connectivity */

  ReferenceCounting<Octree<size_t> > __octree; /**< Octree refering to the cells */

  TinyVector<3,real_t> __a;	/**< bounding box lower  corner */
  TinyVector<3,real_t> __b;	/**< bounding box higher corner */

  std::vector<ReferenceCounting<BorderMeshes> >
  __surfaceMeshes; /**< The various border lists*/

  /** 
   * Forbids copy contructor
   * 
   * @param m another mesh
   * 
   */

  MeshOfTetrahedra(const MeshOfTetrahedra& m)
    : Mesh(Mesh::tetrahedraMesh,0)
  {
    ;
  }

public:
  inline const size_t numberOfSurfaceMeshes() const
  {
    return __surfaceMeshes.size();
  }

  inline const SurfaceMeshOfTriangles&
  surfaceMeshOfTriangles(const size_t i) const
  {
    assert(i<__surfaceMeshes.size());
    return (*__surfaceMeshes[i]);
  }

  //! Read-only access to the number of cells.
  inline const size_t& numberOfCells() const
  {
    return (*__cells).size();
  }

  const size_t cellNumber(const Tetrahedron& h) const
  {
    return (*__cells).number(h);
  }

  typedef Tetrahedron* iterator;
  typedef Tetrahedron const * const_iterator;

  Tetrahedron* begin()
  {
    return &((*__cells)[0]);
  }

  Tetrahedron* end()
  {
    return (&((*__cells)[0])+(*__cells).size());
  }

  Tetrahedron const * begin() const
  {
    return &((*__cells)[0]);
  }

  Tetrahedron const * end() const
  {
    return (&(*__cells)[0]+(*__cells).size());
  }

  void buildLocalizationTools();

  MeshOfTetrahedra::iterator find(const double& x,
				 const double& y,
				 const double& z);


  //! Writes the mesh to the OpenDX Mesh format
  void plotOpenDX(std::ostream& fmesh,
		  const std::string& CR) const
  {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }

  //! Access to the Cell \a i of the mesh.
  inline Tetrahedron& cell(const size_t i)
  {
    return (*__cells)[i];
  }

  //! Read-only access to the Cell \a i of the mesh.
  inline const Tetrahedron& cell(const size_t i) const
  {
    return (*__cells)[i];
  }

  MeshOfTetrahedra(const size_t numberOfVertices,
		   const size_t numberOfCells)
    : Mesh(Mesh::tetrahedraMesh,
	   numberOfVertices), 
      __cells(new Vector<Tetrahedron>(numberOfCells))
  {
    ;
  }

  MeshOfTetrahedra(ReferenceCounting<VerticesSet> vertices,
		   ReferenceCounting<Vector<Tetrahedron> > tetrahedra,
		   std::vector<ReferenceCounting<BorderMeshes> > triangles)
    : Mesh(Mesh::tetrahedraMesh,
	   vertices),
      __cells(tetrahedra),
      __surfaceMeshes(triangles)
  {
    this->buildLocalizationTools();
  }

  /** 
   * With this constructor border has to be built
   * 
   * @param vertices 
   * @param tetrahedra 
   * 
   */
  MeshOfTetrahedra(ReferenceCounting<VerticesSet> vertices,
		   ReferenceCounting<Vector<Tetrahedron> > tetrahedra)
    : Mesh(Mesh::tetrahedraMesh,
	   vertices),
      __cells(tetrahedra)
  {
    this->buildLocalizationTools();
  }


  ~MeshOfTetrahedra()
  {
    ;
  }
};

#endif // MESH_OF_TETRA_HPP
