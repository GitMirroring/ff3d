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

#ifndef TINY_MATRIX_HPP
#define TINY_MATRIX_HPP

#include <algorithm>

#include <TinyVector.hpp>
/*!
  \class TinyMatrix

  This class is template Matrix \f$ R^{M\cdot N} \f$ implementation.
  \warning  All elements are stored! Even null!
  \remark This class is designed to manage \b small matrices (efficiently).

  \author Stéphane Del Pino.
*/
template <int M, int N, class T=real_t>
class TinyMatrix
{
  //! The type of vector that can be used to perform products.
  typedef TinyVector<N> AssociatedVector;

  //! The type of the elements of the TinyMatrix
  typedef T ValueType;
private:
  //! The matrix itself.
  T x[M][N];
public:
  //! Access to the (\a i,\a j) element.
  inline T& operator()(const int& i, const int& j)
  {
    assert ((i>=0) && (i<M) && (j>=0) && (j<N));
    return x[i][j];
  }

  //! Read-only access to the (\a i,\a j) element.
  inline const T& operator()(const int& i, const int& j) const
  {
    assert ((i>=0) && (i<M) && (j>=0) && (j<N));
    return x[i][j];
  }

  //! Affects a TinyMatrix
  inline TinyMatrix<M,N,T>& operator = (const TinyMatrix<M,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<M*N; i++)
      y[i] = Mat_y[i];
    return (*this);
  }

  //! Adds the TinyMatrix \a Mat.
  inline TinyMatrix<M,N,T>& operator += (const TinyMatrix<M,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<M*N; i++)
      y[i] += Mat_y[i];
    return (*this);
  }

  //! Computes difference with the TinyMatrix \a Mat
  inline TinyMatrix<M,N,T>& operator -= (const TinyMatrix<M,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<M*N; i++)
      y[i] -= Mat_y[i];
    return (*this);
  }

  //! Returns the product on the right with the TinyMatrix \a Mat.
  template <int P>
  inline TinyMatrix<M,P> operator * (const TinyMatrix<N,P>& Mat) const
  {
    TinyMatrix<M,P> maMat(0);
    for (int i=0; i<M; i++)
      for (int j=0; j<P; j++)
	for (int k=0; k<N; k++)
	  maMat(i,j) += x[i][k] * Mat(k,j);
    return (maMat);
  }

  //! Multiplies on the right by a TinyVector<N,T> returning a TinyVector<M,T>
  inline TinyVector<M,T> operator * (const TinyVector<N,T>& V) const
  {
    TinyVector<M,T> Vect = 0;
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	  Vect[i] += x[i][j] * V[j];
    return (Vect);
  }

  //! Returns the result of multiplication by a scalar 'd' on right
  inline TinyMatrix<M,N,T> operator * (const T& d) const
  {
    TinyMatrix<M,N,T> Mat;
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	  Mat.x[i][j] = x[i][j] * d;
    return (Mat);
  }

  //! Returns the result of multiplication by the invert of scalar 'd' on right
  inline TinyMatrix<M,N,T> operator / (const T& d) const
  {
    TinyMatrix<M,N,T> Mat;
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	  Mat.x[i][j] = x[i][j] / d;
    return (Mat);
  }

  //! Returns the result of multiplication by a scalar 'd' on right
  inline TinyMatrix<M,N,T>& operator *= (const T& d)
  {
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	x[i][j] *= d;
    return (*this);
  }

  //! Returns the result of multiplication by the invert of scalar 'd' on right
  inline TinyMatrix<M,N,T>& operator /= (const T& d)
  {
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	x[i][j] /= d;
    return (*this);
  }

  //! Returns the multiplication by a T 'd' on left
  inline friend TinyMatrix<M,N,T> operator * (const T& d,
					      const TinyMatrix<M,N,T>& Mat )
  {
    return (Mat*d);
  }

  //! Returns the sum with another TinyMatrix<M,N,T>
  inline TinyMatrix<M,N,T> operator + (const TinyMatrix<M,N,T>& Mat) const
  {
    TinyMatrix<M,N,T> maMat;
    for (size_t i=0; i<M; i++)
      for (size_t j=0; j<N; j++)
	maMat.x[i][j] = x[i][j] + Mat.x[i][j];
    return (maMat);
  }

  //! returns the difference with another TinyMatrix<M,N,T>
  inline TinyMatrix<M,N,T> operator - (const TinyMatrix<M,N,T>& Mat) const
  {
    TinyMatrix<M,N,T> maMat;
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	  maMat.x[i][j] = x[i][j] - Mat.x[i][j];
    return (maMat);
  }

  //! Outputs a TinyMatrix
  friend std::ostream& operator << (std::ostream& os, const TinyMatrix<M,N,T>& Mat)
  {
    for (int i=0; i<M; i++) {
      for (int j=0; j<N; j++)
	os << Mat(i,j) << " ";
      os << '\n';
    }
    return os;
  }

  /// Default constructor does nothing.
  TinyMatrix()
  {
    T* y = x[0];
    for (int i=0; i<M*N; i++)
      y[i] = 0;
  }

  //! Copy constructor.
  TinyMatrix(const TinyMatrix<M,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<M*N; i++)
      y[i] = Mat_y[i];
  }

  //! Construts a matrix given a T has sens if it's square.
  TinyMatrix(const T& d)
  {
    for (int i=0; i<M; i++)
      for (int j=0; j<N; j++)
	x[i][j] = (i==j)?d:0;
  }

  //! Destructor.
  ~TinyMatrix()
  {
    ;
  }

};

