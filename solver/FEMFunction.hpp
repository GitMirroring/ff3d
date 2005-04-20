//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001-2005 Stéphane Del Pino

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

#ifndef FEM_FUNCTION_HPP
#define FEM_FUNCTION_HPP

#include <UserFunction.hpp>
#include <DegreeOfFreedomPositionsSet.hpp>

template <typename FiniteElementType>
class FEMFunction
  : public UserFunction
{
private:
  //! degree of freedom set
  ReferenceCounting<DegreeOfFreedomPositionsSet> __dofSet;

  //! The vector of vertices values.
  Vector<real_t> __values;

  //! Copy Constructor is forbidden
  FEMFunction(const FEMFunction& F);

 public:
  //! Evaluates the FEMFunction at point \a X.
  real_t operator()(const TinyVector<3>& V) const
  {
    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented",
		       ErrorHandler::unexpected);

    return 0;
  }

  //! Access to the value at the ith degree of freedom
  inline real_t& operator[](const size_t& i)
  {
    return __values[i];
  }

  //! Read only Access to the value at the ith degree of freedom
  inline const real_t& operator[](const size_t& i) const
  {
    return __values[i];
  }

  //! Affects a \a Vector to the FEMUserFunction.
  void operator=(Vector<real_t>& u)
  {
    assert (u.size() == __values.size());
    __values = u;
  }

  //! Constructs a FEMUserFunction using a pointer on a Mesh and a UserFunction
  FEMFunction(ReferenceCounting<DegreeOfFreedomPositionsSet> dofSet,
	      const UserFunction& F)
    : __dofSet(dofSet),
      __values((*__dofSet).number())
  {
    for (size_t i=0; i<__values.size(); i++) {
      const TinyVector<3>& X = (*__dofSet).vertex(i);
      __values[i] = F(X);
    }
  }

  //! Constructs a FEMUserFunction using a pointer on a Mesh and a real_t
  FEMFunction(ReferenceCounting<DegreeOfFreedomPositionsSet> dofSet,
	      const real_t& d)
    : __dofSet(dofSet),
      __values((*__dofSet).number())
  {
    __values = d;
  }

  /*!
    Constructs a FEMUserFunction using a pointer on a Mesh and a Vector of data.
    \warning Will have to change this for the vectorial case.
  */
  FEMFunction(ReferenceCounting<DegreeOfFreedomPositionsSet> dofSet,
	      const Vector<real_t>& F)
    : __dofSet(dofSet),
      __values((*__dofSet).number())
  {
    assert(__values.size() == F.size());
    for (size_t i=0; i<__values.size(); i++) {
      __values[i] = F[i];
    }
  }

  //! Destructor.
  ~FEMFunction()
  {
    ;
  }
};

#endif // FEM_FUNCTION_HPP
