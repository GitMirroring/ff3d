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

#include <Mesh.hpp>

#include <MeshWriter.hpp>

#include <fstream>
#include <Structured3DMesh.hpp>
#include <MeshOfTetrahedra.hpp>
#include <MeshOfHexahedra.hpp>

#include <SurfaceMeshOfTriangles.hpp>
#include <SurfaceMeshOfQuadrangles.hpp>

template <typename MeshType>
void MeshWriter::__saveElements()
{
  const MeshType& m = dynamic_cast<const MeshType&>(*__mesh);
  typedef typename MeshType::ElementsGeometry CellType;

  __os << m.numberOfCells() << __cr;

  for (typename MeshType::const_iterator i = m.begin();
       i != m.end(); ++i) {
    const CellType& c = *i;

    for (size_t j=0; j<CellType::NumberOfVertices; ++j) {
      __os << m.vertexNumber(c(j))+1 << ' ';
    }

    __os << c.reference() << __cr;
  }
}


void MeshWriter::__proceed()
{
  __os << "MeshVersionFormatted 1" << __cr;
  __os << "Dimension" << __cr;
  __os << 3 << __cr;

  __os << "Vertices " << (*__mesh).numberOfVertices() << __cr;

  for (size_t i=0; i<(*__mesh).numberOfVertices(); ++i) {
    const TinyVector<3>& X = (*__mesh).vertex(i);
    __os << X[0] << ' ' <<  X[1] << ' ' << X[2]
	 << ' ' << (*__mesh).vertex(i).reference() << __cr;
  }

  switch ((*__mesh).type()) {
  case Mesh::cartesianHexahedraMesh: {
    Structured3DMesh& M = static_cast<Structured3DMesh&>((*__mesh));
    size_t numberOfCells = 0;
    for (size_t i=0; i<M.numberOfSurfaceMeshes();++i) {
      numberOfCells += M.surfaceMeshOfQuadrangles(i).numberOfCells();
    }
    __os << "Quadrilaterals " << numberOfCells << '\n';
    for (size_t i=0; i<M.numberOfSurfaceMeshes();++i) {
      const SurfaceMeshOfQuadrangles& quadrangleMesh
	= M.surfaceMeshOfQuadrangles(i);

      for (SurfaceMeshOfQuadrangles::const_iterator j = quadrangleMesh.begin();
	   j != quadrangleMesh.end(); ++j) {
	const Cell& C = *j;

	for (size_t k=0; k<C.numberOfVertices(); ++k) {
	  __os << M.vertexNumber(C(k))+1 << ' ';
	}

	__os << C.reference() << __cr;
      }
    }
    __os << "Hexahedra ";
    this->__saveElements<Structured3DMesh>();
    break;
  }
  case Mesh::hexahedraMesh: {
    __os << "Hexahedra ";
    this->__saveElements<MeshOfHexahedra>();
    break;
  }
  case Mesh::tetrahedraMesh: {
    MeshOfTetrahedra& M = static_cast<MeshOfTetrahedra&>((*__mesh));
    size_t numberOfCells = 0;
    for (size_t i=0; i<M.numberOfSurfaceMeshes();++i) {
      numberOfCells += M.surfaceMeshOfTriangles(i).numberOfCells();
    }
//     __os << "Triangles " << numberOfCells << '\n';
//     for (size_t i=0; i<M.numberOfSurfaceMeshes();++i) {
//       const SurfaceMeshOfTriangles& triangleMesh
// 	= M.surfaceMeshOfTriangles(i);

//       for (SurfaceMeshOfTriangles::const_iterator j = triangleMesh.begin();
// 	   j != triangleMesh.end(); ++j) {
// 	const Cell& C = *j;

// 	for (size_t k=0; k<C.numberOfVertices(); ++k) {
// 	  __os << M.vertexNumber(C(k))+1 << ' ';
// 	}

// 	__os << C.reference() << __cr;
//       }
//     }
    __os << "Tetrahedra ";
    this->__saveElements<MeshOfTetrahedra>();
    break;
  }
  case Mesh::surfaceMeshTriangles: {
    __os << "Triangles ";
    this->__saveElements<SurfaceMeshOfTriangles>();
    break;
  }
  case Mesh::surfaceMeshQuadrangles: {
    __os << "Quadrangles ";
    this->__saveElements<SurfaceMeshOfQuadrangles>();
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}
