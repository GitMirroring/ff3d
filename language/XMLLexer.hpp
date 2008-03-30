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

#ifndef XML_LEXER_HPP
#define XML_LEXER_HPP

#include <Lexer.hpp>

class XMLLexer
  : public Lexer
{
private:
  bool __definingToken;

  bool __jumpBinary(std::istream& in, bool invertEndian);

public:
    //! The lexer function.
  int yylex();

  //! Constructs a XMLLexer for given std::istream and std::ostream.
  XMLLexer(std::istream& in,
	   std::ostream& out = std::cout);

  //! Destructor.
  ~XMLLexer()
  {
    ;
  }
};

#endif // XML_LEXER_HPP
