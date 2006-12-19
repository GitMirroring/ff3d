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

#ifndef OSTREAM_EXPRESSION_HPP
#define OSTREAM_EXPRESSION_HPP

#include <Expression.hpp>
#include <OStream.hpp>

class OFStreamVariable;

class OStreamExpression
  : public Expression
{
private:
  OStream* __ostream;
  OFStreamVariable* __ofstreamVariable;

  std::ostream & put(std::ostream & os) const;
 
public:
  void execute();
  void operator<<(Expression& E);

  OStreamExpression(OStream* os);
  OStreamExpression(OFStreamVariable* ov);

  OStreamExpression(const OStreamExpression& os);

  ~OStreamExpression();
};

#endif // OSTREAM_EXPRESSION_HPP

