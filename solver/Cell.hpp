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


#ifndef _CELL_HPP_
#define _CELL_HPP_

#include <Vertex.hpp>
 
/**
 * @file   Cell.hpp
 * @author Stephane Del Pino
 * @date   Sun Jun 15 19:49:43 2003
 * 
 * @brief  This class describes 3D Mesh cells.
 * 
 * 
 */
class Cell {
public:
  enum Type {
    hexahedron,
    cartesianHexahedron,
    hexahedronByEdge,
    tetrahedron,
    triangle3d,
    quadrangle3d
  };

protected:
  //! Reference of the Cell
  int __reference;

  //! Volume or surface of the cell
  real_t __volume;

  //! Pointers on vertices of the cell
  Vertex** __vertices;

public:
  //! Returns the value of the volume. (read only)
  inline const real_t volume() const
  {
    return __volume;
  }

  /** 
   * Replaces
   * 
   * @param v0 
   * @param v1 
   */
  inline void replace(Vertex* v0, Vertex* v1)
  {
    ffout(0) << *v0 << " -> " << *v1 << '\n';
    for (size_t i = 0; i<numberOfVertices(); ++i) {
      if (__vertices[i] == v0) {
	__vertices[i] = v1;
	return;
      }
      fferr(0) << __FILE__ << ':' << __LINE__ << ':' << *v1 << " was not found!\n";
      //      std::exit(1);
    }
  }

  //! Number of Vertices.
  virtual const size_t numberOfVertices() const = 0;

  //! Number of Vertices.
  virtual const Cell::Type type() const = 0;

  //! Read-only access to the reference of the Cell.
  inline const int& reference() const
  {
    return __reference;
  }

  //! Access to the reference of the Cell.
  inline int& reference()
  {
    return __reference;
  }

  //! Access to the ith Vertex of the Cell.
  inline Vertex& operator () (const size_t i)
  {
    assert (i<numberOfVertices());
    return *__vertices[i];
  }

  //! Read-only access to the ith Vertex of the Cell.
  inline const Vertex& operator () (const size_t i) const
  {
    assert (i<numberOfVertices());
    return *(__vertices[i]);
  }

  const Cell& operator=(const Cell& C)
  {
    __reference = C.__reference;
    __volume = C.__volume;

    for (size_t i=0; i<C.numberOfVertices(); ++i)
      __vertices[i] = C.__vertices[i];

    return *this;
  }

  //! Default Constructor
  Cell(const size_t nbV)
    : __reference(0),
      __volume(0)
  {
    assert(nbV > 0);
    __vertices = new Vertex*[nbV];
  }

  //! Default Constructor
  Cell(const size_t nbV, const size_t reference)
    : __reference(reference),
      __volume(0)
  {
    assert(nbV > 0);
    __vertices = new Vertex*[nbV];
  }

  //! Copy constructor.
  Cell(const Cell& C)
    : __reference(C.__reference),
      __volume(C.__volume)
  {
    __vertices = new Vertex*[C.numberOfVertices()];
    for (size_t i=0; i<C.numberOfVertices(); ++i)
      __vertices[i] = C.__vertices[i];
  }

  //! Destructor.
  virtual ~Cell()
  {
    delete [] __vertices;
  }
};

#endif // _CELL_HPP_

