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

// This class provides tools to manipulate vectors of R^3.

#ifndef TINY_VECTOR_HPP
#define TINY_VECTOR_HPP

#include <cassert>
#include <cmath>
#include <typeinfo>

#include <Types.hpp>
#include <StreamCenter.hpp>

#include <system.h>

class Vertex;

/*!
  \class TinyVector

  The aim of this template class if to provide a generic TinyVector type whose template
  argument is the dimension.

  \author Stéphane Del Pino
  \todo use more meta-computing.
  \todo remove Vertex contructor (should provide automatic cast instead).
 */
template <int N, typename T=real_t>
class TinyVector
{
public:
  //! The type of values stored in the TinyVector.
  typedef T ValueType;
private:
  //! TinyVector coordinates.
  T x[N];
public:
  //! Read-only access to the dimension of the TinyVector.
  inline const size_t size() const
  {
    return N;
  }

  //! Access to the \a i th coordinate.
  inline T& operator[](const int& i)
  {
    assert ((i>=0) && (i<N));
    return x[i];
  }

  //! Read-only access to the \a i th coordinate.
  inline const T& operator[](const int& i) const
  {
    assert ((i>=0) && (i<N));
    return x[i];
  }

  //! Operator = overloading.
  inline const TinyVector<N, T>& operator = (const TinyVector<N, T>& V)
  {
    for (int i=0; i<N; i++)
      x[i] = V.x[i];
    return (*this);
  }

  /*! Operator = overloading from a T. Makes all components be 't'.
  */
  inline const TinyVector<N, T>& operator = (const T& t)
  {
    for (int i=0; i<N; i++)
      x[i] = t;
    return (*this);
  }

  //! Returns multiplication by a T2 from the right ...
  template <typename T2>
  inline TinyVector<N, T> operator*(const T2& d) const
  {
    TinyVector<N, T> W;
    for (int i=0; i<N; i++)
      W.x[i] = x[i] * d;
    return W;
  }

  //! Scalar product between 2 TinyVectors.
  template <typename T2>
  inline real_t operator*(const TinyVector<N,T2>& V) const
  {
    assert(typeid(T) == typeid(real_t));
    real_t s=0;
    for (int i=0; i<N; i++)
      s += x[i] * V.x[i];
    return s;
  }

  //! Multiplies the TinyVector by a T on the right
  inline TinyVector<N, T>& operator*=(const T& d)
  {
    for (int i=0; i<N; i++)
      x[i] *= d;
    return (*this);
  }

  //! Multiplies the TinyVector by the inverse of a T on the right
  inline TinyVector<N, T>& operator/=(const T& d)
  {
    for (int i=0; i<N; i++)
      x[i] /= d;
    return (*this);
  }

  //! Returns the difference with an other vector
  inline TinyVector<N, T> operator-(const TinyVector<N, T>& V) const
  {
    TinyVector<N, T> v=0;
    for (int i=0; i<N; i++)
      v[i] = x[i] - V.x[i];
    return v;
  }

  //! Substracts a TinyVector.
  inline TinyVector<N, T>& operator-=(const TinyVector<N, T>& V)
  {
    for (int i=0; i<N; i++)
      x[i] -= V.x[i];
    return (*this);
  }

  //! TinyVector vectorial product.
  inline TinyVector<N, T> operator^(const TinyVector<N, T>& V) const
  {
    TinyVector<N, T> W=0;
    for (int i=0; i<N; i++)
      W[i] += x[(i+1)%N] * V.x[(i+2)%N] - x[(i+2)%N] * V.x[(i+1)%N];
    return W;
  }

  //! Returns the sum with another TinyVector \a V.
  inline TinyVector<N, T> operator + (const TinyVector<N, T>& V) const
  {
    TinyVector<N, T> W(*this);
    for (int i=0; i<N; i++)
      W.x[i] += V.x[i];
    return W;
  }

  //! Adds the TinyVector \a V to current.
  inline TinyVector<N, T>& operator += (const TinyVector<N, T>& V) {
    for (int i=0; i<N; i++)
      x[i] += V.x[i];
    return (*this);
  }

