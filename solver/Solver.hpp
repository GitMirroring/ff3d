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

#ifndef SOLVER_HPP
#define SOLVER_HPP

#include <Solution.hpp>
#include <Problem.hpp>
#include <Method.hpp>

/*!
  \class Solver

  This is the base class to define solvers.

  \author Stéphane Del Pino
*/

class Solver
{
protected:
  //! a given problem
  ConstReferenceCounting<Problem> __problem;

  //! The method to use to solve it.
  ReferenceCounting<Method> __method;

  //! The obtained solution.
  Solution& __unknown;

public:

  //! Calls the solver.
  virtual const Solution& Solve (  ) = 0;

  //! Contruction of the solver.
  Solver(ConstReferenceCounting<Problem> P,
	 ReferenceCounting<Method> M,
	 Solution& U)
    : __problem(P),
      __method(M),
      __unknown(U)
  {
    ;
  }

  virtual ~Solver()
  {
    ;
  }
};

#endif // SOLVER_HPP

