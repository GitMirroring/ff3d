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


// This class defines a template SparseMatrix class.

#ifndef _SPARSE_MATRIX_HPP_
#define _SPARSE_MATRIX_HPP_

#include <StreamCenter.hpp>
#include <Vector.hpp>

#include <BaseMatrix.hpp>
#include <DoubleHashedMatrix.hpp>

/*!
  \class SparseElem
  This class defines SparseLine<T> elements.

  \author Stéphane Del Pino.
*/

class SparseElem
{
private:
  //! Element column index
  int icol;
  //! The stored value.
  real_t value;
public:

  //! Access to the \a value.
  inline real_t& Value()
  {
    return value;
  }

  //! Read-only access to the \a value.
  inline const real_t& Value() const
  {
    return value;
  }

  //! Access to the column number of the element.
  inline int& Column()
  {
    return icol;
  }

  //! Read-only access to the column number of the element.
  inline const int& Column() const
  {
    return icol;
  }

  //! Copies the SparseElem \a SE.
  inline const SparseElem& operator=(const SparseElem& SE)
  {
    icol = SE.icol;
    value = SE.value;
    return (*this);
  }

  //! Default constructor
  SparseElem()
    : icol(-1),		//!< Means that the element is not used. 
      value(0)	        //!< Sould be initialized to 0 to prepare matrix assembling
  {
    ;
  } 

  //! Copy constuctor.
  SparseElem(const SparseElem& SE)
    : icol(SE.icol),
      value(SE.value)
  {
    ;
  }

  //! Destructor.
  ~SparseElem()
  {
    ;
  }
};

/*!
  \class SparseLine
  This class defines SparseMatrix<T> lines.

  \author Stéphane Del Pino.
*/
class SparseLine
{
private:
  //! The number of non-zero elements by line (can change).
  size_t s;

  //! Elements list
  SparseElem* element;
public:
  /*! Access to the Element \a i of the SparseLine.
    \warning \a i is \b not the column number in the Matrix.
  */
  inline SparseElem& operator[](const size_t& i)
  {
    assert ((i>=0)&&(i<s));
    return element[i];
  }

  /*! Read-only access to the Element \a i of the SparseLine.
    \warning \a i is \b not the column number in the Matrix.
  */
  inline const SparseElem& operator[](const size_t& i) const
  {
    assert ((i>=0)&&(i<s));
    return element[i];
  }
  /*! Orders the line (using column numbers).
    \remark uses a bull algorithm could be optimized.
  */
  void Order()
  {
    SparseElem tmpElem;
    size_t nbElem = 0; //!< The "real" number of elements (store in the line)
    while( (nbElem<s)
	   &&
	   (element[nbElem].Column() != -1))
      nbElem++;

    for (size_t i=0; i<nbElem-1; ++i)
      for (size_t j=nbElem-1; j>i; --j) {
	if (element[j-1].Column() > element[j].Column()) {
	  tmpElem = element[j];
	  element[j] = element[j-1];
	  element [j-1] = tmpElem;
	}
      }
  }

  //! Read-only access to the size of the line.
  inline const size_t& size() const
  {
    return s;
  }

  //! Resize the line.
  inline void resize(const size_t& newSize)
  {
    if (s!=0)
      delete [] element;
    s = newSize;
    element = new SparseElem[s];
  }

  //! Constructs a SparseLine containing \a n elements.
  SparseLine(size_t n )
    : s(n)
  {
    element = new SparseElem[s];
  }

  //! Default conctructor builds a 0 element SparseLine.
  SparseLine()
    : s(0)
  {
    ;
  }

  //! Destructor.
  ~SparseLine()
  {
    if (s>0)
      delete[] element;
  }
};

/*!
  \class SparseMatrix
  This class defines a sparse matrix.

  \todo rework the impementation and add other types of matrices, and
  specializations such as symetric, ...

  \author Stéphane Del Pino.
*/

