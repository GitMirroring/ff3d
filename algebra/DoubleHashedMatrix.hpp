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

#ifndef _DOUBLE_HASHED_MATRIX_HPP_
#define _DOUBLE_HASHED_MATRIX_HPP_

#include <BaseMatrix.hpp>

#include <map>
#include <vector>

/*!
  \class DoubleHashedMatrix
  This class defines a temporary matrix 

  \author Stéphane Del Pino.
*/

class DoubleHashedMatrix
  : public BaseMatrix
{
  // member classes
private:
  /*!
    \class DoubleEntry

    This class describes two entries indices.

    \author Stéphane Del Pino.
   */

  class DoubleEntry
  {
  private:
    size_t i__;
    size_t j__;
  public:

    bool operator<(const DoubleEntry& d) const
    {
      return ((i__ < d.i__)
	      ||((i__ == d.i__)
		 &&(j__ < d.j__)));
    }

    DoubleEntry(const DoubleEntry& d)
      : i__(d.i__),
	j__(d.j__)
    {
      ;
    }

    DoubleEntry(size_t i, size_t j)
      : i__(i),
	j__(j)
    {
      ;
    }

    ~DoubleEntry()
    {
      ;
    }
  };
public:
  /*!
    \class iterator

    This class provides a smart way to iterate on lines or columns of the
    matrix.

    \author Stéphane Del Pino.
  */
  class iterator
  {
  private:
    typedef std::map<size_t, real_t*>::iterator Iterator;
    Iterator i__;
  public:
    const iterator& operator=(const iterator::Iterator& i)
    {
      i__=i;
      return (*this);
    }

    inline bool operator != (const iterator::Iterator& i) const
    {
      return (i!=i__);
    }

    const iterator operator++()
    {
      i__++;
      return (*this);
    }

    const iterator& operator++(int)
    {
      ++i__;
      return (*this);
    }

    const iterator& operator--()
    {
      i__++;
      return (*this);
    }

    size_t first()
    {
      return ((*i__).first);
    }

    real_t& second()
    {
      return (*(*i__).second);
    }

    iterator(std::map<size_t, real_t*>::iterator i)
      : i__(i)
    {
      ;
    }
  };


  /*!
    \class const_iterator

    This class provides a smart way to iterate on lines or columns of the
    matrix.

    \author Stéphane Del Pino.
  */
  class const_iterator
  {
  private:
    typedef std::map<size_t, real_t*>::const_iterator ConstIterator;
    ConstIterator i__;
  public:
    const const_iterator& operator=(const ConstIterator& i)
    {
      i__=i;
      return (*this);
    }

    inline bool operator != (const ConstIterator& i) const
    {
      return (i!=i__);
    }

    const_iterator operator++()
    {
      i__++;
      return (*this);
    }

    const_iterator operator++(int)
    {
      ++i__;
      return (*this);
    }

    const_iterator& operator--()
    {
      i__++;
      return (*this);
    }

    const size_t first() const
    {
      return ((*i__).first);
    }

    const real_t& second() const
    {
      return (*(*i__).second);
    }

    const_iterator(std::map<size_t, real_t*>::const_iterator i)
      : i__(i)
    {
      ;
    }
  };

public:
  //! allows to browse lines
  std::vector<std::map<size_t,real_t*> > lines__;

  //! allows to brows columns
  std::vector<std::map<size_t,real_t*> > columns__;

  //! stored the elements
  std::map<DoubleEntry, real_t> elements__;
public:
  const size_t numberOfColumns() const
  {
    return columns__.size();
  }

  std::map<size_t,real_t*>::iterator beginOfColumn(size_t i)
  {
    assert (i<columns__.size());
    return columns__[i].begin();
  }

  std::map<size_t,real_t*>::iterator endOfColumn(size_t i)
  {
    assert (i<columns__.size());
    return columns__[i].end();
  }

  const size_t numberOfLines() const
  {
    return lines__.size();
  }

  std::map<size_t,real_t*>::iterator beginOfLine(size_t i)
  {
    assert (i<lines__.size());
    return lines__[i].begin();
  }

  std::map<size_t,real_t*>::iterator endOfLine(size_t i)
  {
    assert (i<lines__.size());
    return lines__[i].end();
  }

  std::map<size_t,real_t*>::const_iterator beginOfLine(size_t i) const
  {
    assert (i<lines__.size());
    return lines__[i].begin();
  }

  std::map<size_t,real_t*>::const_iterator endOfLine(size_t i) const
  {
    assert (i<lines__.size());
    return lines__[i].end();
  }

  void getDiagonal(BaseVector& X) const
  {
    fferr(2) << __FILE__ << ':' << __LINE__ << ": Not Implemented\n";
    std::exit(1);
  }
  
  void transposedTimesX(const BaseVector& X, BaseVector& Z) const
  {
    fferr(2) << __FILE__ << ':' << __LINE__ << ": Not Implemented\n";
    std::exit(1);
  }

  //! Computes z = A*x
  void timesX(const BaseVector& X,
	      BaseVector& Z) const
  {
   const Vector<real_t>& x =dynamic_cast<const Vector<real_t>&>(X);
   Vector<real_t>& z =dynamic_cast<Vector<real_t>&>(Z);
   z=0;
   for (size_t i=0; i<this->numberOfLines(); ++i) {
     for(std::map<size_t,real_t*>::const_iterator j = this->beginOfLine(i);
	 j != this->endOfLine(i); ++j) {
       z[i] += (*(*j).second)*x[(*j).first];
     }
   }
  }
  
  DoubleHashedMatrix(const size_t i, const size_t j)
    : BaseMatrix(BaseMatrix::doubleHashedMatrix,i)
  {
    lines__.resize(i);
    columns__.resize(j);
  }

  real_t& operator()(const size_t i, const size_t j)
  {
    assert ((i<lines__.size())&&(j<columns__.size()));
    
    // seeks if the element is already stored
    std::map<DoubleEntry, real_t>::iterator elem
      = elements__.find(DoubleEntry(i,j));

    if (elem != elements__.end()) {
      return (*elem).second;
    } else {
      // create lines and columns
      lines__[i][j] = columns__[j][i] = &elements__[DoubleEntry(i,j)];

      return elements__[DoubleEntry(i,j)];
    }
  }
};

#endif // _DOUBLE_HASHED_MATRIX_HPP_

