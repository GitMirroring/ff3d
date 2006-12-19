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

#ifndef OFSTREAMEXPRESSION_HPP
#define OFSTREAMEXPRESSION_HPP

#include <Expression.hpp>
#include <StringExpression.hpp>

#include <fstream>

class OFStreamExpression
  : public Expression
{
private:
  ReferenceCounting<StringExpression> __filename;
  ReferenceCounting<std::ofstream> __fout;

  std::ostream & put(std::ostream & os) const
  {
    return os;
  }

public:
  void execute()
  {
    if (__fout == 0) {
      __filename->execute();
      __fout = new std::ofstream(__filename->value());
    }
  }

  std::ofstream* ofstream() const
  {
    return __fout;
  }

  OFStreamExpression(ReferenceCounting<StringExpression> filename)
    : Expression(Expression::ofstreamexpression),
      __filename(filename),
      __fout(0)
  {
    ;
  }

  ~OFStreamExpression()
  {
    ;
  }
};


#endif // OFSTREAMEXPRESSION_HPP
