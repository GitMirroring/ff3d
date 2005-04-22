//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001-2005 Stéphane Del Pino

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

#ifndef DEGREE_OF_FREEDOM_POSITIONS_SET_HPP
#define DEGREE_OF_FREEDOM_POSITIONS_SET_HPP

#include <Mesh.hpp>
#include <Connectivity.hpp>

#include <FiniteElementTraits.hpp>
#include <fstream>

class DegreeOfFreedomPositionsSet
{
private:
  Vector<TinyVector<3,real_t> > __positions;
  Vector<size_t> __dofNumber;
  size_t __numberOfDOFPerCell;

public:
  const TinyVector<3,real_t>&
  vertex(const size_t& i) const
  {
    return __positions[i];
  }

  const size_t& operator()(const size_t& cellNumber,
			   const size_t& localDOFNumber) const
  {
    return __dofNumber[cellNumber*__numberOfDOFPerCell + localDOFNumber];
  }

  const size_t& number() const
  {
    return __positions.size();
  }

  template<typename MeshType>
  DegreeOfFreedomPositionsSet(const MeshType& mesh)
  {
    typedef typename MeshType::CellType CellType;
    typedef typename FiniteElementTraits<CellType>::Type FiniteElementType;

    __numberOfDOFPerCell = FiniteElementType::numberOfDegreesOfFreedom;
    __dofNumber.resize(mesh.numberOfCells()*FiniteElementType::numberOfDegreesOfFreedom);
    // fills the correspondance table with wrong values
    __dofNumber = std::numeric_limits<size_t>::max();

    const Connectivity<MeshType>&
      connectivity = mesh.connectivity();

#warning SPECIFIC TO Q2
    fferr(0) << __FILE__ << ':' << __LINE__
	     << "### SPECIFIC TO Q2 ###\n";

    const size_t nbDOF
      = FiniteElementType::numberOfVertexDegreesOfFreedom
      * connectivity.numberOfVertices()
      + FiniteElementType::numberOfEdgeDegreesOfFreedom
      * connectivity.numberOfEdges()
      +  FiniteElementType::numberOfFaceDegreesOfFreedom
      *connectivity.numberOfFaces()
      +  FiniteElementType::numberOfVolumeDegreesOfFreedom
      *connectivity.numberOfCells();

    __positions.resize(nbDOF);

#warning THIS NUMBERING IS BAD USE BETTER ONE IN THE FUTURE
    size_t begin = 0;
    size_t end = 0;

    // vertices
    if (FiniteElementType::numberOfVertexDegreesOfFreedom > 0) {
      begin = end;
      end += connectivity.numberOfVertices();
      for (size_t i=begin; i < end; ++i) {
	__positions[i] = mesh.vertex(i);
      }
      for (size_t i=0; i<mesh.numberOfCells(); ++i) {
	const CellType& cell = mesh.cell(i);
	for (size_t j=0; j<CellType::NumberOfVertices; ++j) {
	  const size_t vertexNumber = mesh.vertexNumber(cell(j));
	  __dofNumber[i*FiniteElementType::numberOfDegreesOfFreedom+j]
	    = vertexNumber;
	}
      }
    }

    // edges
    if (FiniteElementType::numberOfEdgeDegreesOfFreedom > 0) {
      begin = end;
      end += connectivity.numberOfEdges();
      for (size_t i=begin; i < end; ++i) {
	const Edge& edge = mesh.edge(i-begin);
	__positions[i] = 0.5*(edge(0)+edge(1));
      }

      // Take into account vertices degrees of freedom in numbering
      const size_t inputShift
	= FiniteElementType::numberOfVertexDegreesOfFreedom
	* CellType::NumberOfVertices;
      const size_t outputShift
	= mesh.numberOfVertices()
	* FiniteElementType::numberOfVertexDegreesOfFreedom;

      for (size_t i=0; i<mesh.numberOfCells(); ++i) {
	const CellType& cell = mesh.cell(i);
	const typename Connectivity<MeshType>::CellToEdgesType&
	  cellEdges = connectivity.edges(cell);
	for (size_t j=0; j<CellType::NumberOfEdges; ++j) {
	  const Edge& edge = *(cellEdges[j]);
	  const size_t edgeNumber = mesh.edgeNumber(edge);
	  __dofNumber[i*FiniteElementType::numberOfDegreesOfFreedom+inputShift+j]
	    = edgeNumber + outputShift;
	}
      }
    }

    // faces
    if (FiniteElementType::numberOfFaceDegreesOfFreedom > 0) {
      begin = end;
      end += connectivity.numberOfFaces();
      for (size_t i=begin; i < end; ++i) {
	typedef typename MeshType::CellType::FaceType FaceType;

	const FaceType& face = mesh.face(i-begin);
	__positions[i] = 0;
	for (size_t j=0; j<FaceType::NumberOfVertices; ++j) {
	  __positions[i] += face(j);
	}
	__positions[i] *= 1./FaceType::NumberOfVertices;
      }

      // Take into account vertices and edges degrees of freedom in
      // numbering
      const size_t inputShift
	= FiniteElementType::numberOfVertexDegreesOfFreedom
	* CellType::NumberOfVertices
	+ FiniteElementType::numberOfEdgeDegreesOfFreedom
	* CellType::NumberOfEdges;
      const size_t outputShift
	= mesh.numberOfVertices()
	* FiniteElementType::numberOfVertexDegreesOfFreedom
	+ mesh.numberOfEdges()
	* FiniteElementType::numberOfEdgeDegreesOfFreedom;

      for (size_t i=0; i<mesh.numberOfCells(); ++i) {
	const CellType& cell = mesh.cell(i);
	const typename Connectivity<MeshType>::CellToFacesType&
	  cellFaces = connectivity.faces(cell);
	for (size_t j=0; j<CellType::NumberOfFaces; ++j) {
	  const typename CellType::FaceType& face = *(cellFaces[j]);
	  const size_t faceNumber = mesh.faceNumber(face);
	  __dofNumber[i*FiniteElementType::numberOfDegreesOfFreedom+inputShift+j]
	    = faceNumber + outputShift;
	}
      }
    }

    // cells
    if (FiniteElementType::numberOfVolumeDegreesOfFreedom > 0) {
      begin = end;
      end += connectivity.numberOfCells();
      size_t i = begin;
      for (typename MeshType::const_iterator icell(mesh);
	   not(icell.end()); ++icell) {
	const typename MeshType::CellType& cell = *icell;
	TinyVector<3, real_t> position = 0;
	for (size_t l = 0; l<MeshType::CellType::NumberOfVertices; ++l) {
	  position += cell(l);
	}
	position /= MeshType::CellType::NumberOfVertices;
	__positions[i] = position;
	++i;
      }
      assert(end == i);

      // Take into account vertices, edges and face degrees of freedom
      // in numbering
      const size_t inputShift
	= FiniteElementType::numberOfVertexDegreesOfFreedom
	* CellType::NumberOfVertices
	+ FiniteElementType::numberOfEdgeDegreesOfFreedom
	* CellType::NumberOfEdges
	+ FiniteElementType::numberOfFaceDegreesOfFreedom
	* CellType::NumberOfFaces;
      const size_t outputShift
	= mesh.numberOfVertices()
	* FiniteElementType::numberOfVertexDegreesOfFreedom
	+ mesh.numberOfEdges()
	* FiniteElementType::numberOfEdgeDegreesOfFreedom
	+ mesh.numberOfFaces()
	* FiniteElementType::numberOfFaceDegreesOfFreedom;

      for (size_t i=0; i<mesh.numberOfCells(); ++i) {
	__dofNumber[i*FiniteElementType::numberOfDegreesOfFreedom+inputShift]
	  = i + outputShift;
      }

    }
  }

  ~DegreeOfFreedomPositionsSet()
  {
    ;
  }
};

#endif // DEGREE_OF_FREEDOM_POSITIONS_SET_HPP
