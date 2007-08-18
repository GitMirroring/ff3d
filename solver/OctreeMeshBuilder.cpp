//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2007 Stéphane Del Pino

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

#include <OctreeMeshBuilder.hpp>
#include <Structured3DMesh.hpp>

#include <ErrorHandler.hpp>

void OctreeMeshBuilder::
buildMesh()
{
  if (__mesh->type() != Mesh::cartesianHexahedraMesh) {
    throw ErrorHandler(__FILE__,__LINE__,
		       "cannot build octree mesh on "
		       +__mesh->typeName()
		       +": structured mesh is mandatory!",
		       ErrorHandler::normal);
  }

  const Structured3DMesh& mesh
    = dynamic_cast<const Structured3DMesh&>(*__mesh);
  const Domain& domain = *__domain;

  ffout(2) << "Starting Octree mesh builder\n";
  ffout(0) << "Level = " <<__level << '\n';
  Vector<bool> domainVertex(mesh.numberOfVertices());

  for (size_t i=0; i<mesh.numberOfVertices(); ++i) {
    domainVertex[i] = domain.inside(mesh.vertex(i));
  }

  std::vector<size_t> inCells;
  std::vector<size_t> outCells;
  std::vector<size_t> boundaryCells;

  for(Structured3DMesh::const_iterator icell(mesh); not icell.end(); ++icell) {
    bool allIn  = true;
    bool allOut = true;
    const CartesianHexahedron& K = *icell;
    for (size_t i=0; i<CartesianHexahedron::NumberOfVertices; ++i) {
      size_t vertexNumber = mesh.vertexNumber(K(i));
      if (domainVertex[vertexNumber]) {
	allOut = false;
      } else {
	allIn = false;
      }
    }
    if (allIn) {
      inCells.push_back(icell.number());
    } else if (allOut) {
      outCells.push_back(icell.number());
    } else {
      boundaryCells.push_back(icell.number());
    }
  }

  ffout(3) << "- cells inside : " << inCells.size() << '\n';
  ffout(3) << "- cells outside: " << outCells.size() << '\n';
  ffout(3) << "- cells to cut : " << boundaryCells.size() << '\n';

  typedef std::map<size_t, TinyVector<3,real_t> > VerticesList;
  VerticesList verticesList;

  for (size_t i=0; i<mesh.numberOfVertices(); ++i) {
    if (domainVertex[i]) {
      verticesList[i] = mesh.vertex(i);
    }
  }

  ReferenceCounting<VerticesSet> pVerticesSet;
  ReferenceCounting<VerticesCorrespondance> pVerticesCorrespondance;

  // Inverse correspondance for kept vertices
  Vector<size_t> verticesTranslations(mesh.numberOfVertices());
  verticesTranslations = std::numeric_limits<size_t>::max();

  {// Keeping required vertices
    pVerticesSet = new VerticesSet(verticesList.size());
    VerticesSet& verticesSet = *pVerticesSet;
    size_t k=0;
    for (VerticesList::const_iterator ivertex=verticesList.begin();
	 ivertex != verticesList.end(); ++ivertex, ++k) {
      verticesSet[k] = ivertex->second;
      verticesTranslations[ivertex->first] = k;
    }

    pVerticesCorrespondance
      = new VerticesCorrespondance(verticesList.size());
  }

  VerticesSet& verticesSet = *pVerticesSet;

  ReferenceCounting<Vector<CartesianHexahedron> > pCellsSet
    = new Vector<CartesianHexahedron>(inCells.size());
  Vector<CartesianHexahedron>& cellsSet = *pCellsSet;
  {// Adding cells to the list
    for (size_t i=0; i<inCells.size(); ++i) {
      const CartesianHexahedron& oldCell = mesh.cell(inCells[i]);
      TinyVector<CartesianHexahedron::NumberOfVertices,size_t> newVerticesNumbers;
      for (size_t j=0; j<CartesianHexahedron::NumberOfVertices; ++j) {
	const Vertex& oldVertex = oldCell(j);
	newVerticesNumbers[j] = verticesTranslations[mesh.vertexNumber(oldVertex)];
      }
      cellsSet[i] = CartesianHexahedron(verticesSet[newVerticesNumbers[0]],
					verticesSet[newVerticesNumbers[1]],
					verticesSet[newVerticesNumbers[2]],
					verticesSet[newVerticesNumbers[3]],
					verticesSet[newVerticesNumbers[4]],
					verticesSet[newVerticesNumbers[5]],
					verticesSet[newVerticesNumbers[6]],
					verticesSet[newVerticesNumbers[7]]);
    }
  }


  __octreeMesh = new OctreeMesh(pVerticesSet,
				pVerticesCorrespondance,
				pCellsSet);

  ffout(2) << "Octree mesh builder finished\n";
}
