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

#ifndef MESH_TETRAHEDRIZOR_HPP
#define MESH_TETRAHEDRIZOR_HPP

#include<MeshGenerator.hpp>

class MeshTetrahedrizor
  : public MeshGenerator
{
private:
  ReferenceCounting<Mesh> __input; /**< given mesh */

  /** 
   * This template function builds the mesh for a given type of input
   * mesh
   * 
   */
  template <typename MeshType>
  void __build();

public:

  void run();

  MeshTetrahedrizor(const MeshTetrahedrizor& M)
    : MeshGenerator(M)
  {
    ;
  }

  MeshTetrahedrizor(ReferenceCounting<Mesh> inputMesh)
    : MeshGenerator(),
      __input(inputMesh)
  {
    ;
  }

  ~MeshTetrahedrizor()
  {
    ;
  }
};

#endif // MESH_TETRAHEDRIZOR_HPP
