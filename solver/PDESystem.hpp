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

#ifndef PDESYSTEM_HPP
#define PDESYSTEM_HPP

#include <vector>

#include <PDEProblem.hpp>
#include <ReferenceCounting.hpp>

/*!
  \class PDESystem

  This class implements systems of PDEs.

  \author Stéphane Del Pino
*/

#include <Problem.hpp>

class PDESystem
  : public Problem
{
private:
  //! The list of PDE Problems.
  std::vector<ReferenceCounting<PDEProblem> > __pdeProblem;

public:
  void add(ReferenceCounting<PDEProblem> pdeProblem)
  {
    __pdeProblem.push_back(pdeProblem);
  }

  //! read only access to the ith problem.
  const PDEProblem& operator [] (const size_t i) const
  {
    assert(i<__pdeProblem.size());
    return *(__pdeProblem[i]);
  }

  const UserFunction& secondMember(const size_t i) const
  {
    return (*(*__pdeProblem[i]).pde().secondMember());
  }

  const BoundaryConditionSet& boundaryConditionSet(const size_t i) const
  {
    return (*__pdeProblem[i]).boundaryConditionSet();
  }

  const size_t numberOfUnknown() const
  {
    return __pdeProblem.size();
  }

  //! Read only access to the number of equations.
  const size_t numberOfEquations() const
  {
    return __pdeProblem.size();
  }

  //! Writes the system.
  friend std::ostream& operator << (std::ostream& os,
				    const PDESystem& pdeS)
  {
    for(size_t i=0; i<pdeS.numberOfEquations(); ++i) {
      os << *(pdeS.__pdeProblem[i]) << '\n';
    }
    return os;
  }

  //! Construction of the PDESystem.
  PDESystem ()
    : Problem(Problem::pdeProblem, 0)
  {
    ;
  }

  //! Construction of the PDESystem.
  PDESystem (size_t dimension)
    : Problem(Problem::pdeProblem, 0)
  {
    __pdeProblem.reserve(dimension);
  }

  //! destructor
  ~PDESystem ()
  {
    ;
  }
};

#endif // PDESYSTEM_HPP

