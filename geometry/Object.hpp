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

// This class is defined to allow the use of Objects. Objects are
// made of Shapes which have caracteristics like Boundary Conditions, ...

#ifndef OBJECT_HPP
#define OBJECT_HPP

#include <Shape.hpp>
#include <ReferenceCounting.hpp>

/*!
  \class Object
  This class links a Shape and a reference.

  \author Stéphane Del Pino.
 */
class Object
{
private:
  /// A pointer to a Shape \a s.
  ReferenceCounting<Shape> __shape;

  /// The reference of the Object \a ref.
  TinyVector<3> __reference;

public:

  /// Read-only access function to the reference \a ref.
  const TinyVector<3>& reference() const
  {
    return __reference;
  }

  /// Read-only access function to the Shape \a s.
  inline const ReferenceCounting<Shape> shape() const
  {
    return __shape;
  }


  /// Returns the Shape type.
  inline const Shape::ShapeType& shapeType() const
  {
    return (*__shape).type();
  }

  /// Returns \p true if the Vertex \a V is in the Object Shape.
  inline const bool inside(const Vertex& V) const
  {
    return (*__shape).inside(V);
  }

  /// Returns \p true if the Vertex \a V is in the Object Shape.
  inline const bool inside(const TinyVector<3>& P) const
  {
    return (*__shape).inside(P);
  }


  /** Returns the unary normal to the Ojects's Shape passing by \a V.
   * \todo REMOVE THIS FUNCTION !
   */
  inline const TinyVector<3> normal(const Vertex& V) const
  {
    return (*__shape).normal(V);
  }

  /// Constructs an Object using the Shape \a S and the reference \a ref.
  Object(ReferenceCounting<Shape> s, const TinyVector<3>& ref)
    : __shape(s),
      __reference(ref)
  {
    ;
  }

  /// Copy Constuctor
  Object(const Object& O)
    : __shape(O.__shape),
      __reference(O.__reference)
  {
    ;
  }

  ~Object()
  {
    ;
  }
};

#endif // OBJECT_HPP

