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


// This class provides a toolkit to manipulate Cones. It inherits from the
// Shape class.

#ifndef CONE_HPP
#define CONE_HPP

#include <Shape.hpp>
#include <Index.hpp>
/*!
  \class Cone
  This is the class which defines a Virtual Reality Cone.

  \author Stéphane Del Pino.
*/
class Cone
  : public Shape
{
private:
  //! Two faces centers of the cone:
  Vertex __center1;
  Vertex __center2; 

  TinyVector<3> __axisVector;
  real_t __height;

  //! The two radius of the cone:
  real_t __radius1;
  real_t __radius2;

  //! returns true if the point \a p is inside the shape.
  inline const bool inShape(const TinyVector<3>& p) const;

  /*!
    Compute the distance to the face of the cone.
    \warning Should verify that it works for poinst inside the Cone.
  */
  inline const TinyVector<3> _distance(const TinyVector<3>& V) const;

  //! Prints the Cone informations using the stream \a s.
  std::ostream& put(std::ostream& s) const;

public:

  //! Copies the Cone \a C.
  const Cone& operator = (const Cone& C);

  /*!
    Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
    point of the surface of the Cone to a given \a \em V and which norm is
    1. If W is not on an edge or a corner WV is the external normal to the
    Cone.
  */
  inline const TinyVector<3> normal(const Vertex& V) const;

  //! Builds a Cone based on vertices \a a and \a b
  Cone(const Vertex& a, const Vertex& b, const real_t r1, real_t r2);

  //! Default constructor.
  Cone();

  //! Copy constructor.
  Cone(const Cone& C);

  //! Destructor.
  ~Cone()
  {
    ;
  }
};

//! Returns true if the point \a p is inside the Cone.
inline const bool Cone::inShape(const TinyVector<3>& p) const
{
  TinyVector<3> c1p = p - __center1.Vector3();

  const real_t alpha = __axisVector*c1p / __height;

  if (alpha<0)
    return false;
  if (alpha>__height)
    return false;

  const real_t h = std::sqrt(c1p*c1p - alpha*alpha);

  if (h<std::abs(alpha/__height*__radius2 + (1-alpha/__height)*__radius1))
    return true;
  else
    return false;
}

/*!
  Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
  point of the surface of the Cone to a given \a \em V and which norm is
  1. If W is not on an edge or a corner WV is the external normal to the
  Cone.
*/
inline const TinyVector<3> Cone::normal(const Vertex& W) const
{
  fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
  std::exit(1);
  return W;
}


/*!
  Compute the distance to the face of the cone.
  \warning Should verify that it works for poinst inside the Cone.
*/
inline const TinyVector<3> Cone::_distance(const TinyVector<3>& W) const
{
  fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
  std::exit(1);
  return W;
}

#endif // CONE_HPP

