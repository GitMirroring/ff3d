//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001, 2002, 2003 Jean-Baptiste Apoung Kamga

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

#include <MeshReader.hpp>
#include <MeshOfTetrahedra.hpp>

#include <fstream>

#include<DiscontinuousGalerkinMethod.hpp>

DiscontinuousGalerkinMethod::
DiscontinuousGalerkinMethod()
{
  std::ifstream fin("tetra.mesh");
  MeshReader mr(fin);

  ReferenceCounting<Mesh> mesh = mr.mesh();

  MeshOfTetrahedra& T = dynamic_cast<MeshOfTetrahedra&>(*mesh);
  const Connectivity<Tetrahedron>& C = T.connectivity();
  typedef Connectivity<Tetrahedron>::Type Neighbours;

  for (MeshOfTetrahedra::iterator i(T); not(i.end());++i) {
    const Neighbours& n = C(i.number());
    ffout(0) << i.number() << ':';
    for (unsigned j = 0; j<Tetrahedron::NumberOfNeighbours; ++j) {
      ffout(0) << n[j] << ' ';
    }
    ffout(0) << '\n';

    //  numeros des sommets associes a chaque face d'un tetrahedre
    //  __face[j=numero face][numero sommet] -> numero sommet dans le tetrahedre
    //   __face[0][0] = 1;
    //   __face[0][1] = 2;
    //   __face[0][2] = 3;

    //   __face[1][0] = 3;
    //   __face[1][1] = 2;
    //   __face[1][2] = 0;

    //   __face[2][0] = 0;
    //   __face[2][1] = 1;
    //   __face[2][2] = 3;

    //   __face[3][0] = 2;
    //   __face[3][1] = 1;
    //   __face[3][2] = 0;

    // exemple pour recuperer une face
    // 1ere Face : numero 0
    // Triangle t((*i)(1),(*i)(2),(*i)(3));


    // Voir BoundaryConditionCommonFEMDiscretization.hpp ligne ~240
    // pour un exemple d'integration numerique
  }
}

DiscontinuousGalerkinMethod::
~DiscontinuousGalerkinMethod()
{
  ;
}

void
DiscontinuousGalerkinMethod::
Discretize (ConstReferenceCounting<Problem> problem)
{
  ;
}

void
DiscontinuousGalerkinMethod::
Compute (Solution& u)
{
  ;
}


