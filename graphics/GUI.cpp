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

#include <StreamCenter.hpp>

#include <GUI.hpp>

#include <QtGui/QStatusBar>
#include <MainWindow.hpp>

#include <RunningOptions.hpp>

GUI::GUI(int argc, char* argv[])
  : QApplication(argc, argv, RunningOptions::instance().useGUI())
{
  if (RunningOptions::instance().useGUI()) {
    QMainWindow* mw = new MainWindow();

    mw->setGeometry( 0, 0, 800, 600 );
    mw->show();

    mw->statusBar()->showMessage( "Welcome to ff3d!", 5000 );

    this->setActiveWindow( mw );
    this->exec();
  } else {
    if (RunningOptions::instance().haveDisplay()) {
      fferr(0) << "Warning: falling back to text mode as requested\n";
    } else {
      fferr(0) << "Warning: Cannot open DISPLAY, falling back to text mode\n";
    }
  }
}
