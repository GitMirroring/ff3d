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

#include <FFThread.hpp>

#include <StreamCenter.hpp>
#include <StaticCenter.hpp>
#include <ThreadStaticCenter.hpp>
#include <Timer.hpp>

#include <ReferenceCounting.hpp>

#include <FFLexer.hpp>
#include <ParametersInitialization.hpp>

#include <RealExpression.hpp>

#include <Expression.hpp>
#include <Instruction.hpp>

#include <vector>
#include <fstream>

// The static center (everything is there :-)
static StaticCenter staticCenter;

// The lexer pointer.
Lexer* fflexer;

// The parser function.
int ffparse();

std::vector<ReferenceCounting<Instruction> > iSet;
VariableList variableList;

void FFThread::run()
{
  ThreadStaticCenter threadStaticCenter;

  Timer totalTime;
  totalTime.start();

  std::ifstream fin(__filename.c_str());

  ParametersInitialization();

  ffout(1) << "Parsing the file ...";
  {
    fflexer = new FFLexer(fin);
    ffparse();
    delete fflexer;
  }
  ffout(1) << " done\n";

// #ifdef HAVE_LIBOPTS
//   if (!HAVE_OPT(PARSE_ONLY)) {
// #endif // HAVE_LIBOPTS
    ffout(1) << "Treating data\n";
    for (std::vector<ReferenceCounting<Instruction> >::iterator i = iSet.begin();
	 i != iSet.end(); ++i)
      {
	(*(*i)).execute();
      }
    ffout(1) << "done\n";
// #ifdef HAVE_LIBOPTS
//   }
// #endif // HAVE_LIBOPTS

  iSet.clear();
  variableList.clear();

  totalTime.stop();
  ffout(1) << "Thread execution time: " << totalTime << '\n';
}

FFThread::FFThread(const std::string& filename)
  : __filename(filename)
{
  ;
}

FFThread::~FFThread()
{
  this->join();
}
