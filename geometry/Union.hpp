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


// This class provides a toolkit to manipulate Unions. It inherits
// from the Shape class.

#ifndef UNION_HPP
#define UNION_HPP

#include <Object.hpp>

/*!
  \class Union

  This is the class which defines a Virtual Reality set operation: the \a union.

  \author Stéphane Del Pino.
*/
class Union
  : public Shape
{
private:
  //! The list of Shapes contained in the union.
  std::vector<ReferenceCounting<Shape> > __shape;

  //! Returns \p true if the point \a p is inside the Union.
  inline const bool inShape (const TinyVector<3>& p) const;

  //! Prints the Union informations using the stream \a s.
  std::ostream& put(std::ostream& s) const;

  /*!
    Compute the distance to the face of the Union.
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
    point of the surface of the Union to a given \a \em V and which norm is
    1. If W is not on an edge or a corner WV is the external normal to the
    Union.
  */
  inline const TinyVector<3> normal(const Vertex& V) const;

  //! Adds the Object \a O inside the Union.
  inline void AddObject(const Object& O);

  //! Adds the Shape \a S inside the Union.
  inline void AddObject(ReferenceCounting<Shape> S);

  //! Returns the Number of Objects contained in the Union.
  inline const size_t NbObjects() const
  {
    return __shape.size();
  }

  //! Default constructor.
  Union();

  //! Constructs and Union using an Object \a O.
  Union(const Object& O);

  //! Copy constructor.
  Union(const Union& U);

  //! Destructor.
  ~Union()
  {
    ;
  }

};

//! Adds the Object \a O inside the Union.
void Union::AddObject(const Object& O)
{
  __shape.push_back(O.shape());
}

//! Adds the Shape \a S inside the Union.
void Union::AddObject(ReferenceCounting<Shape> S)
{
  __shape.push_back(S);
}

//! Returns \p true if the point \a p is inside the Union.
inline const bool Union::inShape (const TinyVector<3>& p) const
{
  for (size_t i=0; i<NbObjects(); i++) {
    if(((*__shape[i]).inside(p))) {
      return true;
    }
  }

  return false;
}

/*!  Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
  point of the surface of the Union to a given \a \em V and which norm is
  1. If W is not on an edge or a corner WV is the external normal to the
  Union.
  \warning not implemented.
*/
inline const TinyVector<3> Union::normal(const Vertex& V) const
{
  fferr(2) << __FILE__ << ':' << __LINE__
	   << ':' << "Not implemented\n";
  std::exit(1);
  return V;
}


#endif // UNION_HPP

