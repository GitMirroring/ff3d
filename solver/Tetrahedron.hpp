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


#ifndef TETRAHEDRON_HPP
#define TETRAHEDRON_HPP

/**
 * @file   Tetrahedron.hpp
 * @author Stephane Del Pino
 * @date   Tue Feb 11 09:31:08 2003
 * 
 * @brief  Describes Tetrahedron (using 4 vertices)
 * 
 * 
 */


#include <Cell.hpp>
#include <Triangle.hpp>

class Tetrahedron
  : public Cell
{
public:
  enum {
    NumberOfVertices   = 4,	/**< number of vertices */
    NumberOfNeighbours = 4,	/**< number of neighbours */
    NumberOfFaces      = 4,	/**< number of faces */
    NumberOfEdges      = 6	/**< number of edges */
  };

  typedef Triangle BorderType;

  virtual Cell::Type type() const
  {
    return Cell::tetrahedron;
  }


  //! Number of Vertices.
  size_t numberOfVertices() const
  {
    return NumberOfVertices;
  }

  //! Number of Edges.
  const size_t numberOfEdges() const
  {
    return NumberOfEdges;
  }

  //! equals two Hexahedrons.
  const Tetrahedron& operator=(const Tetrahedron& T)
  {
    for (size_t i=0; i<NumberOfVertices; ++i)
      __vertices[i] = T.__vertices[i];

    __volume = T.__volume;
    return *this;
  }

  //! Default constructor does nothing but reserving memory
  Tetrahedron()
    : Cell(Tetrahedron::NumberOfVertices)
  {
    ;
  }

  Tetrahedron(Vertex& x0,
	      Vertex& x1,
	      Vertex& x2,
	      Vertex& x3,
	      const size_t& ref = 0);

  ~Tetrahedron()
  {
    ;
  }

};

#endif // TETRAHEDRON_HPP

