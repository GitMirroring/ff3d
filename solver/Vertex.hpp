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

// This class provides tools to manipulate vertices living in R^3.

#ifndef VERTEX_HPP
#define VERTEX_HPP

#include <TinyVector.hpp>
#include <TinyMatrix.hpp>

#include <cassert>

#include <StreamCenter.hpp>

/**
 * @file   Vertex.hpp
 * @author Stephane Del Pino
 * @date   Wed Jun 19 17:38:10 2002
 * 
 * @brief  Vertices management
 * 
 * @warning Check ReferenceCounting cost
 */

class Vertex
{
 private:
  //! The Vertex coordinates.
  TinyVector<3> __x;

  //! The Vertex reference.
  size_t __reference;
 public:
  /*! Read-only acces to TinyVector<3> of coordinates.
    \todo Change the name of this member.
   */
  inline const TinyVector<3>& Vector3() const
  {
    return __x;
  }

  /*! Acces to TinyVector<3> of coordinates.
    \todo Change the name of this member.
  */
  inline TinyVector<3>& Vector3()
  {
    return __x;
  }

  //! Acces to the coordinate \a i.
  inline real_t& operator[](const int& i)
  {
    return __x[i];
  }

  //! Read-only acces to the coordinate \a i.
  inline const real_t& operator[](const int& i) const
  {
    return __x[i];
  }

  /*! Compares to the Vertex \a V.
    \returns \p true if the two vertices \b are the same (got same address).
  */
  inline const bool operator == (const Vertex& V) const
  {
    return (&V == this);
  }

  //! Affectes the Vertex \a V.
  inline const Vertex& operator = (const Vertex& V)
  {
    for (int i=0; i<3; i++)
      __x[i] = V.__x[i];
    __reference = V.__reference;
    return (*this);
  }

  /*! Computes the Vertex which coordinates are the sum of two vertices
    coordinates.
    \warning should use \p TinyVector<3>'s operator +=.
   */
  inline Vertex operator + (const Vertex& V) const
  {
    Vertex W(*this);
    for (int i=0; i<3; i++)
      W.__x[i] += V.__x[i];
    return W;
  }

  /*! Computes the Vertex which coordinates which is the result of translation
    along the \p TinyVector<3> \a V.
    \warning should use \p TinyVector<3>'s operator +=.
   */
  inline Vertex operator + (const TinyVector<3>& V) const
  {
    Vertex W(*this);
    for (int i=0; i<3; i++)
      W.__x[i] += V[i];
    return W;
  }

  /*! Computes the Vertex which coordinates which is the result of translation
    along the \p TinyVector<3>  -\a V.
    \warning should use \p TinyVector<3>'s operator -=.
   */
  inline Vertex operator - (const TinyVector<3>& V) const
  {
    Vertex W(*this);
    for (int i=0; i<3; i++)
      W.__x[i] -= V[i];
    return W;
  }

  //! Access to the first coordinate of the Vertex.
  inline real_t& X()
  {
    return __x[0];
  }

  //! Access to the second coordinate of the Vertex.
  inline real_t& Y()
  {
    return __x[1];
  }

  //! Access to the third coordinate of the Vertex.
  inline real_t& Z()
  {
    return __x[2];
  }

  //! Read-only access to the first coordinate of the Vertex.
  inline const real_t& X() const
  {
    return __x[0];
  }

  //! Read-only access to the second coordinate of the Vertex.
  inline const real_t& Y() const
  {
    return __x[1];
  }

  //! Read-only access to the third coordinate of the Vertex.
  inline const real_t& Z() const
  {
    return __x[2];
  }

  //! Access to the reference of the Vertex.
  inline size_t& Ref()
  {
    return __reference;
  }

  //! Read-only access to the reference of the Vertex.
  inline const size_t& Ref() const
  {
    return __reference;
  }

  /*! Constructs the Vertex whose coordinates are (\a X, \a Y, \a Z)
    and without precising references
   */
  Vertex()
    : __x(0,0,0),
      __reference(0)
  {
    ;
  }

  /*! Constructs the Vertex whose coordinates are (\a X, \a Y, \a Z)
    and without precising references
   */
  Vertex(const real_t& X, const real_t& Y, const real_t& Z)
    : __x(X,Y,Z),
      __reference(0)
  {
    ;
  }

  /*! Constructs the Vertex whose coordinates are (\a X, \a Y, \a Z) and whose
    reference is \a Ref.
   */
  Vertex(const real_t& X, const real_t& Y, const real_t& Z,
	 const size_t& reference)
    : __x(X,Y,Z),
      __reference(reference)
  {
    ;
  }

  /*! Constructs the Vertex whose coordinates are given using the \p
    TinyVector<3> \a X without precising references
   */
  Vertex(const TinyVector<3> X)
    : __x(X),
      __reference(0)
  {
    ;
  }

  /*! Constructs the Vertex whose coordinates are given using the \p
    TinyVector<3> \a X and whose reference is \a Ref.
   */
  Vertex(const TinyVector<3> X,
	 const size_t& reference)
    : __x(X),
      __reference(reference)
  {
    ;
  }

  //! Copy constructor.
  Vertex(const Vertex& V)
    : __x(V.__x),
      __reference(V.__reference)
  {
    ;
  }

  //! Destructor.
  ~Vertex()
  {
    ;
  }

  //! Computes the Euclidean distance to the Vertex \a v.
  inline const real_t distance(const Vertex& v) const
  {
    return std::sqrt((v.X()-X())*(v.X()-X())
		     +(v.Y()-Y())*(v.Y()-Y())
		     +(v.Z()-Z())*(v.Z()-Z()));
  }

  //! Computes the square to the Euclidean distance to the Vertex \a v.
  inline const real_t distance2(const Vertex& v) const
  {
    return ((v.X()-X())*(v.X()-X())
	    +(v.Y()-Y())*(v.Y()-Y())
	    +(v.Z()-Z())*(v.Z()-Z()));
  }

  //! Computes the square to the Euclidean distance to the TinyVector<3> \a v.
  inline const real_t distance2(const TinyVector<3>& v) const
  {
    return ((v[0]-X())*(v[0]-X())
	    +(v[1]-Y())*(v[1]-Y())
	    +(v[2]-Z())*(v[2]-Z()));
  }
  /*! Computes TinyMatrix<3,3> Vertex product.
    \todo remove this from the class since it has no sens in term of Vertex.
   */
  friend Vertex operator*(const TinyMatrix<3,3>& M, const Vertex& V)
  {
    Vertex W;
    for (int i=0; i<3; i++)
      for (int j=0; j<3; j++) {
	W[i] += M(i,j) * V[j];
      }
    return W;
  }

  //! Prints the Vertex \a v to the \p std::ostream \a os.
  friend std::ostream& operator<< (std::ostream& os,
				   const Vertex& v);
};


#endif // VERTEX_HPP





