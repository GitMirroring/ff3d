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
  typedef typename MeshType::ElementsGeometry ElementType;

  ReferenceCounting<VerticesSet> vertices
    = new VerticesSet(givenMesh.numberOfVertices());
  for (size_t i=0; i<givenMesh.numberOfVertices(); ++i) {
    (*vertices)[i] = givenMesh.vertex(i);
  }

  typedef std::set<ElementType*> IntermediateCells;
  IntermediateCells intermediateCells;

  for (size_t i=0; i<givenMesh.numberOfCells(); ++i) {
    const ElementType& C = givenMesh.cell(i);
    intermediateCells.insert(new Triangle((*vertices)[givenMesh.vertexNumber(C(0))],
					  (*vertices)[givenMesh.vertexNumber(C(1))],
					  (*vertices)[givenMesh.vertexNumber(C(2))]));
  }

  /// This defines associations of edges to elements
  typedef std::map<Edge::Pair, std::list<ElementType*>, MeshSimplifier::Internals::ltv > EdgeElements;
  EdgeElements edgeElements;

  /// This defines associations of vertices to edges
  typedef std::map<size_t, std::set<Edge::Pair> > VertexEdges;
  VertexEdges vertexEdges;

  for (typename IntermediateCells::iterator i = intermediateCells.begin();
       i != intermediateCells.end(); ++i) {
    for (size_t j=0; j<ElementType::NumberOfEdges; ++j) {
      Edge e = (*(*i)).edge(j);
      (edgeElements[e]).push_back(*i);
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

  for(typename EdgeElements::iterator i = edgeElements.begin();
      i != edgeElements.end(); ++i) {
    vertexEdges[(*vertices).number(*((*i).first).first) ].insert((*i).first);
    vertexEdges[(*vertices).number(*((*i).first).second)].insert((*i).first);
  }

  const size_t numberOfEdges = edgeElements.size();

  typedef std::map<real_t, Edge::Pair> EdgeSizes;
  EdgeSizes edgeSizes;

  real_t maxSize = 0.;
  for(typename EdgeElements::iterator i = edgeElements.begin();
      i != edgeElements.end(); ++i) {
    const Edge::Pair& e = (*i).first;
    const real_t norm = Norm(*(e.first)-*(e.second));
    edgeSizes[norm] = (*i).first;
    maxSize = std::max(norm, maxSize);
  }

  // Edge collapsing
  for (typename EdgeSizes::iterator i = edgeSizes.begin();
       (*i).first < 0.1*maxSize; ++i) {
    if (edgeElements.find((*i).second) != edgeElements.end()) {

      TinyVector<ElementType::NumberOfVertices, const Vertex*> newVertices;

      Vertex* v0 = ((*i).second).first;
      Vertex* v1 = ((*i).second).second;

      size_t v1Number = (*vertices).number(*v1);

      std::set<ElementType*>& trianglesToModify = vertexTriangles[v1];

      fferr(0) << "Points: " << v0 << ':' << v1 << '\n';

      for(typename std::list<ElementType*>::iterator
	    j = edgeElements[(*i).second].begin();
	  j != edgeElements[(*i).second].end(); ++j) {
	for (size_t n=0; n<3; ++n) {
	  const Edge& E = (*(*j)).edge(n);
	  if (edgeElements.find(E) != edgeElements.end())
	    edgeElements.erase(E);
	}
	intermediateCells.erase(*j);
	trianglesToModify.erase(*j);
      }

      for (typename std::set<ElementType*>::iterator tt = trianglesToModify.begin();
	   tt != trianglesToModify.end(); ++tt) {
	fferr(0) << "before: " << &(*(*tt))(0) << ':' << &(*(*tt))(1) << ':' << &(*(*tt))(2) << '\n';
	(*tt)->replace(v1, v0);
	fferr(0) << "after : " << &(*(*tt))(0) << ':' << &(*(*tt))(1) << ':' << &(*(*tt))(2) << '\n';
	for (size_t l=0; l<3; ++l) {
	  if (&(*(*tt))(l) != v0) {
	    fferr(3) << "=";
	    Edge newEdge((*(*tt))(l), *v0);
	    edgeElements[newEdge].push_back(*tt);
	  }
	}
	fferr(0) << '\n';
      }

    // clean the vertex to edge correspondance
//       std::set<Edge::Pair>& v1Edges = vertexEdges[v1Number];
//       for (std::set<Edge::Pair>::iterator e = v1Edges.begin();
// 	   e != v1Edges.end(); ++e) {
// 	edgeElements.erase((*e));
//       }
      vertexEdges.erase(v1Number);
    }
    // clean-up the list!
    edgeSizes.erase(i);
    fferr(0) << "----\n";
  }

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
