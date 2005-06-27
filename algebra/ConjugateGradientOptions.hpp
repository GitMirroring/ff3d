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

#ifndef _CONJUGATE_GRADIENT_OPTIONS_HPP_
#define _CONJUGATE_GRADIENT_OPTIONS_HPP_

#include <ParametrizableObject.hpp>

class ConjugateGradientOptions
  : public ParametrizableObject
{
private:
  std::ostream& put(std::ostream& os) const
  {
    os << this->identifier();
    return os;
  }

public:
  static const char* identifier()
  {
    // autodoc: "specifies conjugate gradient options"
    return "cg";
  }

  const real_t epsilon()
  {
    real_t __eps = 0;
    get("epsilon",__eps);
    return __eps;
  }

  const int maxiter()
  {
    int __maxiter = 0;
    get("maxiter",__maxiter);
    return __maxiter;
  }

  explicit ConjugateGradientOptions()
  {
    // autodoc: "sets maximum number of iteration"
    add(new IntegerParameter(500, "maxiter"));
    // autodoc: "sets the required reduction factor of the residu"
    add(new DoubleParameter (1E-5,"epsilon"));
  }

  ~ConjugateGradientOptions()
  {
    ;
  }
};
#endif // _CONJUGATE_GRADIENT_OPTIONS_HPP_

