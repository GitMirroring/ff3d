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

#ifndef POVRAY_REFERENCES_HPP
#define POVRAY_REFERENCES_HPP

/**
 * @file   POVRayReferences.hpp
 * @author Stephane Del Pino
 * @date   Wed Feb  5 17:42:09 2003
 * 
 * @brief  This class is used to manage POVRay references lists
 * 
 */

#include <map>
#include <TinyVector.hpp>

class POVRayReferences
{
private:
  /**
   * This local structure allows to sort \f$ R^3\f$ vectors
   * 
   */
  struct __ltv
  {
    bool operator()(const TinyVector<3,real_t>& s1, const TinyVector<3,real_t>& s2) const
    {
      if (s1[0]<s2[0])
	return true;
      if (s1[1]<s2[1])
	return true;
      if (s1[1]<s2[1])
	return true;
      return false;
    }
  };

public:
  typedef std::map<TinyVector<3,real_t>,size_t, __ltv> Builtins;

private:
  POVRayReferences::Builtins __povreferences;

public:
  typedef Builtins::iterator iterator;

  typedef Builtins::const_iterator const_iterator;

  inline iterator begin()
  {
    return __povreferences.begin();
  }

  inline iterator end()
  {
    return __povreferences.end();
  }

  inline const_iterator begin() const
  {
    return __povreferences.begin();
  }

  inline const_iterator end() const
  {
    return __povreferences.end();
  }

  inline Builtins::mapped_type&
  operator[](const Builtins::key_type& k)
  {
    return __povreferences[k];
  }

  POVRayReferences()
  {
    ;
  }

  ~POVRayReferences()
  {
    ;
  }
};
 
#endif // POVRAY_REFERENCES_HPP
