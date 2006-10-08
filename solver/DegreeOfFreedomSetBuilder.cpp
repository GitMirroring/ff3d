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

#include <DegreeOfFreedomSetManager.hpp>

#include <Structured3DMesh.hpp>
#include <MeshOfTetrahedra.hpp>
#include <MeshOfHexahedra.hpp>

#include <FiniteElementTraits.hpp>

#include <ErrorHandler.hpp>

template <typename MeshType,
	  typename FiniteElementType>
size_t DegreeOfFreedomSetBuilder::
__buildCorrespondance(const MeshType& mesh,
		      DegreeOfFreedomSet::Correspondance& correspondance)
{
  size_t numberOfUsedDOF = 0;

  // vertices dof management
  const VerticesCorrespondance& verticeCorrespondance = *mesh.verticesCorrespondance();
  for (size_t i=0; i<mesh.numberOfVertices(); ++i) {
    correspondance[i] = verticeCorrespondance[i];
    numberOfUsedDOF = std::max(verticeCorrespondance[i],numberOfUsedDOF);
  }

  // edge dof management
  if (FiniteElementType::numberOfEdgeDegreesOfFreedom > 0) {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }

//   // adds faces dof
//   if (FiniteElementType::numberOfFaceDegreesOfFreedom > 0) {
//     if (not(mesh.hasFaces())) {
// 	const_cast<MeshType&>(mesh).buildFaces();
//     }
//     if (not(mesh.connectivity().hasCellToFaces())) {
//       neededConnectivities += Connectivity<MeshType>::CellToFaces;
//     }
//     nbDOF
//       += FiniteElementType::numberOfFaceDegreesOfFreedom
//       *  mesh.numberOfFaces();
//   }

//   // adds cells dof
//   if (FiniteElementType::numberOfVolumeDegreesOfFreedom > 0) {
//     nbDOF
//       += FiniteElementType::numberOfVolumeDegreesOfFreedom
//       *  mesh.numberOfCells();
//   }

//   if (neededConnectivities > 0) {
//     ConnectivityBuilder<MeshType> builder(mesh);
//     builder.generates(neededConnectivities);
//   }

//   ffout(3) << "- number of degrees of freedom positions: " << nbDOF << '\n';
  return numberOfUsedDOF+1;
}

template <typename MeshType>
size_t DegreeOfFreedomSetBuilder::
__buildCorrespondance(const MeshType& mesh,
		      const DiscretizationType& discretization,
		      DegreeOfFreedomSet::Correspondance& correspondance)
{
  if (not mesh.isPeriodic()) {
    for (size_t i=0; i<correspondance.size(); ++i) {
      correspondance[i]=i;
    }
    return correspondance.size();
  }

  typedef typename MeshType::CellType CellType;

  switch (discretization.type()) {
  case DiscretizationType::LagrangianFEM1: {
    typedef
      typename FiniteElementTraits<CellType,
      DiscretizationType::LagrangianFEM1>::Type
      FiniteElementType;

    return this->__buildCorrespondance<MeshType,FiniteElementType>(mesh,correspondance);
  }
  case DiscretizationType::LagrangianFEM2: {
    typedef
      typename FiniteElementTraits<CellType,
      DiscretizationType::LagrangianFEM2>::Type
      FiniteElementType;

    return this->__buildCorrespondance<MeshType,FiniteElementType>(mesh,correspondance);
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented",
		       ErrorHandler::unexpected);
  }
  }
  return 0;
}

