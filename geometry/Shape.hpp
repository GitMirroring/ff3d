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


#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <ReferenceCounting.hpp>

#include <Transform.hpp>

#include <string>
#include <vector>

/*!
  \class Shape
  This virtual class allow to manipulate shapes (primitives and set operations).

  \author Stéphane Del Pino.
*/
class Shape
{
public:
  /*!
    \enum ShapeType
    This is the list of identifiers used for shapes.
    Identifiers are mean to be explicit ...
    \li union_ is used instead of 'union' because 'union' is a C++ keyword.
    \li not_ is used instead of 'not' because 'not' is a C++ keyword.
  */
  enum ShapeType { 
    sphere,   // primitives
    cylinder,
    cone,
    cube,
    plane,
    torus,
    union_,    
    difference,
    intersection,
    not_
  };


protected:

  //! This member contains the Shape type information
  const ShapeType __stype;

  /*!
      This is a vector of pointers on Transformation. Many transformations
      can be applied on one shape.
   */
  std::vector<ReferenceCounting<Transform> > __trans;

  //! Returns true if TinyVector<3> v is IN the PRIMITIVE shape.
  virtual inline const bool inShape(const TinyVector<3>& v) const = 0;

  /*! Return overloaded output.
    \todo remove this method and make operator << virtual.
  */
  virtual std::ostream& put(std::ostream& s) const = 0;

  /*! Returns the distance to the Surface of the object from point \a p.
    \warning this is not pure virtual since its might be removed.
   */
  virtual inline const TinyVector<3> _distance(const TinyVector<3>& p) const
  {
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);
    return p;
  }

public:
  //! Returns \p true if the Vertex \a v is inside the Shape.
  const inline bool inside(const Vertex& v) const
  {
    const TinyVector<3>& w = v.Vector3();
    return (inside(w));
  }

  //! Returns \p true if the point \a p is inside the Shape.
  const inline bool inside(const TinyVector<3>& v) const
  {
    TinyVector<3> w = v;
    for (size_t i = nbTransform()-1; i<nbTransform(); --i)
      w = inverseTransform(i, w);
    return (inShape(w));
  }

  /*! Prints the type name of the Shape into a std::string.
    \warning keep or remove this method?
   */
  const std::string typeName() const;

  //! Returns the type of the shape.
  inline const ShapeType& type() const;

  //! returns the number of Transform applied to the Shape.
  inline const size_t nbTransform() const;

  //! Adds the transformation \a T to the Shape.
  void setTransform(const Transform& T);

  //! Applies invert of transformation \a i to the point \a P.
  inline TinyVector<3>& inverseTransform(const size_t& i,
					 TinyVector<3>& P) const;

  //! Outputs the Shape \a S to the stream \a os.
  friend std::ostream& operator << (std::ostream& os,
				    const Shape& s);

  //! Builds the transformations vector using informations stored in \a trans.
  void parseTransform(const parsetrans& trans);

  /*! Computes the distance from the point \a P to the surface of the Shape.
    \todo Use cont TinyVector<3>& instead of const Vertex& ...
   */
  inline const real_t distance(const Vertex& P) const
  {
    TinyVector<3> w = P.Vector3();

    for (size_t i=0; i<nbTransform(); i++)
      w = (*__trans[i]).inverse(w);
 
    return Norm(_distance(w));
  }

  /*! Computes the normal vector to the surface of the Shape passing by the
    point \a P.
    \todo Use cont TinyVector<3>& instead of const Vertex& ...
   */
  virtual inline const TinyVector<3> normal(const Vertex& V) const = 0;

  //! Constructs a Shape for a given type \a T.
  Shape(const ShapeType& T)
    : __stype(T)
  {
    ;
  }

  //! Copy constructor
  Shape(const Shape& S)
    : __stype(S.__stype),
      __trans(S.__trans)
  {
    ;
  }

  //! Destructor.
  virtual ~Shape()
  {
    ;
  }
};

//! Returns the type of the shape.
const Shape::ShapeType& Shape::type() const
{ 
  return __stype;
}

//! returns the number of Transform applied to the Shape.
const size_t Shape::nbTransform() const
{
  return __trans.size();
}


//! Applies invert of transformation \a i to the point \a P.
inline TinyVector<3>& Shape::inverseTransform(const size_t& i,
					      TinyVector<3>& P) const
{
  return (*__trans[i]).inverse(P);
}


#endif // SHAPE_HPP

