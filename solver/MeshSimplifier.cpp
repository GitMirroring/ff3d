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

#include <MeshSimplifier.hpp>

#include <Connectivity.hpp>
#include <ConnectivityBuilder.hpp>

#include <SurfaceMeshOfTriangles.hpp>

template <typename MeshType>
void MeshSimplifier::__proceed(const MeshType& m)
{
  typedef typename MeshType::ElementsGeometry ElementType;

  Connectivity<ElementType> connectivity(m.numberOfCells());

  Vector<size_t> references(m.numberOfCells());
  references = 0;

  std::set<size_t> toRemove;	 /**< This element is to remove */

  ConnectivityBuilder<MeshType> connectivityBuilder(m, connectivity);
  for (size_t i=0; i<m.numberOfCells(); ++i) {
    for (size_t j=0; j<ElementType::NumberOfNeighbours; ++j) {
      if (m.cell(i).volume() < 0.2* (*connectivity(i)[j]).volume()) {
	references[i] = 1;
	toRemove.insert(i);
      }
    }
  }

  ReferenceCounting<VerticesSet> vertices
    = new VerticesSet(m.numberOfVertices());
  for (size_t i=0; i<m.numberOfVertices(); ++i) {
    (*vertices)[i] = m.vertex(i);
  }

  ReferenceCounting<Vector<ElementType> > cells
    = new Vector<ElementType>(m.numberOfCells());

  for (size_t i=0; i<m.numberOfCells(); ++i) {
    const ElementType& C = m.cell(i);
    (*cells)(i) = Triangle((*vertices)[m.vertexNumber(C(0))],
			   (*vertices)[m.vertexNumber(C(1))],
			   (*vertices)[m.vertexNumber(C(2))],
			   references[i]);
  }

  __mesh = new MeshType(vertices, cells);
}

MeshSimplifier::MeshSimplifier(ReferenceCounting<Mesh> originalMesh)
{
  const Mesh& m = static_cast<const Mesh&>(*originalMesh);

  switch (m.type()) {
  case Mesh::surfaceMeshTriangles: {
    this->__proceed(static_cast<const SurfaceMeshOfTriangles&>(m));
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}

MeshSimplifier::MeshSimplifier(const MeshSimplifier& m)
  : MeshGenerator(m)
{
  ;
}
