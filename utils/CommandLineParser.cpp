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

#include <CommandLineParser.hpp>
#include <CommandLineOption.hpp>

#include <StreamCenter.hpp>

#include <config.h>

#include <iomanip>
#include <cassert>
#include <cstdlib>
#include <cstdio>

void CommandLineParser::__treatOption(const int& optionNumber,
				      int& argumentNumber)
{
  CommandLineOption& currentOption = * __options[optionNumber];
  switch (currentOption.identifier()) {
  case CommandLineParser::help: {
    this->showHelp();
    std::exit(1);
    break;
  }
  case CommandLineParser::moreHelp: {
    this->showMoreHelp();
    std::exit(1);
    break;
  }
  case CommandLineParser::version: {
    this->showVersion();
    std::exit(1);
    break;
  }
  case CommandLineParser::noWindow: {
    __useGUI = false;
    break;
  }
  case CommandLineParser::verbosity: {
    if (argumentNumber+1>=__argc) {
      this->showHelp();
      fferr(0) << "\nerror: missing verbosity argument\n";
      std::exit(1);  
    }
    argumentNumber++;
    if (sscanf(__argv[argumentNumber], "%d", &__verbosity) <= 0) {
      this->showHelp();
      fferr(0) << "\nerror: expecting an integer as verbosity argument\n";
      std::exit(1);  
    }
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}

void CommandLineParser::showHelp() const
{
  this->showVersion();
  this->showUsage();
  ffout(0) << "Help message\n";
}

void CommandLineParser::showMoreHelp() const
{
  this->showHelp();
  ffout(0) << "More Help message\n";
}

void CommandLineParser::showUsage() const
{
  ffout(0) << "USAGE:  " << __argv[0]
	   << " [ -<flag> [<val>] | --<name>[ <val>] ]... [filename]\n";
  size_t maxLongLenght = 0;
  size_t maxShortLenght = 0;
  size_t maxArgLenght = 0;
  for (size_t i=0; i<__options.size(); ++i) {
    maxLongLenght = std::max(maxLongLenght, __options[i]->longName().size());
    maxShortLenght = std::max(maxShortLenght, __options[i]->shortName().size());
    maxArgLenght = std::max(maxArgLenght, __options[i]->arguments().size());
  }

  ffout(0) << std::setw(maxShortLenght+2)<< "Flag" << ','
	   << std::setw(maxLongLenght) << "Name"  <<' '
	   << std::setw(maxArgLenght)    << "Arguments"
	   << "\n\tDescription\n";

  for (size_t i=0; i<__options.size(); ++i) {
    ffout(0) << std::setw(maxShortLenght+2)
	     << __options[i]->shortName() << ','
	     << std::setw(maxLongLenght)
	     << __options[i]->longName()  <<' '
	     << std::setw(maxArgLenght)  << __options[i]->arguments()
	     << "\n\t" << __options[i]->description() << '\n';
  }
  ffout(0) << "Options are specified by doubled hyphens and their name\n"
	   << "or by a single hyphen and the flag character.\n";
}

void CommandLineParser::showVersion() const
{
  ffout(0) << "ff3d - a General PDE solver - Ver. "
	   << VERSION << '\n';
}

void CommandLineParser::__parse()
{
  for (int i=1; i<__argc; ++i) {
    std::string opt = __argv[i];
    if (opt[0] == '-') {
      if (opt.size()>1) {
	if (opt[1] == '-') {
	  OptionsLexerType::const_iterator iOption = __longOptionsLexer.find(opt);
	  if (iOption == __longOptionsLexer.end()) {
	    this->showHelp();
	    fferr(0) << "\nerror: unknown long argument '" << opt << "'\n";
	    std::exit(1);
	    break;
	  } else {
	    this->__treatOption(iOption->second, i);
	  }
	} else {
	  OptionsLexerType::const_iterator iOption = __shortOptionsLexer.find(opt);
	  if (iOption == __shortOptionsLexer.end()) {
	    this->showHelp();
	    fferr(0) << "\nerror: unknown short argument '" << opt << "'\n";
	    std::exit(1);
	    break;
	  } else {
	    this->__treatOption(iOption->second, i);
	  }
	}
      } else {
	this->showHelp();
	fferr(0) << "\nerror: '-' is not a valid option\n";
	std::exit(1);
	break;
      }
    } else { // reading filename
      if (__filename.size() != 0) {
	this->showHelp();
	fferr(0) << "\nerror: reading '" << opt
		 << "' filename '" <<__filename
		 << "' was already specified\n";
	std::exit(1);
      }
      __filename = opt;
    }
  }
}

CommandLineParser::
CommandLineParser(int argc,
		  char** argv,
		  const bool& hasGUI)
  :__argc(argc),
   __argv(argv),
   __verbosity(3),
   __useGUI(hasGUI)
{
  // options initialization.
  __options.push_back(new CommandLineOption(CommandLineParser::version,
					    "--version", "-v",
					    "Display version information and exit"));
  
  __options.push_back(new CommandLineOption (CommandLineParser::help,
					     "--help", "-h",
					     "Display usage information and exit"));

  __options.push_back(new CommandLineOption (CommandLineParser::moreHelp,
					     "--more-help", "-H",
					     "Display more usage information and exit"));

  __options.push_back(new CommandLineOption (CommandLineParser::noWindow,
					     "--no-window", "-nw",
					     "Specifies that no GUI is to be used"));

  CommandLineOption::ArgumentsType verbosityArguments[]
    = { CommandLineOption::integer,
	CommandLineOption::end };
  __options.push_back(new CommandLineOption(CommandLineParser::verbosity,
					    "--verbosity", "-V",
					    "Set level of verbosity",
					    verbosityArguments));

  for (size_t i=0; i < __options.size(); ++i) {
    const CommandLineOption& c = *(__options[i]);
    const std::string& shortName = c.shortName();
    const std::string& longName  = c.longName();

    assert(__shortOptionsLexer.find(shortName) == __shortOptionsLexer.end());
    assert(__longOptionsLexer.find(longName) == __longOptionsLexer.end());

    __shortOptionsLexer[shortName] = i;
    __longOptionsLexer[longName] = i;
  }

  // Proceeding now to parsing
  this->__parse();

  if (not(__useGUI)) {
    if (not(this->hasFilename())) {
      this->showHelp();
      fferr(0) << "\nerror: when no GUI is used, filename is mandatory\n";
      fferr(0) << "    Check your DISPLAY variable or remove '-nw' option\n";
      std::exit(1);
    }
  }
}

CommandLineParser::
~CommandLineParser()
{
  for (OptionsList::iterator i = __options.begin();
       i != __options.end(); ++i) {
    delete *i;
  }
}
