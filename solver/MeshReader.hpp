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

#ifndef MESHREADER_HPP
#define MESHREADER_HPP

#include <MeshGenerator.hpp>
#include <string>

#include <ReferenceCounting.hpp>

#include <cstdio>

/**
 * @file   MeshReader.hpp
 * @author Pascal Havé
 * @date   Sun Nov 28 15 17:32:00 2004
 * 
 * @brief  Main class for all *FormatReader
 * 
 */

class MeshReader
  : public MeshGenerator
{
protected:
  FILE * __ifh;                 /**< File handle of open file */
  std::string __fileName;	/**< The file name if appropriate */

  /** 
   * Copy constructor is forbidden
   * 
   * @param M 
   */
  MeshReader(const MeshReader& M)
  {
    ;
  }

public:
  /** 
   * Tries to read next real
   * 
   * @return next real
   */
  inline real_t __getReal()
  {
    real_t r;
    int retval = fscanf(__ifh,"%le",&r);
    if (retval <= 0) {
      fferr(0) << "\nExpected integer not found\n";
      std::exit(1);
      return 0;
    }
    return r;
  }

  /** 
   * Tries to read next integer
   * 
   * @return next integer
   */
  inline int __getInteger()
  {
    int i;
    int retval = fscanf(__ifh,"%d",&i);
    if (retval <= 0) {
      fferr(0) << "\nExpected integer not found\n";
      std::exit(1);
      return 0;
    }
    return i;
  }

  class Error
  { 
  private:
    const std::string __message;
  public:
    Error(const std::string & message) : __message(message) { }
    const std::string & message() const { return __message; }
  };

  /** 
   * Access to the read mesh
   * 
   * 
   * @return __mesh
   */
  ReferenceCounting<Mesh> mesh()
  {
    return __mesh;
  }

  /** 
   * Constructor
   * 
   * @param s the filename
   */
  MeshReader(const std::string & s);

  /** 
   * Destructor
   * 
   */
  ~MeshReader();
};

#endif // MESHREADER_HPP
