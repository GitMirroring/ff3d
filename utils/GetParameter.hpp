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

#ifndef _GET_PARAMETER_HPP_
#define _GET_PARAMETER_HPP_

#include <ParametrizableObject.hpp>
#include <ParameterCenter.hpp>

template <typename T>
class GetParameter
{
private:
  ReferenceCounting<T> __t;
public:
  const T& value() const
  {
    return *__t;
  }

  T& value()
  {
    return *__t;
  }

  GetParameter()
  {
    ParametrizableObject * t
      = static_cast<ParametrizableObject*>(ParameterCenter::instance().get(T::identifier()));
    __t = dynamic_cast<T*>(t);
  }
};

#endif // _GET_PARAMETER_HPP_