  //! Compares 2 vectors. true if they are \a exactly the same
  inline const bool operator==(const TinyVector<N, T>& V) const
  {
    bool b = true;
    for (int i=0; i<N; i++)
      b = (b && (x[i] == V.x[i]));
    return b;
  }

/*! Returns the square root of the TinyVector \a V.
    (ie: it returns the vector whoose componnents are square roots of arg)
  */
  inline friend TinyVector<N, T> sqrt(const TinyVector<N, T>& V)
  {
    using namespace std;
    TinyVector<N, T> W;
    for (int i=0; i<N; i++)
      W.x[i] = sqrt(V.x[i]);
    return W;
  }

  //! Compares 2 vectors. true if they are not \b exactly the same
  inline const bool operator!=(const TinyVector<N, T>& V) const
  {
    bool b = true;
    for (int i=0; i<N; i++)
      b = (b && (x[i] != V.x[i]));
    return b;
  }


  //! Returns the Euclidean norm of the vector.
  inline friend real_t Norm(const TinyVector<N, T>& V)
  {
    assert(typeid(T) == typeid(real_t));
    real_t d = 0;
    for (int i=0; i<N; i++)
      d += V.x[i]*V.x[i];
    return std::sqrt(d);
  }

  //! Returns the multiplication of a TinyVector by a T on the left.
  inline friend TinyVector<N, T> operator*(const T a, const TinyVector<N, T>& V)
  {
    return (V*a);
  }

  //! Prints out the transposed TinyVector of \a V into the \p std::ostream \a os.
  inline friend std::ostream& operator<<(std::ostream& os,
					 const TinyVector<N, T>& V)
  {
    assert (N>0);
    os << '(';
    for (int i=0; i<N-1; i++)
      os << V[i] << ", ";
    os << V[N-1] << ')';
    return os;
  }

  //! Default constructor does nothing.
  TinyVector()
  {
    ;
  }

  //! Construct the TinyVector setting its coordinates to \a d.
  TinyVector(const T& d)
  {
    for (int i=0; i<N; i++)
      x[i] = d;
  }

  //! Copy constructor.
  TinyVector(const TinyVector<N, T>& V)
  {
    for (int i=0; i<N; i++) 
      x[i] = V.x[i];
  }

  //! Destructor.
  ~TinyVector()
  {
    ;
  }
};

/*!
  \class TinyVector<3>

  This class is the specialization to the case N=3.

  \author Stéphane Del Pino
  \todo use more meta-computing.
 */
template <class T>
class TinyVector<3, T>
{
  //! The type of values stored in the TinyVector.
  typedef T ValueType;
private:
  //! TinyVector coordinates.
  T x[3];

public:
  //! Read-only access to the dimension of the TinyVector.
  inline const size_t size() const
  {
    return 3;
  }

  //! Access to the \a i th coordinate.
  inline T& operator[](const int& i)
  {
    assert ((i>=0) && (i<3));
    return x[i];
  }

  //! Read-only access to the \a i th coordinate.
  inline const T& operator[](const int& i) const
  {
    assert ((i>=0) && (i<3));
    return x[i];
  }

  //! Operator = overloading.
  inline const TinyVector<3, T>& operator = (const TinyVector<3, T>& V)
  {
    for (int i=0; i<3; i++)
      x[i] = V.x[i];
    return (*this);
  }

  /*! Operator = overloading from a T. Makes all components be 't'.
  */
  template <typename T2> 
  inline const TinyVector<3, T>& operator = (const T2& t)
  {
    for (int i=0; i<3; i++)
      x[i] = t;
    return (*this);
  }

  //! Scalar product between 2 TinyVectors.
  template <typename T2>
  inline real_t operator*(const TinyVector<3,T2>& V) const
  {
    assert(typeid(T) == typeid(real_t));
    real_t s=0;
    for (int i=0; i<3; i++)
      s += x[i] * V.x[i];
    return s;
  }