class SparseMatrix
  : public BaseMatrix
{
private:
  //! A priori non zero number of element in each line of the matrix.
  const size_t nz;

  //! SparseLines list
  SparseLine* line;

  const real_t __zero;
  /*! Contains the result of Matrix Vector Product, this trick avoids the
    cost of memory management during conjugate gradient and same methods.
  */
  mutable Vector<real_t> Au;
public:
  void getDiagonal(BaseVector& X) const
  {
    Vector<real_t>& x = dynamic_cast<Vector<real_t>&>(X);
    for (size_t i=0; i<this->size();++i)
      x[i] = (*this)(i,i);
  }

  void timesX(const BaseVector& X,
	      BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    z = (*this)*x;
  }

  //! Read-only access to the SparseElem (\a i, \a j) of the matrix.
  const real_t& operator()(const size_t& i,
			   const size_t& j) const
  {
    SparseLine& SL = line[i];
    size_t icol;

    for (icol=0; icol<__size; ++icol) {
      const int& column = SL[icol].Column();
      if (column == (int)j)
	break;
      else
	if (column == -1) {
	  break;
	}
    }
    if (icol == __size) {		// means the element was not found
      return __zero;
    }
    return (SL[icol].Value());
  }

  //! Read-only access to the SparseLine \a i.
  const SparseLine& Line(const size_t i) const
  {
    assert(i<__size);
    return line[i];
  }

  //! Access to the SparseElem (\a i, \a j) of the matrix.
  real_t& operator()(const size_t& i,
		     const size_t& j)
  {
    SparseLine& SL = line[i];
    size_t icol;

    for (icol=0; icol<nz; ++icol) {
      const int& column = SL[icol].Column();
      if (column == (int)j)
	break;
      else
	if (column == -1) {
	  SL[icol].Column() = j;
	  break;
	}
    }
    if (icol == nz) {		// means the element was not found
      fferr(2) << "Cannot access element (" << i << ',' << j << ")\n";
      fferr(2) << "The line " << i << " contains the following values:("
	       << __size <<")\n";
      for(size_t m=0; m<nz; ++m)
	fferr(2) << SL[m].Column() << ':' << SL[m].Value() << ' ';
      fferr(2) << '\n';
      std::exit(1);
    }
    return (SL[icol].Value());
  }

  //! matrix vector product.
  const Vector<real_t>& operator*(const Vector<real_t>& V) const
  {
    Au = 0;

    for (size_t i=0; i<__size; ++i) {
      const SparseLine& SL = line[i];
      for (size_t j=0; j<SL.size(); ++j) {
	const int& k = SL[j].Column();
	if (k!=-1)
	  Au[i] += SL[j].Value()*V[k];
	else
	  break;
      }
    }
    return Au;
  }

  //! matrix vector product.
  void transposedTimesX(const BaseVector& X, BaseVector& Z) const
  {
    const Vector<real_t>& x = dynamic_cast<const Vector<real_t>&>(X);
    Vector<real_t>& z = dynamic_cast<Vector<real_t>&>(Z);
    assert(x.size()==z.size());
    assert(this->size()==x.size());
    z = 0;

    for (size_t i=0; i<__size; ++i) {
      const SparseLine& SL = line[i];
      for (size_t j=0; j<SL.size(); ++j) {
	const int& k = SL[j].Column();
	if (k!=-1)
	  z[k] += SL[j].Value()*x[i];
	else
	  break;
      }
    }
  }

  void OrderLines()
  {
    for (size_t i=0; i<__size; ++i)
      line[i].Order();
  }


  /*!
    This 
    \todo write a standard interface to allow matrix copies and OPTIMIZE THIS.
   */
  SparseMatrix& operator=(const DoubleHashedMatrix& a)
  {
    assert (__size == a.numberOfLines());
    for (size_t i=0; i<a.numberOfLines(); ++i)
      for (DoubleHashedMatrix::const_iterator browsLine = a.beginOfLine(i);
	   browsLine != a.endOfLine(i); ++browsLine)
	{
	  (*this)(i,browsLine.first()) = browsLine.second();
	}
    return *this;
  }

  /*! Constructs a matrix whose number of line is \a NbLines and number of non
    zero elements is \a NbNonZero.
   */
  SparseMatrix(const size_t& NbLines,
	       const size_t& NbNonZero)
    : BaseMatrix(BaseMatrix::sparseMatrix, NbLines),
      nz(NbNonZero),
      Au(NbLines)
  {
#ifdef __GNUC__
    line = new SparseLine[__size](nz);
#else   // __GNUC__
    line = new SparseLine[__size];
    for (size_t i=0; i<__size; ++i) {
      line[i].resize(nz);
    }
#endif  // __GNUC__
  }

  //! Destructor.
 ~SparseMatrix()
  {
     delete[] line;
  }
};

#endif // _SPARSE_MATRIX_HPP_

