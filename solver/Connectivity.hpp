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

#ifndef CONNECTIVITY_HPP
#define CONNECTIVITY_HPP

/**
 * @file   Connectivity.hpp
 * @author Stephane Del Pino
 * @date   Thu Jan 16 18:32:19 2003
 * 
 * @brief  face connectivity of elements
 * 
 * 
 */

#include <Vector.hpp>
#include <TinyVector.hpp>

template<typename MeshType>
class Connectivity
{
private:
  const MeshType& __mesh;

public:
  typedef typename MeshType::ElementGeometry CellType;
  typedef TinyVector<CellType::NumberOfNeighbours,
		     const CellType*> ElementConnectivityType;

private:
  Vector<ElementConnectivityType> __elementToElementConnections;

public:

  const ElementConnectivityType& elements(const CellType& c) const
  {
    return __elementToElementConnections[__mesh.cellNumber(c)];
  }

  ElementConnectivityType& elements(const CellType& c)
  {
    return __elementToElementConnections[__mesh.cellNumber(c)];
  }

  Connectivity(const MeshType& mesh)
    : __mesh(mesh),
      __elementToElementConnections(__mesh.numberOfCells())
  {
    ;
  }

  Connectivity(const Connectivity& c)
    : __mesh(c.__mesh),
      __elementToElementConnections(c)
  {
    ;
  }

  ~Connectivity()
  {
    ;
  }
};

#endif // CONNECTIVITY_HPP
