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

#ifndef MESH_EXTRACTOR_HPP
#define MESH_EXTRACTOR_HPP

#include <ReferenceCounting.hpp>
#include <CellDuplicator.hpp>

#include <set>

/**
 * @file   MeshExtractor.hpp
 * @author Stephane Del Pino
 * @date   Sat Sep 13 16:55:56 2003
 * 
 * @brief Extracts sub-meshes from a given one using elements
 * reference
 * 
 */
template <typename MeshType>
class MeshExtractor
{
private:
  const MeshType& __originalMesh; /**< The original mesh */

public:
  /** 
   * Returns a sub-mesh composed of given references
   * 
   * @param referenceNumber the reference of elements to extract
   * 
   * @return the sub-mesh
   */
  MeshType*
  operator()(const size_t& referenceNumber) const
  {
    typedef typename MeshType::ElementsGeometry CellType;

    typedef typename CellDuplicator<CellType>::Translation Translation;
    Translation verticesTranslation;

    std::set<size_t> keptCells;

    for (typename MeshType::const_iterator icell = __originalMesh.begin();
	 icell != __originalMesh.end(); ++icell) {
      const CellType& cell = *icell;
      if (cell.reference()==referenceNumber) {
	keptCells.insert(__originalMesh.cellNumber(cell));
	for (size_t i = 0; i < CellType::NumberOfVertices; ++i) {
	  if (verticesTranslation.find(&cell(i)) == verticesTranslation.end()) {
	    const size_t vertexNumber = verticesTranslation.size();
	    verticesTranslation[&cell(i)] = vertexNumber;
	  }
	}
      }
    }

    ReferenceCounting<VerticesSet> pVertices
      = new VerticesSet(verticesTranslation.size());
    VerticesSet& vertices = *pVertices;

    size_t l = 0;
    size_t number = verticesTranslation.size();
    for(typename Translation::const_iterator i = verticesTranslation.begin();
	i != verticesTranslation.end(); ++i) {
      vertices[i->second] = *(i->first);
    }

    ReferenceCounting<Vector<CellType> > pCellList
      = new Vector<CellType>(keptCells.size());

    Vector<CellType>& cellList = *pCellList;

    size_t n=0;
    for (std::set<size_t>::const_iterator i = keptCells.begin();
	 i != keptCells.end(); ++i, ++n) {
      const CellType& cell = __originalMesh.cell(*i);
      cellList[n] = CellDuplicator<CellType>(cell, verticesTranslation, vertices);
    }
    return new MeshType(pVertices, pCellList);
  }

  /** 
   * Creates a MeshExtrator using a given \a m mesh
   * 
   * @param m the given mesh
   */
  MeshExtractor(const MeshType& m)
    : __originalMesh(m)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param m a given MeshExtractor
   */
  MeshExtractor(const MeshExtractor& m)
    : __originalMesh(m.__originalMesh)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~MeshExtractor()
  {
    ;
  }
};

#endif // MESH_EXTRACTOR_HPP
