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

/*!
  \mainpage The FreeFEM3D developper Manual.
  \section intro Introduction.
  Write an introdution to the FreeFEM3D project.
  \section code Getting the Code.
  \li How to get the code (download from www.freefem.org, using cvs, ...)
  \li Submitting patches, become a FreeFEM3D developper, ...
  \author Stéphane Del Pino
*/

#include <FFThread.hpp>

#include <StreamCenter.hpp>
#include <system.h>
#include <typeinfo>

#include <string>
#include <fstream>

#ifdef HAVE_GUI_LIBS
#include <GUI.hpp>

GUI* gui;
#endif // HAVE_GUI_LIBS

#include <iostream>

#ifdef HAVE_LIBOPTS
#include <getopt.h>
#include "system.h"
#include "checkopt.h"
#endif // HAVE_LIBOPTS

#ifdef Q_WS_X11
#include <X11/Xlib.h>
#endif // Q_WS_X11

int main (int argc, char *argv[])
{
#ifdef HAVE_LIBOPTS
  {
    int arg_ct = optionProcess( &ff3dOptions, argc, argv );
    argc -= arg_ct;
    argv += arg_ct;

    if (argc != 1) {
      USAGE(1);
    }

    int level = OPT_VALUE_VERBOSITY;

    if (HAVE_OPT(QUIET)) {
      level = 0;
    }

    StreamCenter::instance().setDebugLevel(level);
  }

  std::string filename(argv[0]);

#else // HAVE_LIBOPTS

  if (argc<2) {
    ffout(-1) << "usage: " << argv[0] << " filename\n";
    std::exit(0);
  }

  StreamCenter::instance().setDebugLevel(3);

  std::string filename(argv[1]);

#endif // HAVE_LIBOPTS

  std::ifstream fin(filename.c_str());
  FFThread mainThread(fin);

#ifdef HAVE_GUI_LIBS
#ifdef Q_WS_X11
  Display* display
    = XOpenDisplay(getenv( "DISPLAY" ));
  if (display == 0) {
    gui = new GUI(argc, argv, false);
  } else {
    XCloseDisplay(display); // freeing 1 X11 socket...
    gui = new GUI(argc, argv, true);
  }
#else // Q_WS_X11
  gui = new GUI(argc, argv);
#endif // Q_WS_X11
#endif // HAVE_GUI_LIBS

  mainThread.start();
  mainThread.join();

#ifdef HAVE_GUI_LIBS
  delete gui;
#endif // HAVE_GUI_LIBS

  return 0;
}
