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

#ifndef PROBLEM_H
#define PROBLEM_H

#include <ReferenceCounting.hpp>
#include <Domain.hpp>

class UserFunction;
class BoundaryConditionSet;

/**
 * @file   Problem.hpp
 * @class  Problem
 * @author Stephane Del Pino
 * @date   Thu May 30 12:17:49 2002
 * 
 * @brief  describe a problem
 * 
 * 
 */

class Problem
{
public:
  enum Type {
    pdeProblem,
    variationalProblem
  };
  
private:
  ReferenceCounting<Domain> __omega; /**< \f$\Omega\f$ domain of computation */

  const Problem::Type __type;	/**< the type of the problem */
  
public:
  /** 
   * Sets the domain of computation
   * 
   * @param omega \f$\Omega\f$
   */
  void setDomain(ReferenceCounting<Domain> omega)
  {
    __omega = omega;
  }

  /** 
   * 
   * Access to the problem type
   * 
   * @return __type
   */
  const Problem::Type type() const
  {
    return __type;
  }

  /** 
   * 
   * Access to the domain of computation
   * 
   * @return __omega 
   */
  const Domain& domain() const
  {
    assert (__omega != 0);
    return *__omega;
  }

  /** 
   * 
   * Access to the number of unknown
   * 
   * @return number of unknown
   */
  virtual const size_t numberOfUnknown() const = 0;

//   /** 
//    * Access to the ith component of the second member
//    * 
//    * @param i the ith component
//    * 
//    * @return ith component of the second member
//    */
//   virtual const UserFunction& secondMember(const size_t i) const = 0;

  /** 
   * Access to the boundary condition set associated to the ith unknown
   * 
   * @param i ith unknown number
   * 
   * @return boundary condition set associated to the ith unknown
   */
  virtual const BoundaryConditionSet& boundaryConditionSet(const size_t i) const = 0;


  /** 
   * Constructor
   * 
   * @param t the type of the problem
   * @param omega a pointer to the domain where the problem is posed
   */
  Problem(Problem::Type t,
	  ReferenceCounting<Domain> omega)
    : __omega(omega),
      __type(t)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param P 
   */
  Problem(const Problem& P)
    : __omega(P.__omega),
      __type(P.__type)
  {
    ;
  }

  /** 
   * The destructor
   * 
   */
  virtual ~Problem()
  {
    ;
  }
};

#endif

