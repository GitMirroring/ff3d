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

#ifndef BOUNDARYSTRUCTURED3DMESH_HPP
#define BOUNDARYSTRUCTURED3DMESH_HPP

#include <Boundary.hpp>
/*!
  \class Boundary

  This describes boundaries.

  \author Stéphane Del Pino
*/

#include <vector>
#include <TinyVector.hpp>

class BoundaryStructured3DMesh
  : public Boundary
{
private:
  //! Fictitious domain boundaries.
  TinyVector<6,bool> __structMeshRef;

  void put(std::ostream& os) const
  {
    bool faces=false;
    for (size_t i=0; i<6; ++i) {
      if (__structMeshRef[i]) {
	if (faces)
	  os << " and ";
	else
	  faces = true;
	os << " face " << i;
      }
    }
  }

public:
  //! does the border include the ith face of the Fictitious domain.
  bool& structMesh(const size_t i)
  {
    assert (i<6);
    return __structMeshRef[i];
  }

  //! does the border include the ith face of the Fictitious domain. [Read only].
  const bool& structMesh(const size_t i) const
  {
    assert (i<6);
    return __structMeshRef[i];
  }

  //! copy constructor.
  BoundaryStructured3DMesh(const BoundaryStructured3DMesh& B)
     : Boundary(B),
       __structMeshRef(B.__structMeshRef)
  {
    ;
  }

  //! constructs the boundary. Default: no structured mesh faces.
  BoundaryStructured3DMesh()
    : Boundary(Boundary::structured3DMesh),
      __structMeshRef(false)
  {
    ;
  }

  ~BoundaryStructured3DMesh()
  {
    ;
  }
};

#endif // BOUNDARYSTRUCTURED3DMESH_HPP