/*!
  \class TinyMatrix

  This class is template specialization for \f$ R^{N\cdot N} \f$ matrices.
  \warning  All elements are stored! Even null!
  \remark This class is designed to manage \b small matrices (efficiently).

  \author Stéphane Del Pino.
*/
template <int N, class T>
class TinyMatrix<N,N,T>
{
  //! The type of vector that can be used to perform products.
  typedef TinyVector<N> AssociatedVector;

  //! The type of the elements of the TinyMatrix
  typedef T ValueType;
private:
  //! The matrix itself.
  T x[N][N];
public:

  size_t size() const
  {
    return N;
  }

  //! Access to the (\a i,\a j) element.
  inline T& operator()(const int& i, const int& j)
  {
    assert ((i>=0) && (i<N) && (j>=0) && (j<N));
    return x[i][j];
  }

  //! Read-only access to the (\a i,\a j) element.
  inline const T& operator()(const int& i, const int& j) const
  {
    assert ((i>=0) && (i<N) && (j>=0) && (j<N));
    return x[i][j];
  }

  //! Computes the inverse of a TinyMatrix
  inline const TinyMatrix<N,N,T> invert() const
  {
    TinyMatrix<N,N,T> M;
    TinyMatrix<N,N,T> lu;
    TinyMatrix<N,N,T> P;
    LU(*this, lu, P);

    TinyVector<N,T> v;
    TinyVector<N,T> u;

    for (size_t i=0; i<N; ++i) {
      for (size_t j=0; j<N; ++j)
	v[j] = (i==j)?1:0;

      u = lu.applyLU(P*v);
      for (size_t j=0; j<N; ++j)
	M(j,i) = u[j];
    }

    return M;
  }

