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

#include <MeshOfTetrahedra.hpp>
#include <ConnectivityBuilder.hpp>
#include <set>
#include <stack>

// #include <ConformTransformation.hpp>

void MeshOfTetrahedra::buildLocalizationTools()
{
  if (this->numberOfVertices()==0) {
    fferr(0) << "Oops: mesh contains no vertices\n";
    std::exit(1);
  }

  __connectivity = new Connectivity<Tetrahedron>(this->numberOfCells());
  ConnectivityBuilder<MeshOfTetrahedra> (*this, *__connectivity);

  // getting bounding box size
  __a = (this->vertex(0)).Vector3();
  __b = __a;
  for (size_t i=1; i<this->numberOfVertices(); ++i) {
    Vertex& x = this->vertex(i);
    for (size_t k=0; k<3; ++k) {
      __a[k] = (__a[k]<x[k])?__a[k]:x[k];
      __b[k] = (__b[k]>x[k])?__b[k]:x[k];
    }
  }
  ffout(3) << "- Bounding box is " << __a << ',' << __b << '\n';

  ffout(0) << __FILE__ << ':' << __LINE__
	   << ": #### OCTREE NOT BUILT ####\n";
  /*

  ffout(3) << "- Building the octree\n";
  __octree = new Octree<size_t>(__a,__b);


  const TinyVector<3,real_t> center(0.5,0.5,0.5);

  for (size_t i = 0; i < this->numberOfCells(); ++i) {

  ConformTransformationP1Tetrahedra T(this->cell(i));

  TinyVector<3,real_t> X;
  T.value(center, X);

  (*__octree).add(i,X);
  }
  */
}

/*
MeshOfTetrahedra::iterator MeshOfTetrahedra::find(const double& x,
						const double& y,
						const double& z)
{
  TinyVector<3,real_t> X(x,y,z);
  Octree<size_t>::iterator i = (*__octree).fuzzySearch(X);

  size_t cellNumber = (*i).value();
  Hexahedron* h0 = &((*__cells)[cellNumber]);

  bool found=false;

  std::set<MeshOfTetrahedra::iterator> visited;
  std::set<MeshOfTetrahedra::iterator> toVisitSet;
  std::stack<MeshOfTetrahedra::iterator> toVisitStack;

  toVisitSet.insert(h0);
  toVisitStack.push(h0);
  Hexahedron* h;
  do {
    // treating next cell
    h = toVisitStack.top();

    toVisitSet.erase(h);
    toVisitStack.pop();
    visited.insert(h);

    const Hexahedron& H = *h;
    ConformTransformationQ1Tetrahedra T(H);

    TinyVector<3, real_t> Xhat;
    TinyVector<6,bool> neighbours = false;
    found = false;
    if (T.invertT(x,y,z, Xhat)) {
      const double epsilon=1E-5;
      bool inside = true;
      for (size_t k=0; k<3; ++k) {
	neighbours[2*k] = (Xhat[k]<-epsilon);
	neighbours[2*k+1] = (Xhat[k]>1+epsilon);

	inside &= not(neighbours[2*k] or neighbours[2*k+1]);
      }
      found = inside;
    }

    if(!found) {
      cellNumber = this->cellNumber(*h);

      for (size_t k=0; k<6; ++k) {
	if (neighbours[k]) {
	  h=(*__connectivity)(cellNumber)[k];
	  if (h!=0)
	    if (visited.find(h) == visited.end()) {
	      if (toVisitSet.find(h) == toVisitSet.end()) {
		toVisitSet.insert(h);
		toVisitStack.push(h);
	      }
	    }
	}
      }
    }
  } while (not(found) and not(toVisitStack.empty()));

  if (not(found)) {
    h = 0;
  }

  return  h;
}
*/
