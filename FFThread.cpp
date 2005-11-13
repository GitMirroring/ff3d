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
#include <ThreadStaticCenter.hpp>
#include <Timer.hpp>

#include <ReferenceCounting.hpp>

#include <FFLexer.hpp>
#include <ParametersInitialization.hpp>

#include <RealExpression.hpp>

#include <Expression.hpp>
#include <Instruction.hpp>

#include <ErrorHandler.hpp>

#include <vector>
#include <fstream>

// The lexer pointer.
Lexer* fflexer;

// The parser function.
int ffparse();

std::vector<ReferenceCounting<Instruction> > iSet;
VariableList variableList;

void FFThread::launch()
{
  ThreadStaticCenter threadStaticCenter;

  try {
    variableList.clear();
    iSet.clear();

    this->run();
  }
  catch(ErrorHandler e) {
    variableList.clear();
    iSet.clear(); // cleans memory to avoid bad exit
    e.writeErrorMessage();    
  }
  catch(...) {
    variableList.clear();
    iSet.clear(); // cleans memory to avoid bad exit
    fferr(0) << "error: Unknown exception caught!\n";
    fferr(0) << "\nUNEXPECTED ERROR: this should not occure, please report it\n";
    fferr(0) << "\nBUG REPORT: Please send bug reports to:\n"
	     << "  ff3d-dev@nongnu.org or freefem@ann.jussieu.fr\n"
	     << "or better, use the Bug Tracking System:\n"
	     << "  http://savannah.nongnu.org/bugs/?group=ff3d\n";
  }
}

void FFThread::end()
{
  this->join();
}

void FFThread::run()
{
  Timer totalTime;
  totalTime.start();

  ParametersInitialization();
  {
    fflexer = new FFLexer(__in);
    ffparse();
    delete fflexer;
  }

  for (std::vector<ReferenceCounting<Instruction> >::iterator i = iSet.begin();
       i != iSet.end(); ++i) {
    (*(*i)).execute();
  }

  iSet.clear();
  variableList.clear();

  totalTime.stop();
  ffout(1) << "Thread execution costs: " << totalTime << '\n';
}

FFThread::FFThread(std::istream& in)
  : __in(in)
{
  ;
}

FFThread::~FFThread()
{
  this->join();
}