  //! Affects a TinyMatrix
  inline TinyMatrix<N,N,T>& operator = (const TinyMatrix<N,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<N*N; i++)
      y[i] = Mat_y[i];
    return (*this);
  }

  //! Adds the TinyMatrix \a Mat.
  inline TinyMatrix<N,N,T>& operator += (const TinyMatrix<N,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<N*N; i++)
      y[i] += Mat_y[i];
    return (*this);
  }

  //! Computes difference with the TinyMatrix \a Mat
  inline TinyMatrix<N,N,T>& operator -= (const TinyMatrix<N,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<N*N; i++)
      y[i] -= Mat_y[i];
    return (*this);
  }

  /*!
    The diagonle values are set to 'd' others to 0.
    \remark It has only sens with square matrices.
  */
  inline TinyMatrix<N,N,T>& operator = (const T& d)
  {
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	x[i][j] = (i==j)?d:0;
    return (*this);
  }

  //! Returns the product on the right with the TinyMatrix \a Mat.
  template <int P>
  inline TinyMatrix<N,P> operator * (const TinyMatrix<N,P>& Mat) const
  {
    TinyMatrix<N,P> maMat(0);
    for (int i=0; i<N; i++)
      for (int j=0; j<P; j++)
	for (int k=0; k<N; k++)
	  maMat(i,j) += x[i][k] * Mat(k,j);
    return (maMat);
  }

  //! Multiplies on the right by a TinyVector<N,T> returning a TinyVector<M,T>
  inline TinyVector<N,T> operator * (const TinyVector<N,T>& V) const
  {
    TinyVector<N,T> Vect = 0;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	  Vect[i] += x[i][j] * V[j];
    return (Vect);
  }

  //! Returns the result of multiplication by a scalar 'd' on right
  inline TinyMatrix<N,N,T> operator * (const T& d) const
  {
    TinyMatrix<N,N,T> Mat;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	  Mat.x[i][j] = x[i][j] * d;
    return (Mat);
  }

  //! Multiplies by a scalar 'd' on right
  inline TinyMatrix<N,N,T>& operator *= (const T& d)
  {
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	x[i][j] *= d;
    return (*this);
  }

  //! Returns the result of multiplication by the invert of scalar 'd' on right
  inline TinyMatrix<N,N,T>& operator /= (const T& d) {
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	x[i][j] /= d;
    return (*this);
  }

  //! Returns the multiplication by a T 'd' on left
  inline friend TinyMatrix<N,N,T> operator * (const T& d,
					      const TinyMatrix<N,N,T>& Mat ) {
    return (Mat*d);
  }

  //! Returns the result of multiplication by the invert of scalar 'd' on right
  inline TinyMatrix<N,N,T> operator / (const T& d) const
  {
    assert (d!=0);
    TinyMatrix<N,N,T> Mat;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	  Mat.x[i][j] = x[i][j] / d;
    return (Mat);
  }

  //! Returns the sum with another TinyMatrix<N,N,T>
  inline TinyMatrix<N,N,T> operator + (const TinyMatrix<N,N,T>& Mat) const
  {
    TinyMatrix<N,N,T> maMat;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	  maMat.x[i][j] = x[i][j] + Mat.x[i][j];
    return (maMat);
  }

  //! Returns the difference with another TinyMatrix<N,N,T>
  inline TinyMatrix<N,N,T> operator - (const TinyMatrix<N,N,T>& Mat) const
  {
    TinyMatrix<N,N,T> maMat;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	  maMat.x[i][j] = x[i][j] - Mat.x[i][j];
    return (maMat);
  }

  //! Returns the opposed TinyMatrix<N,N,T>
  inline TinyMatrix<N,N,T> operator - () const
  {
    TinyMatrix<N,N,T> maMat;
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	maMat.x[i][j] = - x[i][j];
    return (maMat);
  }

  //! Outputs a TinyMatrix
  friend std::ostream& operator << (std::ostream& os,
				    const TinyMatrix<N,N,T>& Mat)
  {
    for (int i=0; i<N; i++) {
      for (int j=0; j<N; j++)
	os << Mat(i,j) << " ";
      os << '\n';
    }
    return os;
  }

  /*! Computes the Determinent of a matrix given in argument.
    \remark As only sens for square matrix
  */
  friend T det(const TinyMatrix<N,N,T>& Mat )
  {
    T d = 1.;
    TinyMatrix<N,N,T> M = Mat;

    for (size_t k=0; k<N-1; k++) {
      size_t maxLine = k;
      for (size_t i=k+1; i<N; i++) {
	maxLine = (std::abs(M(i,k))>std::abs(M(maxLine,k)))?i:maxLine;
      }
      if (k != maxLine) {
	M.swapLines(k,maxLine);
	d *= -1;
      }

      for(size_t i=k+1; i<N; ++i) {
	for (size_t j=k+1; j<N; j++) {
	  M(i,j) -= M(i,k)*M(k,j)/M(k,k);
	}
	M(i,k) = 0;
      }
    }
    for (size_t i=0; i<N; ++i)
      d *= M(i,i);
    return d;
  }

  /*! Computes the Determinent of a matrix given in argument.
    \remark As only sens for square matrix
  */
  template <typename T2>
  friend const T gaussPivot(const TinyMatrix<N,N,T>& Mat,
			    const TinyVector<N,T2>& rightHandSide,
			    TinyVector<N,T2>& X)
  {
    T d = 1.;
    TinyMatrix<N,N,T> M = Mat;
    TinyVector<N,T2> b = rightHandSide;

    for (size_t k=0; k<N-1; k++) {
      size_t maxLine = k;
      for (size_t i=k+1; i<N; i++) {
	maxLine = (std::abs(M(i,k))>std::abs(M(maxLine,k)))?i:maxLine;
      }
      if (k != maxLine) {
	M.swapLines(k,maxLine);
	std::swap(b[k], b[maxLine]);
	d *= -1;
      }

      for(size_t i=k+1; i<N; ++i) {
	const real_t coef = M(i,k)/M(k,k);
	for (size_t j=k; j<N; j++) {
	  M(i,j) -= coef * M(k,j);
	}
	b[i] -= coef*b[k];
      }
    }
    for (size_t i=0; i<N; ++i)
      d *= M(i,i);

    for (size_t i = N-1; i < N; --i) {
      X[i] = 0;
      for (size_t j = i+1; j<N; j++) {
	X[i] -= M(i,j)*X[j];
      }
      X[i] += b[i];
      X[i] /= M(i,i);
    }
    return d;
  }

  void swapLines(int n, int m)
  {
    if (n==m)
      return;

    T temp;
    for (size_t i=0; i<N; ++i) {
      temp = x[n][i];
      x[n][i] = x[m][i];
      x[m][i] = temp;
    }
  }

  /*! Computes P, L and U such that PA=LU.
    L and U are stored in a single matrix. L non zero coefficients are i<j.
    \remark As only sens for square matrix
  */
  friend void LU(const TinyMatrix<N,N,T>& A,
		 TinyMatrix<N,N,T>& lu,
		 TinyMatrix<N,N,T>& P)
  {
    // Reinitialize P to Identity
    for (size_t i=0; i<N; i++)
      for (size_t j=0; j<N; j++) {
	P(i,j) = (i==j);
      }

    lu = A;
    
    for (int k=0; k<N-1; k++) {
      // Checkes for Pivot.
      int maxLine = k;
      for (int i=k+1; i<N; i++) {
	maxLine = (std::abs(lu(i,k))<std::abs(lu(maxLine,k)))?maxLine:i;
      }
      lu.swapLines(k,maxLine);
      P.swapLines(k,maxLine);

      for (int i=k+1; i<N; i++) {
	lu(i,k) /= lu(k,k);
	for (int j=k+1; j<N; j++)
	  lu(i,j) -=lu(i,k)*lu(k,j);
      }
    }
  }

  /*!
    Computes {LU}^{-1}b assuming that the matrix is in LU form.
  */
  inline TinyVector<N,T> applyLU(const TinyVector<N,T>& b) const
  {
    const TinyMatrix<N,N,T>& lu = (*this);

    TinyVector<N,T> y = b;
    // Go down
    for (int i=0; i<N; i++) {
      for (int j=0; j<i; j++)
	y[i] -= y[j]*lu(i,j);
    }

    // go up
    for (int i=N-1; i>=0; i--) {
      for (int j=i+1; j<N; j++)
	y[i] -= y[j]*lu(i,j);

      y[i] /= lu(i,i);
    }
        
    return y;
  }

  /*! Returns the resulting vector of \f$A^{-1}b\f$
    \remark As only sens for square matrix
  */
  friend TinyVector<N,T> operator/(const TinyVector<N,T>& b,
				   const TinyMatrix<N,N,T>& A)
  {
    TinyMatrix<N,N,T> lu;
    TinyMatrix<N,N,T> P;
    LU(A,lu,P);

    return lu.applyLU(P*b);
  }

  //! Constructor does nothing.
  TinyMatrix()
  {
    T* y = x[0];
    for (int i=0; i<N*N; i++)
      y[i] = 0;
  }

  //! Copy constructor
  TinyMatrix(const TinyMatrix<N,N,T>& Mat)
  {
    T* y = x[0];
    const T* Mat_y = Mat.x[0];
    for (int i=0; i<N*N; i++)
      y[i] = Mat_y[i];
  }

  /*! Construts a matrix given a T: \a d.
    \remark has sens if it's square.
  */
  TinyMatrix(const T& d)
  {
    for (int i=0; i<N; i++)
      for (int j=0; j<N; j++)
	x[i][j] = (i==j)?d:0;
  }

  //! Destructor.
  ~TinyMatrix()
  {
    ;
  }

};


