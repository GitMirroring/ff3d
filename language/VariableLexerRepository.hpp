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

#ifndef VARIABLE_LEXER_REPOSITORY_HPP
#define VARIABLE_LEXER_REPOSITORY_HPP

#include <string>
#include <map>
#include <vector>

class VariableLexerRepository
{
private:
  typedef int Type;

  //! The container of variables.
  typedef std::map<std::string,
		   Type> Container;

  std::vector<Container> __repository;

  size_t __blockLevel;

public:
  Type find(const std::string& name) const
  {
    Container::const_iterator i;
    size_t level=0;
    for (; level<=__blockLevel;++level) {
      i = __repository[level].find(name);
      if (i != __repository[level].end()) break;
    }
    if (level>__blockLevel) return -1;
    if (i == __repository[level].end()) return -1;
    else {
      return i->second;
    } 
  }

  void add(const std::string& name, const Type& type)
  {
    __repository[__blockLevel][name]=type;
  }

  void clear()
  {
    __repository.clear();
  }

  void beginBlock()
  {
    __blockLevel++;
    __repository.push_back(Container());
  }

  void endBlock()
  {
    assert(__blockLevel>0);
    __repository[__blockLevel].clear();
    __blockLevel--;

    __repository.pop_back();

    // At the end of a block, unknowns are always variables!
    for (size_t level=0; level<=__blockLevel;++level) {
      for (Container::iterator ivariable = __repository[level].begin();
	   ivariable != __repository[level].end(); ++ivariable) {
	if (ivariable->second == VARUNKNOWNID) {
	  ivariable->second = VARFNCTID;
	}
      }
    }    
  }

  VariableLexerRepository()
    : __blockLevel(0)
  {
    __repository.push_back(Container());
  }

  ~VariableLexerRepository()
  {
    ;
  }
};
#endif // VARIABLE_LEXER_REPOSITORY_HPP
