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

#ifndef SCALAR_FUNCTION_FEM0_HPP
#define SCALAR_FUNCTION_FEM0_HPP

#include <ScalarFunctionBase.hpp>
#include <Mesh.hpp>
#include <Vector.hpp>

/**
 * @file   ScalarFunctionFEM0.hpp
 * @author Stephane Del Pino
 * @date   Tue Jul 18 17:14:48 2006
 * 
 * @brief piecewise constant functions
 * @bug this class is temporary and will be replaced by standard P0 and Q0 FEM...
 * 
 */
class ScalarFunctionFEM0
  : public ScalarFunctionBase
{
#warning THIS CLASS SHOULD BE A REAL FEM CLASS !
 private:
  //! The Mesh on which lives the function.
  ReferenceCounting<Mesh> __mesh;

  //! The vector of cell values.
  Vector<real_t>__values;

  std::ostream& __put(std::ostream& os) const
  {
    os << "{fem0 function}";
    return os; 
  }

 public:

  //! Evaluates the ScalarFunctionFEM0 at point \a X.
  real_t operator()(const TinyVector<3>& V) const;

  /** 
   * Checks if the function can be simplified
   * 
   * @return false
   */
  bool canBeSimplified() const
  {
    return true;
  }

  //! Access to the value at the ith vertex of the mesh \a M.
  inline real_t& operator[](const size_t& i)
  {
    return __values[i];
  }

  //! Read only Access to the value at the ith cell of the mesh \a M.
  inline const real_t& operator[](const size_t& i) const
  {
   return __values[i];
  }

  //! Affects a \a Vector to the ScalarFunctionFEM0.
  void operator=(Vector<real_t>& u);

  //! Read-only access to the mesh pointed by \a M.
  const Mesh& mesh() const
  {
    return (*__mesh);
  }

  //! Constructs a FEMUserFunction using a pointer on a Mesh and a real_t
  ScalarFunctionFEM0(ReferenceCounting<Mesh> pmesh, const real_t& d);


  /*!
    Constructs a FEMUserFunction using a pointer on a Mesh and a Vector of data.
    \warning Will have to change this for the vectorial case.
  */
  ScalarFunctionFEM0(ReferenceCounting<Mesh> pmesh, const Vector<real_t>& F);

  //! Copy Constructor.
  ScalarFunctionFEM0(const ScalarFunctionFEM0& F);

  //! Destructor.
  ~ScalarFunctionFEM0();
};

#endif // SCALAR_FUNCTION_FEM0_HPP