/*!
   This is a specialization of the class when
   dimension is 1x1 so that TinyMatrix is a scalar.
*/

template<>
class TinyMatrix<1,1,real_t>
{
private:
  real_t x;
public:
  // Vector that can be used for product
  typedef TinyVector<1,real_t> AssociatedVector;
  typedef real_t ValueType;

  /// Cast operator so that it can be used as an argument
  /// of as the right member of all real_t functions
  inline operator real_t() {
    return x;
  }

  /// Same thing when used as a const
  inline operator real_t() const {
    return x;
  }

  /// Read/Write acces.
  real_t& operator()(const int& i, const int& j) {
    assert ((i==0)&&(j==0));
    return x;
  }

  /// Read only acces.
  const real_t& operator()(const int& i, const int& j) const {
    assert ((i==0)&&(j==0));
    return x;
  }

  /// Affectation from a real_t
  inline real_t& operator=(const real_t& d) {
    x = d;
    return x;
  }

  /// Add a real_t
  inline real_t& operator+=(const real_t y) {
    x += y;
    return x;
  }

  /// Substract a real_t
  inline real_t& operator-=(const real_t& y) {
    x -= y;
    return x;
  }

  /// Multiply by a real_t
  inline real_t& operator*=(const real_t& y) {
    x *= y;
    return x;
  }

  /// Divide by a real_t
  inline real_t& operator/=(const real_t& y) {
    x /= y;
    return x;
  }

  /// Computes the determinent of a scalar: itself
  friend real_t& Det(TinyMatrix<1,1,real_t> A) {
    return A.x;
  }

  /// Default Constructor does nothing.
  TinyMatrix()
  {
    x=0.;
  }

  /// Constructs a TinyMatrix<1,1,real_t> from a real_t ... 
  TinyMatrix(const real_t& y)
  {
    x = y;
  }

  /// Copy constructor
  TinyMatrix(const TinyMatrix<1,1,real_t>& y)
  {
    x = y.x;
  }

  /// Destructor does nothing
  ~TinyMatrix()
  {
    ;
  }
  
};

/*!
  Class is defined in TinyVectorUF
  \warning Bad design shoud move this elsewhere ...
*/
class UserFunction;
template <int N>
class TinyMatrix<N,N,UserFunction*>;

#endif // TINY_MATRIX_HPP