template <typename MeshType>
void DegreeOfFreedomSetBuilder::
__buildFictitious(const size_t& numberOfVariables,
		  const MeshType& mesh,
		  const Domain& domain)
{
  Vector<bool> dofVertices;

  dofVertices.resize(mesh.numberOfVertices());
  dofVertices = false;

  for (size_t i=0; i<mesh.numberOfVertices(); ++i) {
    dofVertices[i] = domain.inside(mesh.vertex(i));
  }

  Vector<bool> usedVertex(mesh.numberOfVertices());
  usedVertex = false;

  typedef typename MeshType::CellType CellType;

  for (size_t i=0; i<mesh.numberOfCells();++i) {
    unsigned numberIn = 0;
    const CellType& k = mesh.cell(i);

    // Computation of the caracteristic function
    for (unsigned j=0; j<CellType::NumberOfVertices; ++j) {
      numberIn += (dofVertices(mesh.vertexNumber(k(j))))?1:0;
    }

    // reduction of degrees of freedom
    if (numberIn != 0) {
      for (unsigned j=0; j<CellType::NumberOfVertices; ++j) {
	const size_t n = mesh.vertexNumber(k(j));
	usedVertex[n] = true;
      }
    }
  }

  // numbering correspondant vertices remapping
  std::map<size_t, size_t> newVerticesCorrespondance;
  for (size_t i=0; i<mesh.numberOfVertices(); ++i) {
    if (usedVertex[i]) {
      newVerticesCorrespondance[mesh.correspondance(i)] = 0;
    }
  }

  size_t numberOfDLVertices = 0;
  for (std::map<size_t, size_t>::iterator i=newVerticesCorrespondance.begin();
       i != newVerticesCorrespondance.end(); ++i) {
    i->second = numberOfDLVertices++;
  }

  ReferenceCounting<DegreeOfFreedomSet::Correspondance> pCorrespondance
    = new DegreeOfFreedomSet::Correspondance(mesh.numberOfVertices());

  DegreeOfFreedomSet::Correspondance& correspondance = *pCorrespondance;
  correspondance = -1;

  for (size_t i = 0; i<mesh.numberOfVertices(); ++i) {
    if (usedVertex[i]) {
      correspondance[i] = newVerticesCorrespondance[mesh.correspondance(i)];
    }
  }

  __degreeOfFreedomSet
    = new DegreeOfFreedomSet(numberOfVariables,
			     numberOfDLVertices,
			     __dofPositionSet,
			     pCorrespondance);
}

DegreeOfFreedomSetBuilder::
DegreeOfFreedomSetBuilder(const size_t& numberOfVariables,
			  const DiscretizationType& discretization,
			  const Mesh& mesh)
  : __dofPositionSet(DegreeOfFreedomSetManager::instance().getDOFPositionsSet(mesh,
									      discretization))
{
  typedef DegreeOfFreedomSet::Correspondance Correspondance;

  ReferenceCounting<Correspondance> pCorrespondance
    = new Correspondance(__dofPositionSet.number());
  Correspondance& correspondance = *pCorrespondance;

  size_t numberOfUsedDegreeOfFreedom=0;
//   switch (discretization.type()) {
//   case DiscretizationType::LagrangianFEM1: {
//     const VerticesCorrespondance& vc
//       = *mesh.verticesCorrespondance();

//     for (size_t i=0; i<__dofPositionSet.number(); ++i) {
//       correspondance[i] = vc[i];
//     }
//     __degreeOfFreedomSet
//       = new DegreeOfFreedomSet(numberOfVariables,
// 			       vc.numberOfCorrespondances(),
// 			       __dofPositionSet,
// 			       pCorrespondance);
//     break;
//   }
//   default: {
    switch(mesh.type()) {
    case Mesh::cartesianHexahedraMesh: {
      numberOfUsedDegreeOfFreedom
	= this->__buildCorrespondance(static_cast<const Structured3DMesh&>(mesh),
				      discretization,
				      correspondance);
      break;
    }
    case Mesh::tetrahedraMesh: {
      numberOfUsedDegreeOfFreedom
	= this->__buildCorrespondance(static_cast<const MeshOfTetrahedra&>(mesh),
				      discretization,
				      correspondance);
      break;
    }
    case Mesh::hexahedraMesh: {
      numberOfUsedDegreeOfFreedom
	= this->__buildCorrespondance(static_cast<const MeshOfHexahedra&>(mesh),
				      discretization,
				      correspondance);
      break;
    }
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "not implemented yet",
			 ErrorHandler::unexpected);
    }
    }
//   }
//   }
    __degreeOfFreedomSet
      = new DegreeOfFreedomSet(numberOfVariables,
			       numberOfUsedDegreeOfFreedom,
			       __dofPositionSet,
			       pCorrespondance);    

}

DegreeOfFreedomSetBuilder::
DegreeOfFreedomSetBuilder(const size_t& numberOfVariables,
			  const DiscretizationType& discretizationType,
			  const Mesh& mesh,
			  const Domain& domain)
  : __dofPositionSet(DegreeOfFreedomSetManager::instance().getDOFPositionsSet(mesh,
									      discretizationType))
{
  this->__buildFictitious(numberOfVariables,
			  static_cast<const Structured3DMesh&>(mesh),
			  domain);
}


DegreeOfFreedomSetBuilder::
~DegreeOfFreedomSetBuilder()
{
  DegreeOfFreedomSetManager::instance().unsubscribe(__dofPositionSet);
}
