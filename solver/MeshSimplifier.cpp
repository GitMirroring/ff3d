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

#include <MeshSimplifier.hpp>

#include <Connectivity.hpp>
#include <ConnectivityBuilder.hpp>

#include <SurfaceMeshOfTriangles.hpp>

#include <map>
#include <set>
#include <list>

struct MeshSimplifier::Internals
{
 
  struct ltv
  {
    bool operator() (const Edge::Pair& e1, const Edge::Pair& e2) const
    {
      if (e1.first == e2.first) {
	return (e1.second < e2.second);
      } else {
	return (e1.first < e2.first);
      }
    }
  };

  struct eq
  {
    bool operator() (const Edge::Pair& e1, const Edge::Pair& e2) const
    {
      return ((e1.first == e2.first) and (e1.second == e2.second));
    }
  };  
};

template <typename MeshType>
void MeshSimplifier::__proceed(const MeshType& givenMesh)
{
  typedef typename MeshType::ElementGeometry ElementType;

  ReferenceCounting<VerticesSet> vertices
    = new VerticesSet(givenMesh.numberOfVertices());
  for (size_t i=0; i<givenMesh.numberOfVertices(); ++i) {
    (*vertices)[i] = givenMesh.vertex(i);
  }

  typedef std::set<ElementType*> IntermediateCells;
  IntermediateCells intermediateCells;

  for (size_t i=0; i<givenMesh.numberOfCells(); ++i) {
    const ElementType& C = givenMesh.cell(i);
    Triangle* T = new Triangle((*vertices)[givenMesh.vertexNumber(C(0))],
			       (*vertices)[givenMesh.vertexNumber(C(1))],
			       (*vertices)[givenMesh.vertexNumber(C(2))],
			       C.reference());
    T->setMother(& C.mother());
    intermediateCells.insert(T);
  }

  /// This defines associations of edges to elements
  typedef std::map<Edge::Pair, std::set<ElementType*>, MeshSimplifier::Internals::ltv > EdgeElements;
  EdgeElements edgeElements;

  for (typename IntermediateCells::iterator i = intermediateCells.begin();
       i != intermediateCells.end(); ++i) {
    for (size_t j=0; j<ElementType::NumberOfEdges; ++j) {
      Edge e = (*(*i)).edge(j);
      (edgeElements[e]).insert(*i);
    }
  }

  typedef std::map<const Vertex*, std::set<Triangle*> > VertexTriangles;
  VertexTriangles vertexTriangles;

  for (typename IntermediateCells::const_iterator i = intermediateCells.begin();
       i != intermediateCells.end(); ++i) {
    ElementType* const & pT = (*i);
    const ElementType& t = *pT;

    for (size_t n = 0; n < ElementType::NumberOfVertices; ++n) {
      (vertexTriangles[&(t(n))]).insert(pT);
    }
  }

  /// This defines associations of vertices to edges
  typedef std::map<size_t, std::set<Edge::Pair> > VertexEdges;
  VertexEdges vertexEdges;


  for(typename EdgeElements::iterator i = edgeElements.begin();
      i != edgeElements.end(); ++i) {
    vertexEdges[(*vertices).number(*((*i).first).first) ].insert((*i).first);
    vertexEdges[(*vertices).number(*((*i).first).second)].insert((*i).first);
  }

  for (typename EdgeElements::iterator i = edgeElements.begin();
       i != edgeElements.end(); ++i) {
    const Edge::Pair& e = (*i).first;
    const real_t lenght = Norm(*e.first - *e.second);
    if (lenght < 1E-6) {
      std::set<ElementType*>& triangleList = (*i).second;
      switch (triangleList.size()) {
      case 1: {
	Triangle& T = *(*triangleList.begin());
	const Cell* Tmother = &T.mother();
	Vertex* commonPoint = 0;
	Vertex* otherPoint = 0;

	for (unsigned n = 0; n<ElementType::NumberOfEdges; ++n) {
	  Edge en = T.edge(n);
	  if (not(e == static_cast<Edge::Pair>(en))) {
	    commonPoint = en.firstCommonVertex(e);
	    otherPoint = e.first == commonPoint ? e.second : e.first;
	    break;
	  }
	}

	bool testMother = true;
	bool deleteCommonPoint = true;
	for (unsigned n = 0; n<ElementType::NumberOfEdges; ++n) {
	  Edge en = T.edge(n);
	  if (not(e == static_cast<Edge::Pair>(en))) {
	    typename EdgeElements::iterator enElements
	      = edgeElements.find(static_cast<Edge::Pair>(en));
	    for(typename std::set<ElementType*>::iterator j
		  = (*enElements).second.begin();
		j != (*enElements).second.end(); ++j) {
	      if (*j != &T) {
		if (testMother) {
		  const Cell* mother = &(*j)->mother();
		  if (Tmother==mother) {
		    (*j)->replace(commonPoint, otherPoint);
		  } else {
		    deleteCommonPoint = false;
		    (*j)->replace(otherPoint, commonPoint);
		  }
#warning enlever T et retablir les correspondances
		  testMother = false;
		} else {
		  if (deleteCommonPoint) {
		    (*j)->replace(commonPoint, otherPoint);
		  } else {
		    (*j)->replace(otherPoint, commonPoint);
		  }
		}
	      }
	    }
	  }
	}
	break;
      }
      case 2: {
// 	for (typename std::set<ElementType*>::iterator j = triangleList.begin();
// 	     j != triangleList.end(); ++j) {
// 	  ffout(0) << *j << ' ';
// 	}
	break;
      }
      default: {
	fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }

  // The end
  ReferenceCounting<Vector<ElementType> > cells
    = new Vector<ElementType>(intermediateCells.size());

  size_t n=0;
  for (typename IntermediateCells::iterator i = intermediateCells.begin();
       i != intermediateCells.end(); ++i) {
    const ElementType& C = (*(*i));
    (*cells)(n) = Triangle((*vertices)[(*vertices).number(C(0))],
                           (*vertices)[(*vertices).number(C(1))],
                           (*vertices)[(*vertices).number(C(2))]);
    n++;
  }

  __mesh = new MeshType(vertices, cells);
}

MeshSimplifier::MeshSimplifier(ReferenceCounting<Mesh> originalMesh)
{
  const Mesh& m = static_cast<const Mesh&>(*originalMesh);

  switch (m.type()) {
  case Mesh::surfaceMeshTriangles: {
    this->__proceed(static_cast<const SurfaceMeshOfTriangles&>(m));
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}

MeshSimplifier::MeshSimplifier(const MeshSimplifier& m)
  : MeshGenerator(m)
{
  ;
}
