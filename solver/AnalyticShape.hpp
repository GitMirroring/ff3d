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

#ifndef ANALYTIC_FUNCTION_HPP
#define ANALYTIC_FUNCTION_HPP

#include <Shape.hpp>
#include <ScalarFunctionBase.hpp>

class AnalyticShape
  : public Shape
{
private:
  ConstReferenceCounting<ScalarFunctionBase> __function;

  std::ostream& put(std::ostream& os) const
  {
    os << "one(" << *__function << ")";
    return os;
  }

  bool inShape(const TinyVector<3, real_t>& x) const
  {
    const ScalarFunctionBase& f = *__function;
    return (f(x)>0);
  }

public:
  AnalyticShape(ConstReferenceCounting<ScalarFunctionBase> function);
  AnalyticShape(const AnalyticShape& analyticShape);
  ~AnalyticShape();
};

#endif // ANALYTIC_FUNCTION_HPP
