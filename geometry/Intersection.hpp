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


#ifndef INTERSECTION_HPP
#define INTERSECTION_HPP

#include <Object.hpp>

/*!  \class Intersection

  This is the class which defines a Virtual Reality set operation: the \a intersection.

  \author Stéphane Del Pino.
*/

class Intersection : public Shape
{
private:
  //! The list of Objects contained in the intersection.
  std::vector<ReferenceCounting<Shape> > __shape;

  //! Returns \p true if the point \a p is inside the Intersection.
  inline const bool inShape (const TinyVector<3>& p) const;

  //! Prints the Intersection informations using the stream \a s.
  std::ostream& put(std::ostream& s) const;

  /*!
    Compute the distance to the face of the Intersection.
    \warning Not implemented.
  */
  inline const TinyVector<3> _distance(const Vertex& V) const
  {
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);
    return V;
  };

public:

  /*!
    Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
    point of the surface of the Intersection to a given \a \em V and which norm is
    1. If W is not on an edge or a corner WV is the external normal to the
    Intersection.
  */
  inline const TinyVector<3> normal(const Vertex& V) const;

  //! Adds the Object \a O inside the Intersection.
  inline void AddObject(const Object& O);

  //! Adds the Shape \a S inside the Intersection.
  inline void AddObject(ReferenceCounting<Shape> S);

  //! Returns the Number of Objects contained in the Intersection.
  inline const size_t NbObjects() const
  {
    return __shape.size();
  }

  //! Default constructor.
  Intersection();

  //! Constructs and Intersection using an Object \a O.
  Intersection(const Object& O);

  //! Copy constructor.
  Intersection(const Intersection& U);

  //! Destructor.
  ~Intersection()
  {
    ;
  }

};

//! Adds the Object \a O inside the Intersection.
void Intersection::AddObject(const Object& O)
{
  __shape.push_back(O.shape());
}

//! Adds the Shape \a S inside the Intersection.
void Intersection::AddObject(ReferenceCounting<Shape> s)
{
  __shape.push_back(s);
}

//! Returns \p true if the point \a p is inside the Intersection.
inline const bool Intersection::inShape (const TinyVector<3>& p) const
{
  for (size_t i=0; i<NbObjects(); i++) {
    if (!((*__shape[i]).inside(p)))
      return false;
  }

  return true;
}

/*!  Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
  point of the surface of the Intersection to a given \a \em V and which norm is
  1. If W is not on an edge or a corner WV is the external normal to the
  Intersection.
  \warning not implemented.
*/
inline const TinyVector<3> Intersection::normal(const Vertex& V) const
{
  fferr(2) << __FILE__ << ':' << __LINE__
	   << ':' << "Not implemented\n";
  std::exit(1);
  return V;
}


#endif // INTERSECTION_HPP

