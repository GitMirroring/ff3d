//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2003 Pascal Havé
//
//  This program is free software; you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation; either version 2, or (at your option)
//  any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software Foundation,
//  Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
//
//  $Id: FFThread.hpp,v 1.7 2006/05/20 16:32:00 delpinux Exp $

#ifndef FFQTHREAD_HPP
#define FFQTHREAD_HPP

#include <config.h>

#include <ThreadStaticCenter.hpp>

class QTextEdit;
#include <QtCore/QThread>

/**
 * @file   FFQThread.hpp
 * @author Stephane Del Pino
 * @date   Wed Dec  1 20:33:18 2004
 * 
 * @brief  Main ff3d thread class with Qt
 * 
 */
class FFQThread
  : public QThread
{
  Q_OBJECT
private:
  QTextEdit* __console;

signals:
  void consoleMessageChanged(QString);

public slots:
  void setConsoleMessage(QString);

public:
#warning to be removed
  void setConsole(QTextEdit* console);

private:
  std::istream* __in;	/**< the stream to process */

  /** 
   * The threaded member function
   * @note this function is private, so it is not used drectly
   */
  void run();

public:

  /**
   * Forbidden copy constructor
   * 
   */
  explicit FFQThread(const FFQThread&);  

  void setInput(std::istream& fin);

  /** 
   * Constructor
   * 
   */
  FFQThread();

  /** 
   * Destructor
   * 
   */
  virtual ~FFQThread();
};

#endif // FFQTHREAD_HPP
