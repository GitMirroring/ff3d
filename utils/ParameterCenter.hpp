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

#ifndef _PARAMETER_CENTER_HPP_
#define _PARAMETER_CENTER_HPP_

#include <StringParameter.hpp>
#include <IntegerParameter.hpp>
#include <DoubleParameter.hpp>
#include <EnumParameter.hpp>

#include <IdentifierSet.hpp>

#include <ParametrizableObject.hpp>

#include <ReferenceCounting.hpp>

#include <ParameterCenter.hpp>

#include <ext/hash_map>
#include <ext/hash_set>

class ParameterCenter
  : public StaticBase<ParameterCenter>
{
private:
  typedef std::map <const char*,
		    ReferenceCounting<ParametrizableObject>,
		    StringEquality> ParameterSet;
  ParameterSet __parametersSet;

  ReferenceCounting<Parameter> getParameter(const char* address);

public:

  //! gets the identifiers associated to parameters.
  void get(IdentifierSet& I);

  template <typename __GivenParameter>
  void subscribe(__GivenParameter* gp)
  {
    __parametersSet[__GivenParameter::identifier()]
      = dynamic_cast<ParametrizableObject*>(gp);
  }

  ReferenceCounting<ParametrizableObject> get(const char* parameterName)
  {
    ParameterSet::iterator i = __parametersSet.find(parameterName);
    if (i != __parametersSet.end()) {
      return (*i).second;
    } else {
      fferr(2) << parameterName << " not found\n";
      fferr(2) << "List of parameters:\n";
      for (i = __parametersSet.begin(); i !=  __parametersSet.end();
	   ++i)
	{
	  fferr(2) << '\t' << (*i).first << '\n';
	}
      std::exit(1);
    }
    return 0;
  }

  void reset();

  template <typename t>
  void ParameterCenter::set(const char * address, const t& d)
  {
    ReferenceCounting<Parameter> p = getParameter(address);
    (*p).set(d);
  }

  void get(const char* address, real_t& aDouble);
  void get(const char* address, int& anInteger);
  void get(const char* address, std::string& aString);

  explicit ParameterCenter()
  {
    ;
  }

  ~ParameterCenter()
  {
    ;
  }
};

#endif // _PARAMETER_CENTER_HPP_

