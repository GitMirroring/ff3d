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

#include <DegreeOfFreedomSetBuilder.hpp>
#include <Mesh.hpp>

#include <ErrorHandler.hpp>

DegreeOfFreedomSetBuilder::
DegreeOfFreedomSetBuilder(const size_t& numberOfVariables,
			  const Mesh& mesh)
{
  typedef DegreeOfFreedomSet::Correspondance Correspondance;
  ReferenceCounting<Correspondance> pCorrespondance
    = new Correspondance(mesh.numberOfVertices());

  Correspondance& correspondance = *pCorrespondance;

  for (size_t i=0; i<correspondance.size();
       ++i) {
    correspondance[i] = i;
  }

  __degreeOfFreedomSet
    = new DegreeOfFreedomSet(numberOfVariables,
			     mesh.numberOfVertices(),
			     pCorrespondance,
			     correspondance.size()*numberOfVariables);
}

DegreeOfFreedomSetBuilder::
DegreeOfFreedomSetBuilder(const size_t& numberOfVariables,
			  const Mesh& mesh,
			  const Domain& domain)
{
  typedef DegreeOfFreedomSet::Correspondance Correspondance;
  ReferenceCounting<Correspondance> pCorrespondance
    = new Correspondance(mesh.numberOfVertices());

  Correspondance& correspondance = *pCorrespondance;

  for (size_t i=0; i<correspondance.size();
       ++i) {
    correspondance[i] = i;
  }

  __degreeOfFreedomSet
    = new DegreeOfFreedomSet(numberOfVariables,
			     mesh.numberOfVertices(),
			     pCorrespondance,
			     correspondance.size()*numberOfVariables);
}