  //! Returns multiplication by a T from the right ...
  template <typename T2>
  inline TinyVector<3, T> operator*(const T2& d) const
  {
    TinyVector<3,T> W;
    for (int i=0; i<3; i++)
      W.x[i] = x[i] * d;
    return W;
  }

  //! Multiplies the TinyVector by a T on the right
  inline TinyVector<3, T>& operator*=(const T& d)
  {
    for (int i=0; i<3; i++)
      x[i] *= d;
    return (*this);
  }

  //! Multiplies the TinyVector by the inverse of a T on the right
  inline TinyVector<3, T>& operator/=(const T& d)
  {
    for (int i=0; i<3; i++)
      x[i] /= d;
    return (*this);
  }

  //! Returns the difference with an other vector
  inline TinyVector<3, T> operator-(const TinyVector<3, T>& V) const
  {
    TinyVector<3, T> v(0,0,0);
    for (size_t i=0; i<3; i++)
      v[i] = x[i] - V.x[i];
    return v;
  }

  //! Returns the opposed TinyVector.
  inline TinyVector<3, T> operator-() const
  {
    return (TinyVector<3, T> (-x[0],-x[1],-x[2]));
  }

  //! Substracts a TinyVector.
  inline TinyVector<3, T>& operator-=(const TinyVector<3, T>& V)
  {
    for (int i=0; i<3; i++)
      x[i] -= V.x[i];
    return (*this);
  }

  //! TinyVector vectorial product.
  inline TinyVector<3, T> operator^(const TinyVector<3, T>& V) const
  {
    TinyVector<3, T> W(0);
    for (int i=0; i<3; i++)
      W[i] += x[(i+1)%3] * V.x[(i+2)%3] - x[(i+2)%3] * V.x[(i+1)%3];
    return W;
  }

  //! Returns the sum with another TinyVector \a V.
  inline TinyVector<3, T> operator + (const TinyVector<3, T>& V) const
  {
    TinyVector<3, T> W(*this);
    for (int i=0; i<3; i++)
      W.x[i] += V.x[i];
    return W;
  }

  //! Adds the TinyVector \a V to current.
  inline TinyVector<3, T>& operator += (const TinyVector<3, T>& V)
  {
    for (size_t i=0; i<3; i++)
      x[i] += V.x[i];
    return (*this);
  }

  //! Compares 2 vectors. true if they are \a exactly the same
  inline bool operator==(const TinyVector<3, T>& V) const
  {
    return ((x[0]==V.x[0])&&(x[1]==V.x[1])&&(x[2]==V.x[2]));
  }

  //! Compares 2 vectors. true if they are not \b exactly the same
  inline bool operator!=(const TinyVector<3, T>& V) const
  {
    return ((x[0]!=V.x[0])||(x[1]!=V.x[1])||(x[2]!=V.x[2]));
  }

  /*! Returns the square root of the TinyVector \a V.
    (ie: it returns the vector whoose componnents are square roots of arg)
  */
  inline friend TinyVector<3, T> sqrt(const TinyVector<3, T>& V)
  {
    using namespace std;
    TinyVector<3, T> W;
    for (int i=0; i<3; i++)
      W.x[i] = sqrt(V.x[i]);
    return W;
  }

  //! Returns the Euclidean norm of the vector.
  inline friend real_t Norm(const TinyVector<3, T>& V)
  {
    assert(typeid(T) == typeid(real_t));
    real_t d = 0;
    for (int i=0; i<3; i++)
      d += V.x[i]*V.x[i];
    return std::sqrt(d);
  }

  /// Return the multiplication of a TinyVector by a real_t on the left.
  inline friend TinyVector<3, T> operator*(const real_t a, const TinyVector<3, T>& V) {
    return (V*a);
  }

  //! Prints out the transposed TinyVector of \a V into the \p std::ostream \a os.
  inline friend std::ostream& operator<<(std::ostream& os,
					 const TinyVector<3, T>& V)
  {
    assert (3>0);
    os << '(';
    for (int i=0; i<3-1; i++)
      os << V[i] << ", ";
    os << V[3-1] << ')';
    return os;
  }

