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


#ifndef LINE_HPP
#define LINE_HPP

#include <Vertex.hpp>
#include <utility>

/*!
  \class Edge
*/

/**
 * @file   Edge.hpp
 * @author Stephane Del Pino
 * @date   Sun Jun 15 20:15:23 2003
 * 
 * @brief  This class provides a Edge description.
 * 
 * This class provides a Edge description.  A Edge is defined by 2
 * vertices and a reference.
 *
 * @todo This class is really hugly should rework it a lot!
 */

class Edge
{
public:
  enum {
    NumberOfVertices = 2
  };

  typedef std::pair<Vertex*, Vertex*> Pair;
private:
  //! An edge is defined by two vertices.
  Edge::Pair vp;

  //! reference of the Edge.
  int ref;

public:
  //! Returns the reference of the edge.
  const int& Ref() const
  {
    return ref;
  }

  //! Returns the reference of the edge.
  int& Ref()
  {
    return ref;
  }

  //! Returns a Edge Vertex
  inline const Vertex& operator() (int i) const;

  //! Returns true if edges have *only* same *vertices*
  inline const bool operator==(const Edge& e) const;

  //! Tries to implement a sort of order for edges (using the address of vertices)
  inline const bool operator< (const Edge& e) const;

  //! Copies the Edge \a e.
  inline const Edge& operator= (const Edge& e);

  //! Cast to a Edge::Pair
  inline operator Pair()
  {
    return vp;
  }

  //!  Cast to a const Edge::Pair
  inline operator Pair() const
  {
    return vp;
  }

  //! Default constructor.
  Edge()
  {
    ;
  }

  //! Copy constructor.
  Edge(const Edge& E)
    : vp(E.vp),
      ref(E.ref)
  {
    ;
  }

  /*!  Constructs an Edge using the vertices \a v1 and \a v2 and a given
    reference \a ref. If this last argument is not given ref is 0.
  */
  Edge(const Vertex& v1, const Vertex& v2, int r=0)
    : ref(r)
  {
    Vertex* V1 = const_cast<Vertex*>((&v1<&v2) ? &v1 : &v2);
    Vertex* V2 = const_cast<Vertex*>((&v1>&v2) ? &v1 : &v2);
    vp = Pair(V1, V2);
  }

  /*!  Constructs an Edge using the Edge::Pair \a VP and a given
    reference \a ref. If this last argument is not given ref is 0.
    \warning the Edge::Pair ordering is not test assuming that it is correct.
  */
  Edge(const Edge::Pair& VP, int r=0)
    : vp(VP),
      ref(r)
  {
    ;
  }

  //! Destructor.
  ~Edge()
  {
    ;
  }

  //! Outputs the Edge \a e using the stream \a os.
  friend std::ostream& operator << (std::ostream& os,
				    const Edge& e);
};

//! Returns a Edge Vertex
inline const Vertex& Edge::operator () (int i) const
{
  assert ((i>=0)&&(i<2));
  switch(i) {
  case 0:
    return *(vp.first);
  case 1:
    return *(vp.second);
  }
  return *(vp.first); // Never reached
}

/*! Just use vertices pointers for comparison because same edge can be isued
 from 2 different cells.
*/
inline const bool Edge::operator==(const Edge& e) const
{
  return (vp==e.vp);
}

/*! use the address of Vertices to define an order in edges ... The purpose of
  this method is to be able to remove same edges from a list.
*/
inline const bool Edge::operator< (const Edge& e) const
{
  return (vp<e.vp);
}

//! Copies the Edge \a e.
inline const Edge& Edge::operator=(const Edge& e)
{
  vp = e.vp;
  ref = e.ref;

  return *this;
}

#endif // LINE_HPP

