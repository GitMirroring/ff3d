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

#include <MeshOfHexahedra.hpp>
#include <ConnectivityBuilder.hpp>
#include <set>
#include <queue>

#include <ConformTransformation.hpp>
#include <FacesBuilder.hpp>


void MeshOfHexahedra::buildEdges()
{
  EdgesBuilder<MeshOfHexahedra> edgesBuilder(*this);
  __edgesSet = edgesBuilder.edgesSet();
}

void MeshOfHexahedra::buildFaces()
{
  FacesBuilder<MeshOfHexahedra> facesBuilder(*this);
  __facesSet = facesBuilder.facesSet();
}


void MeshOfHexahedra::buildLocalizationTools()
{
  if (this->numberOfVertices()==0) {
    throw ErrorHandler(__FILE__,__LINE__,
		       "the mesh contains no vertices\n",
		       ErrorHandler::normal);
  }

  {
    // Localization inside a hexahedra mesh requires the cell to cell
    // connectivity
    ConnectivityBuilder<MeshOfHexahedra> builder(*this);
    builder.generates(Connectivity<MeshOfHexahedra>::CellToCells);
  }

  if (__surfaceMesh != 0) {
    ConnectivityBuilder<MeshOfHexahedra> builder(*this);
    builder.surfaceMesh(__surfaceMesh);
    (*__surfaceMesh).setBackgroundMesh(this);
  }

  // getting bounding box size
  __a = (this->vertex(0));
  __b = __a;
  for (size_t i=1; i<this->numberOfVertices(); ++i) {
    Vertex& x = this->vertex(i);
    for (size_t k=0; k<3; ++k) {
      __a[k] = (__a[k]<x[k])?__a[k]:x[k];
      __b[k] = (__b[k]>x[k])?__b[k]:x[k];
    }
  }
  ffout(3) << "- Bounding box is " << __a << ',' << __b << '\n';

  ffout(3) << "- Building the octree\n";
  __octree = new Octree<size_t, 3>(__a,__b);

  const TinyVector<3,real_t> center(0.5,0.5,0.5);

  for (size_t i = 0; i < this->numberOfCells(); ++i) {

    ConformTransformationQ1Hexahedron T(this->cell(i));

    TinyVector<3,real_t> X;
    T.value(center, X);

    (*__octree).add(i,X);
  }
}


MeshOfHexahedra::const_iterator MeshOfHexahedra::find(const double& x,
						      const double& y,
						      const double& z) const
{
  TinyVector<3,real_t> X(x,y,z);
  Octree<size_t, 3>::iterator i = (*__octree).fuzzySearch(X);

  size_t cellNumber = (*i).value();

  MeshOfHexahedra::const_iterator h0(*this, cellNumber);

  bool found=false;

  std::set<MeshOfHexahedra::const_iterator> visited;
  std::set<MeshOfHexahedra::const_iterator> toVisitSet;
  std::queue<MeshOfHexahedra::const_iterator> toVisitQueue;

  toVisitSet.insert(h0);
  toVisitQueue.push(h0);
  MeshOfHexahedra::const_iterator h(*this);
  size_t numberOfCell = 1;
  TinyVector<3, real_t> Xhat;
  do {
    // treating next cell
    h = toVisitQueue.front();

    toVisitSet.erase(h);
    toVisitQueue.pop();
    visited.insert(h);

    const Hexahedron& H = *h;
    
    TinyVector<3> Hmin=H(0);
    TinyVector<3> Hmax=H(0);

    for (size_t k=1; k<H.numberOfVertices(); ++k) {
      for (size_t l=0; l<3; ++l) {
	Hmin[l] = std::min(Hmin[l], H(k)[l]);
	Hmax[l] = std::max(Hmax[l], H(k)[l]);
      }
    }

    ConformTransformationQ1Hexahedron T(H);
    found = T.invertT(x,y,z, Xhat);

    if (not found) {
      for (size_t k=0; k<6; ++k) {
	MeshOfHexahedra::const_iterator icell(*this);
	icell = __connectivity.cells(*h)[k];
	if (not(icell.end())) {
	  if (visited.find(icell) == visited.end()) {
	    if (toVisitSet.find(icell) == toVisitSet.end()) {
	      toVisitSet.insert(icell);
	      toVisitQueue.push(icell);
	    }
	  }
	}
      }
    }
  } while (not(found) and not(toVisitQueue.empty()));

  if (not(found)) {
    fferr(1) << "Not Found\n";
    throw ErrorHandler(__FILE__, __LINE__, "vertex not found",ErrorHandler::unexpected);
  } else {
    fferr(1) << "Found vertex: " << Xhat << '\n';
  }

  return  h;
}