  /*! Constructs the vector given its coordinates.
    \remark This is only available for 3D.
  */
  TinyVector (const real_t& x1, const real_t& x2, const real_t& x3)
  {
    x[0] = x1;
    x[1] = x2;
    x[2] = x3;
  }

  //! Default constructor does nothing.
  TinyVector()
  {
    ;
  }

  //! Construct the TinyVector setting its coordinates to d
  TinyVector(const T& d)
  {
    for (int i=0; i<3; i++)
      x[i] = d;
  }

  //! Copy constructor
  TinyVector(const TinyVector<3, T>& V)
  {
    for (int i=0; i<3; i++) 
      x[i] = V.x[i];
  }

  /*! Cast from a Vertex
    \remark Only available for N==3.
   */
  TinyVector(const Vertex& V)
  {
    x[0] = V.X();
    x[1] = V.Y();
    x[2] = V.Z();
  }

  //! Default destructor.
  ~TinyVector()
  {
    ;
  }
};


/*!
  \class TinyVector<1,real_t>

   This is the specialization of TinyVector in case N==1.  This is done to
   provide the same interface for scalar and vectorial problems.

  \author Stéphane Del Pino
 */
template<>
class TinyVector<1, real_t>
{
  //! The type of values stored in the TinyVector.
  typedef real_t ValueType;
private:
  //! The value of the 
  real_t x;
public:

  /*! Cast operators to use TinyVector on right side. 
    So, TinyVector<1,real_t> can be used as an argument for \b all 'real_t'
    functions.
  */
  inline operator real_t()
  {
    return x;
  }

  /*! Cast operators to use TinyVector on right side. 
    So, TinyVector<1,real_t> can be used as an argument for \b all 'const real_t'
    functions.
  */
  inline operator real_t() const
  {
    return x;
  }

  //! \todo comment this
  inline real_t operator*(const real_t y) const
  {
    return x*y;
  }

  //! Adds a \p real_t \a d.
  inline real_t& operator+=(const real_t& d)
  {
    x+=d;
    return x;
  }

  //! Substracts the \p real_t \a d.
  inline real_t& operator-=(const real_t& d)
  {
    x-=d;
    return x;
  }

  //! Multiplies by the \p real_t \a d.
  inline real_t& operator*=(const real_t d)
  {
    x*=d;
    return x;
  }

  //! Divides by the \p real_t \a d.
  inline real_t& operator/=(const real_t d)
  {
    x/=d;
    return x;
  }

  //! Affectes the \p real_t \a d.
  inline real_t& operator=(const real_t d)
  {
    x=d;
    return x;
  }

  //! This is just a compatibility acces operator[].
  inline real_t& operator[](const int& i)
  {
    assert(i==0);
    return x;
  }

  //! This is just a compatibility acces operator[] const.
  inline const real_t& operator[](const int& i) const
  {
    assert(i==0);
    return x;
  }

  /*! Compares 2 TinyVector<1, real_t>
    \return true if they are \b exactly the same.
  */
  inline bool operator==(const TinyVector<1, real_t>& V) const
  {
    return (x==V.x);
  }

  /*! Compares 2 TinyVector<1, real_t>.
    \returns true if they are different.
  */
  inline bool operator!=(const TinyVector<1, real_t>& V) const
  {
    return (x!=V.x);
  }

  //! Returns the dimension of the vector.
  inline const size_t size() const
  {
    return 1;
  }

  //! Default constructor does nothing.
  TinyVector()
  {
    ;
  }

  //! Constructs using a real_t.
  TinyVector(const real_t& y)
    : x(y)
  {
    ;
  }

  //! Copy constructor.
  TinyVector(const TinyVector<1, real_t>& y)
    : x(y.x)
  {
    ;
  }

  //! Destructor.
  ~TinyVector()
  {
    ;
  }
};

/*!
  Class is defined in TinyVectorUF
  \warning Bad design shoud move this elsewhere ...
*/
class UserFunction;
template <>
class TinyVector<3, UserFunction*>;

#endif // TINY_VECTOR_HPP

