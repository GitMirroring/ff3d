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


#ifndef _NOT_HPP_
#define _NOT_HPP_


#include <Shape.hpp>
#include <Object.hpp>

/*!  \class Not

  This is the class which defines a Virtual Reality set operation: the \p not.

  \author Stéphane Del Pino.
*/
class Not
  : public Shape
{
private:
  //! The Shape on which the \p not is applied.
  ReferenceCounting<Shape> __shape;

  //! Returns \p true is the point \a p is \b not in the Object \a o.
  inline const bool inShape (const TinyVector<3>& p) const;

  //! Prints the Union informations using the stream \a s.
  std::ostream& put(std::ostream& s) const;

  /*!
    Compute the distance to the face of the Not.
    \warning Not implemented.
  */
  inline const TinyVector<3> _distance(const Vertex& V) const
  {
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);
    return TinyVector<3>(0);
  };

public:

  /*!
    Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
    point of the surface of the Not to a given \a \em V and which norm is
    1. If W is not on an edge or a corner WV is the external normal to the
    Not.
  */
  inline const TinyVector<3> normal(const Vertex& V) const;

  //! Constructs the Not for a given Object \a o.
  Not(ReferenceCounting<Shape> s)
    : Shape(not_),
      __shape(s)
  {
    ;
  }

  //! Copy constructor.
  Not(const Not& N)
    : Shape(N),
      __shape(N.__shape)
  {
    ;
  }

  //! Destructor.
  ~Not()
  {
    ;
  }

};

/*! Returns \p true if the point \a p is inside the Not (ie: if the point \a p
  is \b not inside the Shape \p __shape).
*/
inline const bool Not::inShape (const TinyVector<3>& p) const
{
  return (! (*__shape).inside(p));
}

/*!
  Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
  point of the surface of the Not to a given \a \em V and which norm is
  1. If W is not on an edge or a corner WV is the external normal to the
  Not.
*/
inline const TinyVector<3> Not::normal(const Vertex& V) const
{
  return (- (*__shape).normal(V));
}


#endif // _NOT_HPP_

