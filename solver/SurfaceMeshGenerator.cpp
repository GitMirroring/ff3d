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

#include <SurfaceMeshGenerator.hpp>

#include <Problem.hpp>
#include <POVRayReferences.hpp>

#include <BoundaryConditionSet.hpp>

#include <SurfaceMeshGenerator.hpp>

#include <SurfaceMeshOfTriangles.hpp>
#include <Structured3DMesh.hpp>

#include <Scene.hpp>

#include <Union.hpp>
#include <Intersection.hpp>

#include <Problem.hpp>

#include <Mesh.hpp>

#include <BoundaryPOVRay.hpp>
#include <BoundaryStructured3DMesh.hpp>
#include <BoundarySurfaceMesh.hpp>
#include <BoundaryConditionSet.hpp>

#include <VariationalProblem.hpp>
#include <BoundaryConditionSurfaceMeshAssociation.hpp>

#include <HexahedronByEdges.hpp>
#include <TetrahedronByEdges.hpp>

#include <set>
#include <iostream>

class SurfaceMeshGenerator::Internals
{
private:
    class IntersectionPoints;
    class TriangleCut;
    friend class SurfaceMeshGenerator;

  struct __ltv
  {
    bool operator()(const TinyVector<3,real_t>& s1, const TinyVector<3,real_t>& s2) const
    {
      if (s1[0]<s2[0])
	return true;
      if (s1[1]<s2[1])
	return true;
      if (s1[2]<s2[2])
	return true;
      return false;
    }
  };

  struct __ltv2
  {
      bool operator()(const std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >& s1,
		      const std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >& s2) const
  {
      if(s1.first[0][0].first==s2.first[0][0].first) {
	  if(s1.first[0][0].second==s2.first[0][0].second) {
	      if(s1.first[1][0].first==s2.first[1][0].first) {
		  return s1.first[1][0].second<s2.first[1][0].second;
	      }
	      else {
		  return s1.first[1][0].first<s2.first[1][0].first;
	      }
	  }
	  else {
	      return s1.first[0][0].second<s2.first[0][0].second;
	  }
      }
      else {
	  return s1.first[0][0].first<s2.first[0][0].first;
      }
  }
  };

  typedef std::map<TinyVector<3,real_t>,
		   std::vector<SurfaceMesh*>, __ltv> VRRefMesh;

  typedef std::list<TinyVector<3,Edge::Pair> > EdgePairList;
  typedef std::list<TinyVector<3,Edge::Pair> * > EdgePairList2;
  typedef std::pair< const TinyVector<3,Edge::Pair>*,const TinyVector<3,Edge::Pair> *> PairTriangle;
  typedef std::pair< const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >*,
      const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > *> PairTriangleEdges;

  struct __ltvpair
  {
    bool operator()(const  PairTriangle & s1, const PairTriangle & s2) const
    {
      if(s1.first==s2.first) {
	return s1.second<s2.second;
      }
      else {
	return s1.first<s2.first;
      }
    }
  };

  struct __ltvpairedges
  {
      bool operator()(const  PairTriangleEdges & s1, const PairTriangleEdges & s2) const
  {
      if(s1.first==s2.first) {
	  return s1.second<s2.second;
      }
      else {
	  return s1.first<s2.first;
      }
  }
  };
    
  typedef std::list<const Cell*> MotherCellList;

  typedef std::map<const Cell*, 
		   std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
			     ReferenceCounting<std::vector<Edge> > > > HexaTetraAssociation;

  typedef std::map<Edge::Pair, Vertex*> VerticesList;
  typedef std::vector< TinyVector<3,size_t> > TriangleVerticesNumber;
  typedef std::map<TinyVector<3>, Object*, SurfaceMeshGenerator::Internals::__ltv> ObjectReferences;
  typedef std::pair<size_t,size_t> ObjectPair;

  //! list of cut edges and intersection vertex.
  std::vector<ReferenceCounting<std::map<Edge::Pair, size_t> > > edgesRef;
  std::vector<ReferenceCounting<std::map<Edge::Pair, size_t> > > edgesRefCreate;

  typedef  TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >  TriangleVertices;
  typedef std::list< TriangleVertices > TriangleVerticesEdgesList;
  typedef std::list< TriangleVertices *> TriangleVerticesEdgesList2;
  std::vector<ReferenceCounting<TriangleVerticesEdgesList> > triangleListesIntersectionEdges;
  typedef std::map<TriangleVertices*,const TriangleVertices*> TriangleVerticesMap;

  std::map<const Cell*, std::vector<ReferenceCounting<TriangleVerticesEdgesList> > >
      triangleListesIntersectionEdgesPerHexa;
  std::map<const Cell*, std::vector<ReferenceCounting< TriangleVerticesMap> > >
      triangleListesIntersectionEdgesTempPerHexa;
  typedef std::vector< TriangleVertices > TriangleVerticesEdges;
  typedef std::map<const TriangleVertices*,TriangleVerticesEdges > TriangleTreatMap;
  TinyVector<2, TriangleTreatMap > triangleTreat;

  std::vector<ReferenceCounting<EdgePairList> > triangleListes;
  TinyVector<2,std::vector< TriangleVerticesMap::iterator >  > triangleEraseEdgesTemp;
  std::vector<ReferenceCounting<TriangleVerticesEdgesList> > localTriangleListesEdges;
  std::vector<ReferenceCounting<TriangleVerticesEdgesList2> > localTriangleList2Edges;
  EdgePairList localTriangleList;
 

  //! This list is used to provide an orientation to the Surfacic Elements.
  std::list<TinyVector<3> > InsideVertexList;

  //For the intersection
  std::map< ObjectPair , std::map< PairTriangleEdges , IntersectionPoints, __ltvpairedges > >
      listVertexIntersectionPerPairEdges;

  typedef std::map<std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >,Vertex*,__ltv2> 		ListVerticesIntersectionPerEdges;
  ListVerticesIntersectionPerEdges   listVerticesIntersectionPerEdges;
  

  std::map<const Cell*, std::vector<ReferenceCounting< TriangleVerticesEdgesList> > >
      triangleListesIntersectionPerHexa;
  std::vector<ReferenceCounting< TriangleVerticesEdges > > listTriangleintersection;
  TriangleVerticesEdges  localListTriangleintersection;
  

  //! list of cut edges and intersection vertex.
  std::vector<ReferenceCounting<VerticesList> > verticesListes;
  std::vector<ReferenceCounting<VerticesList> > verticesListesIntersection;

  HexaTetraAssociation hexaTetraAssociation;
  std::set<const Cell*> toTreatHexahedra;


  MotherCellList cellList;

  TinyVector<3> __splitEdge(const Edge& e,
			    const Reference::Representation& ref,
			    const Shape& S);

  void __createListIntersection(const Shape& S,
				std::vector<const Edge*>& cutEdges,
				const Reference::Representation& ref,
				const size_t& objectNumber,
				const CartesianHexahedron& currentCell);

  void __createCutEdges(const Scene& scene,
			std::vector<ReferenceCounting< std::vector<const Edge*> > > & cutEdges,
			ObjectReferences& otherReferences,
			const std::vector<TetrahedronByEdges>::iterator& currentT);

  void __calculateListesIntersection(const Scene& scene,
				     ObjectReferences& otherReferences);

  void __calculatePointsIntersection(const Scene& scene,
				     size_t nobjectToTreat,
				     size_t no,
				     size_t no2);

  void __setBoundaryType(const Boundary& B,
			 POVRayReferences& vrRefList,
			 TinyVector<6,bool>& faces);

  size_t __IsInTriangle(const TinyVector<2,size_t> & num,
			const TinyVector<3,TinyVector<3> > & triangleVector );
  
  void __InTriangle(const Vertex& P,
		    const TinyVector<3, Vertex* > & V,
		    size_t& ncompt);

  void __inout(const size_t& numobject,
	       const int& ttn0,
	       const TinyVector<2,Edge::Pair>& e0,
	       const TinyVector<2,Edge::Pair>& e1,
	       size_t& ii0,
	       size_t& ii1,TriangleCut& K);

  TinyVector<4, real_t>  __EquationPlan(const TinyVector<3, Vertex* > & V);
  void __DeterminatePoint(const size_t& ncase,
			  const TinyVector<2,Edge::Pair> & eo0,
			  const TinyVector<2,Edge::Pair> & eo1,
			  const Vertex & Vo0,
			  const Vertex & Vo1,
			  const TinyVector<3, Vertex* > & V,
			  IntersectionPoints& Pinter);
  void __CalculPoint(const size_t& objectNumber,
		     const size_t& numobject,
		     SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator & currentTriangle,
		     SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator & currentTriangle1,
		     IntersectionPoints & Pinter);

  void __createPointIntersection(const size_t& numobject,
				 const size_t& objectNumber,
				 const Cell*,
				 SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle1,
				 SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle);
  
  std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > __determinateNumber(const int& p,
	const TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >& pointsint);
  void __determinateCase(const int& ncase,
			 const TriangleCut & K,
			 Vertex & A,Vertex & B,Vertex & C,
			 TinyVector<2,TinyVector<2,Edge::Pair> >& e0,
			 TinyVector<2,TinyVector<2,Edge::Pair> >& e1,
			 TinyVector<2,TinyVector<2,Edge::Pair> >& e2,
			 TinyVector<2,int>& tt,
			 TinyVector<2,int>& pp);
  void __addTriangle(const size_t& numobject,
		     const TinyVector<2,TinyVector<2,Edge::Pair> >& numA,
		     const TinyVector<2,TinyVector<2,Edge::Pair> >& numB,
		     const TinyVector<2,TinyVector<2,Edge::Pair> >& numC,
		     const Cell* cell,
		     size_t& kill);
  void __createCase1(int ncase,
		     const TriangleCut& K,
		     const Cell* cell,
		     size_t & kill);

  void __createCase2(int ncase,
		     const TriangleCut& K,
		     const Cell* cell,
		     size_t & kill);

  void __createLocalListIntersection(const size_t& objectNumber,
				     const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
				     TriangleCut & K,
				     const Cell* cell);
  
  TinyVector<3,int> __determinateEdgeCut(const size_t& numobject,
					 const size_t & objectNumber,
				const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
					 const Cell* cell);

  TinyVector<3,size_t> __putEdgeRef(const size_t& ncase,
				    const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
				    TriangleCut& K);

  void __createListTriangle(const TriangleCut& K,
			    const Cell* cell,
			    size_t & kill);

  void __createTrianglesIntersection(const size_t& numobject,
				     const size_t& objectNumber,
				     const size_t& nobject);

  bool __createTriangleSurface(const size_t& nobject,
			       const Shape& S ,
			       const Domain& Omega,
			       std::vector<const Edge*>& cutEdges,
			       const Reference::Representation& ref,
			       const Cell& currentCell);
  void __createSurface(Structured3DMesh& SMesh,
		       const Domain& Omega,
		       const Shape& S ,
		       const Reference::Representation& ref,
		       size_t nobject,
		       std::set<const Cell*>& cuttedHexahedra,
		       std::set<const Cell*>& meshedHexahedra);
  Vertex* __determinateVertex(size_t numobject,
			     const TinyVector<2,TinyVector<2,Edge::Pair> >& e0);
  void __createMeshIntersection(size_t nobjectToTreat,
				const Scene & scene);

  /// @todo FUNCTION TO REMOVE
  static void __getIntersectionReferences(const Intersection& I,
					  std::map<TinyVector<3>, Object*, Internals::__ltv>& otherReferences);
  void plotliste(size_t nobject);
  void plotlistenew(size_t nobject,size_t nobjectToTreat);

  void printpoint(size_t numobject,
		  const TinyVector<2,TinyVector<2,Edge::Pair> >& e0 , TriangleCut K);
  bool triangleplat(size_t numobject,const TinyVector<2,Edge::Pair>& e0 ,
		    const TinyVector<2,Edge::Pair>& e1,
		    const TinyVector<2,Edge::Pair>& e2 );

public:
  Internals()
  {
    ;
  }
};

class SurfaceMeshGenerator::Internals::IntersectionPoints
{
public :
    TinyVector<2,size_t> numpair;
    std::vector< std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > > listofPoints;
    TinyVector< 3,size_t > cutTriangle1;
    TinyVector< 3,size_t > cutTriangle2;

    inline const size_t size() const {
	return listofPoints.size();
    }

    void addPoint(std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >&  V) {
	listofPoints.push_back( V );
    }
  

  //constructor
    IntersectionPoints() {
	numpair=0;
	cutTriangle1=0;
	cutTriangle2=0;
    }

  IntersectionPoints(const IntersectionPoints& P) {
      numpair=P.numpair;
      listofPoints=P.listofPoints;
      cutTriangle1=P.cutTriangle1;
      cutTriangle2=P.cutTriangle2;
  }

  //! Destructor.
  ~IntersectionPoints()
  {
    ;
  }
    
};

class SurfaceMeshGenerator::Internals::TriangleCut
{
public :
    TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > listpairedges;
    TinyVector<3,int> edgecut;
    TinyVector<3,size_t> isInTriangle;
    TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > > pointsIntersection;
    std::vector< std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > > pointsin;
    size_t numobject;
    size_t otherobject;

    //constructor
    TriangleCut() {
    }
    TriangleCut(const TriangleCut& K) {
	listpairedges=K.listpairedges;
	edgecut=K.edgecut;
	isInTriangle=K.isInTriangle;
	pointsIntersection=K.pointsIntersection;
	pointsin=K.pointsin;
	numobject=K.numobject;
	otherobject=K.otherobject;
    }
    TriangleCut(const TinyVector<2,TinyVector<2,Edge::Pair> > & e0,
		const TinyVector<2,TinyVector<2,Edge::Pair> > & e1,
		const TinyVector<2,TinyVector<2,Edge::Pair> > & e2,
		size_t num,size_t num2) {
	listpairedges[0]=e0;
	listpairedges[1]=e1;
	listpairedges[2]=e2;
	numobject=num;
	otherobject=num2;
	edgecut=0;
	isInTriangle=0;
    }
    
    //! Destructor.
    ~TriangleCut()
    {
	;
    }
};

void
SurfaceMeshGenerator::Internals::
__setBoundaryType(const Boundary& B,
		  POVRayReferences& vrRefList,
		  TinyVector<6,bool>& faces)
{
  switch (B.type()) {
  case (Boundary::povRay): {
    const BoundaryPOVRay& bp = dynamic_cast<const BoundaryPOVRay&>(B);
    for (size_t l=0; l<bp.nbPOVRef(); ++l)
      vrRefList[bp.POVRef(l)]++;
    break;
  }
  case (Boundary::structured3DMesh): {
    const BoundaryStructured3DMesh& bs
      = dynamic_cast<const BoundaryStructured3DMesh&>(B);
    for (size_t l=0; l<6; ++l)
      faces[l] = faces[l] || bs.structMesh(l);
    break;
  }
  case (Boundary::surfaceMesh): {
    //! Nothing to do.
    break;
  }
  default: {
    fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}

TinyVector<3, real_t>
SurfaceMeshGenerator::Internals::
__splitEdge(const Edge& e,
	    const Reference::Representation& ref,
	    const Shape& S)
{
  int in = -1;		// number of the vertex inside
  int out = -1;		// same thing for outside

  for (int j=0; j<2; j++) {
    if (!e(j).Ref().isSet(ref)) {
      out = j;
    } else {
      in = j;
    }
  }

  assert((in != -1)&&(out != -1));

  TinyVector<3> vi = e(in);
  TinyVector<3> vo = e(out);
  TinyVector<3> vs = (vi+vo)/2;

  for (int l = 0; l<10; l++) { // 3% error after 5 iterations.
    if(S.inside(vs)) {
      vi = vs;
      vs = (vo+vi)/2;
    } else {
      vo = vs;
      vs = (vo+vi)/2;
    }
  }
  if(!S.inside(vs))
      return vs;
  else
      return vo;
}

void SurfaceMeshGenerator::Internals::
__createListIntersection(const Shape& S,
			 std::vector<const Edge*>& cutEdges,
			 const Reference::Representation& ref,
			 const size_t& objectNumber,
			 const CartesianHexahedron& currentCell) {

    switch (cutEdges.size()) {
	case 3: {
            std::vector<TinyVector<3> > V(cutEdges.size());
	    for(size_t i=0; i<cutEdges.size(); ++i) {
		const Edge& e = *cutEdges[i];
		if(e(0).Ref().isSet(ref))
		    V[i] = (e(0).Vector3() - e(1).Vector3());
		else		
		    V[i] = (e(1).Vector3() - e(0).Vector3());
	    }

	    if ((V[0]^V[1])*V[2] < 0)
            std::swap(cutEdges[1], cutEdges[2]);

	    //! Addes a triangle to the list.
	    (*localTriangleListesEdges[objectNumber]).push_front(
							  TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >());
	    cellList.push_front(&currentCell);

	    //! Sets the triangle vertices (actually just store the edge where it lives).
            TriangleVerticesEdgesList::iterator currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();

	    for(size_t i=0; i<cutEdges.size(); ++i) {
                Edge::Pair e=(*cutEdges[i]);
		TinyVector<2,TinyVector<2,Edge::Pair> > pe;
		pe[0][0]=e;
		pe[1][0]=e;
		pe[0][1]=e;
		pe[1][1]=e;
		(*currentTriangleEdges)[i] = pe;
	    }

	    //! Stores the Edges on which the vertex will be computed.
	    for (size_t i=0; i<cutEdges.size(); ++i)
		(*verticesListesIntersection[objectNumber])[*cutEdges[i]] =
		    new Vertex(Internals::__splitEdge(*cutEdges[i], ref, S));

	    break;
	}
	case 4: {
	    //! Orders the Edges using a map !
	    std::map<Edge::Pair, const Edge*> cutEdgesMap;
	    for(size_t ie=0; ie<cutEdges.size(); ++ie)
		cutEdgesMap[(Edge::Pair)*(cutEdges[ie])] = (cutEdges[ie]);

	    //! Addes a triangle to the list.
	    (*localTriangleListesEdges[objectNumber]).push_front(
							  TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >());

	    cellList.push_front(&currentCell);

            std::vector<TinyVector<3> > V(cutEdges.size());
            std::map<Edge::Pair, const Edge*>::iterator currentCutEdge=cutEdgesMap.begin();
	    for (size_t i=0; i<V.size(); ++i) {
		const Edge& e = *(*currentCutEdge).second;
		if(e(0).Ref().isSet(ref))
		    V[i] = (e(0).Vector3() - e(1).Vector3());
		else
		    V[i] = (e(1).Vector3() - e(0).Vector3());
		++currentCutEdge;
	    }

	    bool swapEdge = ((V[0]^V[1])*V[2] > 0);

	    //! Sets the triangle vertices (actually just store the edge where it lives).
            TriangleVerticesEdgesList::iterator currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();
	    	    
	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge) {
		for(size_t i=0; i<3; ++i) {
                    Edge::Pair e=(currentCutEdge->first);
		    TinyVector<2,TinyVector<2,Edge::Pair> > pe;
		    pe[0][0]=e;
		    pe[1][0]=e;
		    pe[0][1]=e;
		    pe[1][1]=e;
		    (*currentTriangleEdges)[i] = pe;
		    ++currentCutEdge;
		}
	    }
	    else {
		for(int i=2; i>=0; --i) {
                    Edge::Pair e=(currentCutEdge->first);
		    TinyVector<2,Edge::Pair> pe;
		    pe[0]=e;
		    pe[1]=e;
		    (*currentTriangleEdges)[i] = pe;
		    ++currentCutEdge;
		}
	    }
	    for (size_t i=0; i<4; ++i) {
		(*verticesListesIntersection[objectNumber])[*cutEdges[i]] =
		new Vertex(__splitEdge(*cutEdges[i], ref, S));

	    }

	    //! Addes a triangle to the list.
	    (*localTriangleListesEdges[objectNumber]).push_front(
							  TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >());

	    cellList.push_front(&currentCell);

	    currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();
	    
	    //! Sets the triangle vertices (actually just store the edge where it lives).
	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge) {
		for(int i=2; i>=0; --i) {
		    ++currentCutEdge;
		  //  (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
                    Edge::Pair e=(currentCutEdge->first);
		    TinyVector<2,TinyVector<2,Edge::Pair> > pe;
		    pe[0][0]=e;
		    pe[1][0]=e;
		    pe[0][1]=e;
		    pe[1][1]=e;
		    (*currentTriangleEdges)[i] = pe;
		}
	    }
	    else {
		for(size_t i=0; i<3; ++i) {
		    ++currentCutEdge;
		   // (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
                    Edge::Pair e=(currentCutEdge->first);
		    TinyVector<2,TinyVector<2,Edge::Pair> > pe;
		    pe[0][0]=e;
		    pe[1][0]=e;
		    pe[0][1]=e;
		    pe[1][1]=e;
		    (*currentTriangleEdges)[i] = pe;
		}
	    }
	    break;
	}
	case 1:
	case 2: {
	    ffout(3) << "?!\n";
	    break;
	}
    }
}
void SurfaceMeshGenerator::Internals::
__createCutEdges(const Scene& scene,
		 std::vector<ReferenceCounting< std::vector<const Edge*> > > & cutEdges,
		 ObjectReferences& otherReferences,
		 const std::vector<TetrahedronByEdges>::iterator& currentT) {

    //size_t nobjectToTreat = otherReferences.size();

    for(size_t ie=0; ie<6; ++ie) {
	const Edge& e = currentT->edge(ie);
	int num=0;
	for(ObjectReferences::iterator i = otherReferences.begin();
                     i != otherReferences.end(); ++i) {
	    for(size_t n = 0; n<scene.nbObjects(); ++n) {
                Reference::Representation otherRef;
		otherRef.resize(scene.nbObjects());
		if (scene.object(n).reference() == ((*i).first)) {
		    otherRef[n] = true;
		    if ((e(0).Ref().isSet(otherRef)) xor (e(1).Ref().isSet(otherRef))) {
			(*cutEdges[num]).push_back(&e);
		    }
		}
	    }
	    num++;
	}
    }
}


void SurfaceMeshGenerator::Internals::
__calculatePointsIntersection(const Scene& scene,
			      size_t nobjectTotreat,
			      size_t no,
			      size_t no2) {
    size_t nobject=scene.nbObjects();
    if(no< nobject and no2<nobject) {
	for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	{
	    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle1
	 =  (*triangleListesIntersectionEdgesPerHexa[*i][no]).begin();
	 currentTriangle1 !=  (*triangleListesIntersectionEdgesPerHexa[*i][no]).end();
	 ++currentTriangle1) {
		for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle
      =  (*triangleListesIntersectionEdgesPerHexa[*i][no2]).begin();
      currentTriangle !=  (*triangleListesIntersectionEdgesPerHexa[*i][no2]).end();
      ++currentTriangle) {
		    __createPointIntersection(no,no2,*i,currentTriangle1,currentTriangle);
		}
	    }
	}
    }
    else {
	size_t n0,n1;
	if(no< nobject) {
	    n0=no;
	    n1=no2-nobject;
	    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	    {
		if((*triangleListesIntersectionEdgesPerHexa[*i][n0]).size()!=0 and
     (*triangleListesIntersectionPerHexa[*i][n1]).size()!=0) {
		    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle1
	  =  (*triangleListesIntersectionEdgesPerHexa[*i][n0]).begin();
	  currentTriangle1 !=  (*triangleListesIntersectionEdgesPerHexa[*i][n0]).end();
	  ++currentTriangle1) {
			for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle
       =  (*triangleListesIntersectionPerHexa[*i][n1]).begin();
       currentTriangle !=  (*triangleListesIntersectionEdgesPerHexa[*i][n1]).end();
       ++currentTriangle) {
			    __createPointIntersection(n0,n1,*i,currentTriangle1,currentTriangle);
			}
		    }
		}
	    }
	}
	else if(no2<nobject) {
	    n1=no2;
	    n0=no-nobject;
	    //ffout(0)<<"******************* "<<n0<<" "<<n1<<"\n";
	    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	    {
		if((*triangleListesIntersectionEdgesPerHexa[*i][n1]).size()!=0 and
     (*triangleListesIntersectionPerHexa[*i][n0]).size()!=0) {
		    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle1
	  =  (*triangleListesIntersectionPerHexa[*i][n0]).begin();
	  currentTriangle1 !=  (*triangleListesIntersectionPerHexa[*i][n0]).end();
	  ++currentTriangle1) {
			for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle
       =  (*triangleListesIntersectionEdgesPerHexa[*i][n1]).begin();
       currentTriangle !=  (*triangleListesIntersectionEdgesPerHexa[*i][n1]).end();
       ++currentTriangle) {
			    __createPointIntersection(n0,n1,*i,currentTriangle1,currentTriangle);
			}
		    }
		}
		else {
		  //  ffout(0)<<"pas inter dans hexa\n";
		}
	    }
	}
	else {
	    n1=no2-nobject;
	    n0=no-nobject;
	    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	    {
		if((*triangleListesIntersectionPerHexa[*i][n1]).size()!=0 and
     (*triangleListesIntersectionPerHexa[*i][n0]).size()!=0) {
		    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator
	  currentTriangle1 =  (*triangleListesIntersectionPerHexa[*i][n0]).begin();
	  currentTriangle1 !=  (*triangleListesIntersectionPerHexa[*i][n0]).end();
	  ++currentTriangle1) {
			for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator
       currentTriangle =  (*triangleListesIntersectionPerHexa[*i][n1]).begin();
       currentTriangle !=  (*triangleListesIntersectionPerHexa[*i][n1]).end();
       ++currentTriangle) {
			    __createPointIntersection(n0,n1,*i,currentTriangle1,currentTriangle);
			}
		    }
		}
		else {
		    //  ffout(0)<<"pas inter dans hexa\n";
		}
	    }
	}
    }
}

void SurfaceMeshGenerator::Internals::
__calculateListesIntersection(const Scene& scene,
			      ObjectReferences& otherReferences) {
    size_t nobject = scene.nbObjects();
    size_t nobjectToTreat = otherReferences.size();

    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
        SurfaceMeshGenerator::Internals::HexaTetraAssociation::iterator
	         j=hexaTetraAssociation.find(*i);
        std::vector<TetrahedronByEdges>& T = *(((*j).second).first);
	const CartesianHexahedron& currentCell
	    = static_cast<const CartesianHexahedron&>(*(*i));

	triangleListesIntersectionEdgesPerHexa[*i].resize(nobject);
	for(size_t no=0 ; no<nobjectToTreat ; ++no) {
	    triangleListesIntersectionEdgesPerHexa[*i][no]=
	    new SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList;
	}

	for (std::vector<TetrahedronByEdges>::iterator currentT = T.begin();
      currentT < T.end(); ++currentT) {

            std::vector<ReferenceCounting< std::vector<const Edge*> > > cutEdges;
	    cutEdges.resize(nobject);
	    for(size_t no=0 ; no<nobject ; ++no) {
		cutEdges[no]= new std::vector<const Edge*>;
	    }

	    __createCutEdges(scene,cutEdges,otherReferences,currentT);

	    int num=0;
	    for(ObjectReferences::iterator i = otherReferences.begin();
	 i != otherReferences.end(); ++i) {
		for(size_t n = 0; n<scene.nbObjects(); ++n) {
                    Reference::Representation otherRef;
		    otherRef.resize(scene.nbObjects());
		    if (scene.object(n).reference() == ((*i).first)) {
			otherRef[n] = true;
			    __createListIntersection(*(scene.object(n).shape()),
				(*cutEdges[num]),otherRef,num,currentCell);
		    }
		}
		num++;
	    }
	}

	for(size_t no=0 ; no<nobjectToTreat ; ++no) {
	    for (TriangleVerticesEdgesList::iterator t = (*localTriangleListesEdges[no]).begin();
	  t != (*localTriangleListesEdges[no]).end(); ++t) {
		(*triangleListesIntersectionEdges[no]).push_front(*t);
		(*localTriangleList2Edges[no]).push_front(&(*(*triangleListesIntersectionEdges[no]).begin()));
		(*triangleListesIntersectionEdgesPerHexa[*i][no]).push_front(*t);

	    }
	}

	for(size_t no=0 ; no<nobject ; ++no) {
	    (*localTriangleListesEdges[no]).clear();
	    (*localTriangleList2Edges[no]).clear();
	}
    }

}

void SurfaceMeshGenerator::Internals::printpoint(size_t numobject,
						 const TinyVector<2,TinyVector<2,Edge::Pair> >& e0 , TriangleCut K) {
    Vertex V0;
    if(e0[0][0]==e0[1][0])
	V0=(*(*verticesListesIntersection[numobject])[e0[0][0]]);
    else {
        std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0;
	p0.first=e0;
	TinyVector<2,size_t> num;
	num[0]=K.numobject;
	num[1]=K.otherobject;
	p0.second=num;
	SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	    ip0=listVerticesIntersectionPerEdges.find(p0);
	if(ip0!=listVerticesIntersectionPerEdges.end())
	    V0 =*(*ip0).second;
	else
	    ffout(0)<<"point exi pas\n";
    }
    ffout(0)<<V0.Vector3()[0]<<" "<<V0.Vector3()[1]<<" "<<V0.Vector3()[2]<<"\n";
}

bool SurfaceMeshGenerator::Internals::triangleplat(size_t numobject,const TinyVector<2,Edge::Pair>& e0 ,
						   const TinyVector<2,Edge::Pair>& e1,
						   const TinyVector<2,Edge::Pair>& e2 ) {


    Vertex V0,V1,V2;
    real_t eps=1e-13;
    if(e0[0]==e0[1] and e1[0]==e1[1] and e2[0]==e2[1]) {
	V0=(*(*verticesListesIntersection[numobject])[e0[0]]);
	V1=(*(*verticesListesIntersection[numobject])[e1[0]]);
	V2=(*(*verticesListesIntersection[numobject])[e2[0]]);
	real_t normV0V1=Norm(V0.Vector3()-V1.Vector3());
	real_t normV0V2=Norm(V0.Vector3()-V2.Vector3());
	real_t normV1V2=Norm(V2.Vector3()-V1.Vector3());
	if(normV0V1>eps and normV0V2>eps and normV1V2>eps) {
	    return false;
	}
	else
	    return true;
    }
    else
	return false;
}

void SurfaceMeshGenerator::Internals::plotliste(size_t nobject) {

std::ofstream sortie2("liste2.mesh");

    sortie2<<"MeshVersionFormatted 1"<<" \n";
    sortie2<<" \n";
    sortie2<<"Dimension"<<" \n";
    sortie2<<"3"<<" \n";
    sortie2<<" \n";
    sortie2<<"Vertices"<<" \n";
    size_t nn=0;
    for(size_t no=0;no<nobject;++no)
	nn+=(*triangleListesIntersectionEdges[no]).size();
    sortie2<<3*nn<<"\n";
    for(size_t nz=0;nz<nobject;++nz) {
	for(std::list<TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > >::iterator currentTriangle
     = (*triangleListesIntersectionEdges[nz]).begin();
     currentTriangle != (*triangleListesIntersectionEdges[nz]).end();
     ++currentTriangle) {
	    const Edge& e0=(*currentTriangle)[0][0][0];
	    const Edge& e1=(*currentTriangle)[1][0][0];
	    const Edge& e2=(*currentTriangle)[2][0][0];
	    const Vertex& V0=(*(*verticesListesIntersection[nz])[e0]);
	    const Vertex& V1=(*(*verticesListesIntersection[nz])[e1]);
	    const Vertex& V2=(*(*verticesListesIntersection[nz])[e2]);

	    sortie2<<V0.Vector3()[0]<<" "<<V0.Vector3()[1]<<" "<<V0.Vector3()[2]<<" 0 \n";
	    sortie2<<V1.Vector3()[0]<<" "<<V1.Vector3()[1]<<" "<<V1.Vector3()[2]<<" 0 \n";
	    sortie2<<V2.Vector3()[0]<<" "<<V2.Vector3()[1]<<" "<<V2.Vector3()[2]<<" 0 \n";
	}
    }
    sortie2<<" \n";
    sortie2<<"Triangles"<<"\n";
    sortie2<<nn<<"\n";

    for(size_t nj=0;nj<nn;++nj) {
	sortie2<<3*nj+1<<" "<<3*nj+2<<" "<<3*nj+3;
	if(nj<(*triangleListesIntersectionEdges[0]).size())
	    sortie2<<" 2 \n";
	else if(nj<(*triangleListesIntersectionEdges[0]).size()+(*triangleListesIntersectionEdges[1]).size())
	    sortie2<<" 3 \n";
	else
	    sortie2<<" 4 \n";
    }
    sortie2<<"End"<<" \n";
}

void SurfaceMeshGenerator::Internals::plotlistenew(size_t nobject,size_t nobjectToTreat) {

    std::ofstream sortie2("newinter.mesh");

    sortie2<<"MeshVersionFormatted 1"<<" \n";
    sortie2<<" \n";
    sortie2<<"Dimension"<<" \n";
    sortie2<<"3"<<" \n";
    sortie2<<" \n";
    sortie2<<"Vertices"<<" \n";
    size_t nn=0;
    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
	for(size_t no=0;no<nobjectToTreat;++no) {
	    nn+=(*triangleListesIntersectionPerHexa[*i][no]).size();
	}
    }
    sortie2<<3*nn<<"\n";

    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
	for(size_t nz=0;nz<nobjectToTreat;++nz) {
	    for(TriangleVerticesEdgesList::iterator currentTriangle
	 = (*triangleListesIntersectionPerHexa[*i][nz]).begin();
	 currentTriangle != (*triangleListesIntersectionPerHexa[*i][nz]).end();
	 ++currentTriangle) {
		const TinyVector<2,TinyVector<2,Edge::Pair> >& e0=(*currentTriangle)[0];
		const TinyVector<2,TinyVector<2,Edge::Pair> >& e1=(*currentTriangle)[1];
		const TinyVector<2,TinyVector<2,Edge::Pair> >& e2=(*currentTriangle)[2];
		Vertex V0=(*__determinateVertex(nz,e0));
		Vertex V1=(*__determinateVertex(nz,e1));
		Vertex V2=(*__determinateVertex(nz,e2));
		sortie2<<V0.Vector3()[0]<<" "<<V0.Vector3()[1]<<" "<<V0.Vector3()[2]<<" 0 \n";
		sortie2<<V1.Vector3()[0]<<" "<<V1.Vector3()[1]<<" "<<V1.Vector3()[2]<<" 0 \n";
		sortie2<<V2.Vector3()[0]<<" "<<V2.Vector3()[1]<<" "<<V2.Vector3()[2]<<" 0 \n";
	    }
	}
    }
    sortie2<<" \n";
    sortie2<<"Triangles"<<"\n";
    sortie2<<nn<<"\n";

    for(size_t nj=0;nj<nn;++nj) {
	sortie2<<3*nj+1<<" "<<3*nj+2<<" "<<3*nj+3;
	sortie2<<" 4 \n";
    }
    sortie2<<"End"<<" \n";
}


Vertex* SurfaceMeshGenerator::Internals::__determinateVertex(size_t numobject,
							    const TinyVector<2,TinyVector<2,Edge::Pair> >& e0) {
    Vertex* V0;
    if(e0[0][0]==e0[0][1] and e0[1][0]==e0[1][1] and e0[1][0]==e0[0][1]) {
	//ffout(0)<<"I search in verticesListesIntersection[numobject]\n";
	V0=((*verticesListesIntersection[numobject])[e0[0][0]]);
    }
    else {
        std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0;
	p0.first=e0;
	TinyVector<2,size_t> num;
	num[0]=0;
	num[1]=0;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	    ip0=listVerticesIntersectionPerEdges.find(p0);
	if(ip0!=listVerticesIntersectionPerEdges.end())
	    V0 =(*ip0).second;
	else
	    ffout(0)<<"point exi pas\n";
    }
    return V0;
}

size_t SurfaceMeshGenerator::Internals::
__IsInTriangle(const TinyVector<2,size_t> & num,const TinyVector<3,TinyVector<3> > & triangleVector ) {

    real_t det,eps=-1e-10;
    const TinyVector<3>& V02=triangleVector[0];
    const TinyVector<3>& V12=triangleVector[1];
    const TinyVector<3>& P0=triangleVector[2];
    det=V02[num[0]]*V12[num[1]]-V02[num[1]]*V12[num[0]];

    if(det<eps or det>-eps) {
	TinyMatrix<2,2> mat;
	mat(0,0)=V02[num[0]];
	mat(1,0)=V02[num[1]];
	mat(0,1)=V12[num[0]];
	mat(1,1)=V12[num[1]];
	TinyVector<2> bary,secondmb;
	secondmb[0]=P0[num[0]];
	secondmb[1]=P0[num[1]];
	bary=mat.invert()*secondmb;
	real_t temp=(1.-bary[0]-bary[1]);
	if(bary[0]>=eps && bary[1]>=eps && temp>=eps) {
	    return 1;
	}
	else {
	    return 0;
	}
    }
    else
	return 1;
}

void SurfaceMeshGenerator::Internals::
__InTriangle(const Vertex& P,
	     const TinyVector<3, Vertex* > & V,
	     size_t& compt) {

    compt=0;

    TinyVector<3,TinyVector<3> >  triangleVector;
    triangleVector[0]=-(*V[2]).Vector3() + (*V[0]).Vector3();
    triangleVector[1]= -(*V[2]).Vector3() + (*V[1]).Vector3();
    triangleVector[2]=P.Vector3()-(*V[2]).Vector3();
    TinyVector<2,size_t>  num;
				
    num[0]=0;
    num[1]=1;
    size_t ajout=__IsInTriangle(num,triangleVector);
    compt+=ajout;

    num[0]=0;
    num[1]=2;
    ajout=__IsInTriangle(num,triangleVector);
    compt+=ajout;

    num[0]=1;
    num[1]=2;
    ajout=__IsInTriangle(num,triangleVector);
    compt+=ajout;
    
}

TinyVector<4, real_t>  SurfaceMeshGenerator::Internals::
__EquationPlan(const TinyVector<3, Vertex* > & V){

    //equation of plan

    TinyVector<3> V01=(*V[1]).Vector3()-(*V[0]).Vector3();
    TinyVector<3> V12=(*V[2]).Vector3()-(*V[1]).Vector3();
    TinyVector<3> V02=(*V[2]).Vector3()-(*V[0]).Vector3();

    TinyVector<3> coeffo;
    coeffo=V01^V02;
    real_t d2 = -(coeffo*(*V[0]).Vector3());

    TinyVector<4> coeff;
    coeff[0]=coeffo[0];
    coeff[1]=coeffo[1];
    coeff[2]=coeffo[2];
    coeff[3]=d2;

    return coeff;
    
}

void SurfaceMeshGenerator::Internals::
__DeterminatePoint(const size_t& ncase,
		   const TinyVector<2,Edge::Pair> & eo0,
		   const TinyVector<2,Edge::Pair> & eo1,
		   const Vertex & Vo0,
		   const Vertex & Vo1,
		   const TinyVector<3, Vertex* > & V,
		   IntersectionPoints& Pinter) {
    std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p1,p0;
    TinyVector<2,TinyVector<2,Edge::Pair> > pt1,pt0;
    pt0[0]=eo0;
    pt0[1]=eo1;
    pt1[0]=eo1;
    pt1[1]=eo0;
    p1.first=pt1;
    p0.first=pt0;
    TinyVector<2,size_t> nuum;
    nuum[0]=Pinter.numpair[0];
    nuum[1]=Pinter.numpair[1];
    p1.second=nuum;
    p0.second=nuum;

    real_t epsilon=1e-10;
    real_t pscalar,k;
    size_t num;
    Vertex P;
    TinyVector<4> coeffo=__EquationPlan(V);
    TinyVector<3> coeff;
    coeff[0]=coeffo[0];
    coeff[1]=coeffo[1];
    coeff[2]=coeffo[2];
    real_t d=coeffo[3];

    TinyVector<3> Vo01 = Vo1.Vector3() - Vo0.Vector3();
    TinyVector<3> V01 = (*V[1]).Vector3() - (*V[0]).Vector3();
    TinyVector<3> V12 = (*V[2]).Vector3() - (*V[1]).Vector3();
    TinyVector<3> V02 = (*V[2]).Vector3() - (*V[0]).Vector3();
    
    real_t norm1=Norm(Vo01);
    pscalar=coeff*Vo01;
    num=0;
    if(std::abs(pscalar)>1e-10) {
	k=-(coeff*Vo0.Vector3()+d)/pscalar;
	P=Vo0+k*Vo01;
	
	TinyVector<3> V0P=P.Vector3()-(*V[0]).Vector3();
	TinyVector<3> V1P=P.Vector3()-(*V[1]).Vector3();
	TinyVector<3> V2P=P.Vector3()-(*V[2]).Vector3();

	real_t norm2=Norm(P.Vector3()-Vo0.Vector3());
	real_t norm3=Norm(P.Vector3()-Vo1.Vector3());
	real_t inV01=Norm(V01^V0P);
	real_t inV12=Norm(V12^V1P);
	real_t inV02=Norm(V02^V2P);

	if(norm2>epsilon and norm3>epsilon and std::abs((norm2+norm3)-norm1) < epsilon ) {
	    if(ncase<3) {
		__InTriangle(P,V,num);
		if(num==3) {
		    if(p1.first[0][0]!=p1.first[0][1] or p1.first[1][0]!=p1.first[1][1])
			ffout(0)<<"un new intersect============\n";
		    if (listVerticesIntersectionPerEdges.find(p1) == listVerticesIntersectionPerEdges.end()
	  and listVerticesIntersectionPerEdges.find(p0) == listVerticesIntersectionPerEdges.end()) {
			listVerticesIntersectionPerEdges[p0]=new Vertex (P.Vector3());
			Pinter.addPoint(p0);
		    }
		    else if(listVerticesIntersectionPerEdges.find(p1) != listVerticesIntersectionPerEdges.end()){
			Vertex Ptemp=(*listVerticesIntersectionPerEdges[p1]);
			Pinter.addPoint(p1);
		    }
		    else if(listVerticesIntersectionPerEdges.find(p0) != listVerticesIntersectionPerEdges.end()){
			Vertex Ptemp=(*listVerticesIntersectionPerEdges[p0]);
			Pinter.addPoint(p0);
		    }
		    else {
			ffout(0)<<"pbbbbb\n";
		    }
		    //if(norm2>epsilon and norm3>epsilon)
		    Pinter.cutTriangle1[ncase]=Pinter.size();
		}
	    }
	    else if(inV01> epsilon and inV02> epsilon and inV12> epsilon ) {
		__InTriangle(P,V,num);
		if(num==3) {
		    if(p1.first[0][0]!=p1.first[0][1] or p1.first[1][0]!=p1.first[1][1])
			ffout(0)<<"un new intersect============\n";
		    if (listVerticesIntersectionPerEdges.find(p1) == listVerticesIntersectionPerEdges.end()
	  and listVerticesIntersectionPerEdges.find(p0) == listVerticesIntersectionPerEdges.end()) {
			listVerticesIntersectionPerEdges[p0]=new Vertex (P.Vector3());
			Pinter.addPoint(p0);
		    }
		    else if(listVerticesIntersectionPerEdges.find(p1) != listVerticesIntersectionPerEdges.end()){
			Vertex Ptemp=(*listVerticesIntersectionPerEdges[p1]);
			if(Ptemp.Vector3()==P.Vector3())
			    Pinter.addPoint(p1);
			else {
			    TinyVector<2,size_t> temp;
			    temp[0]=Pinter.numpair[1];
			    temp[1]=Pinter.numpair[0];
			    p1.second=temp;
			    listVerticesIntersectionPerEdges[p1]=new Vertex (P.Vector3());
			    Pinter.addPoint(p1);
			}
		    }
		    else if(listVerticesIntersectionPerEdges.find(p0) != listVerticesIntersectionPerEdges.end()){
			Vertex Ptemp=(*listVerticesIntersectionPerEdges[p0]);
			if(Ptemp.Vector3()==P.Vector3())
			    Pinter.addPoint(p0);
			else {
			    TinyVector<2,size_t> temp;
			    temp[0]=Pinter.numpair[1];
			    temp[1]=Pinter.numpair[0];
			    p0.second=temp;
			    listVerticesIntersectionPerEdges[p0]=new Vertex (P.Vector3());
			    Pinter.addPoint(p0);
			}

		    }
		    else {
			ffout(0)<<"pbbbbb\n";
		    }
		}
	    }
	}
    }
}

void SurfaceMeshGenerator::Internals::
__CalculPoint(const size_t& objectNumber,const size_t& numobject,
	      SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator & currentTriangle,
	      SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator & currentTriangle1,
	      IntersectionPoints& Pinter) {

    //ffout(0) <<"here ok\n";
    size_t num1=objectNumber,num0=numobject;
    
    TinyVector<3, Vertex* > V012;
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e0=((*currentTriangle1))[0];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e1=((*currentTriangle1))[1];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e2=((*currentTriangle1))[2];
    V012[0] = __determinateVertex(num0,e0);
    V012[1] = __determinateVertex(num0,e1);
    V012[2] = __determinateVertex(num0,e2);

    TinyVector<3, Vertex* > Vo012;
    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo0=((*currentTriangle))[0];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo1=((*currentTriangle))[1];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo2=((*currentTriangle))[2];
    Vo012[0] = __determinateVertex(num1,eo0);
    Vo012[1] = __determinateVertex(num1,eo1);
    Vo012[2] = __determinateVertex(num1,eo2);

    //for each edge of the triangle V0V1V2
    Pinter.numpair[0]=num0;
    Pinter.numpair[1]=num1;
    TinyVector<2,Edge::Pair> ee0,ee1,ee2,eeo0,eeo1,eeo2;
    ee0[0]=e0[0][0];
    ee0[1]=e0[1][0];
    ee1[0]=e1[0][0];
    ee1[1]=e1[1][0];
    ee2[0]=e2[0][0];
    ee2[1]=e2[1][0];
    eeo0[0]=eo0[0][0];
    eeo0[1]=eo0[1][0];
    eeo1[0]=eo1[0][0];
    eeo1[1]=eo1[1][0];
    eeo2[0]=eo2[0][0];
    eeo2[1]=eo2[1][0];
    
    __DeterminatePoint(0,ee0,ee1,(*V012[0]),(*V012[1]),Vo012,Pinter);
    __DeterminatePoint(1,ee0,ee2,(*V012[0]),(*V012[2]),Vo012,Pinter);
    __DeterminatePoint(2,ee1,ee2,(*V012[1]),(*V012[2]),Vo012,Pinter);


    __DeterminatePoint(3,eeo0,eeo1,(*Vo012[0]),(*Vo012[1]),V012,Pinter);
    __DeterminatePoint(3,eeo0,eeo2,(*Vo012[0]),(*Vo012[2]),V012,Pinter);
    __DeterminatePoint(3,eeo1,eeo2,(*Vo012[1]),(*Vo012[2]),V012,Pinter);
    
}

void SurfaceMeshGenerator::Internals::
__inout(const size_t& numobject,const int & ttn0,const TinyVector<2,Edge::Pair>& e0,
	const TinyVector<2,Edge::Pair>& e1,size_t& ii0,size_t& ii1,TriangleCut& K) {

    size_t& re0=(*edgesRefCreate[numobject])[e0[0]];
    size_t& re1=(*edgesRefCreate[numobject])[e1[0]];
    
  ii0=0;
  ii1=0;
  //if(e0[0]!=e0[1])
    //  re0=2;
  //if(e1[0]!=e1[1])
    //  re1=2;
  
  if(re0==1 and re1==1) {
      ffout(0)<<"--------------- re ==1 1\n";
      if(ttn0!=0)
	  ffout(0)<<"-- cas indetermine\n";
  }
  else if((re0+re1==1)) {
      ffout(0)<<"-------------- re ==1 2\n";
    if(ttn0!=0) {
      //ffout(0)<<"-- 1 in 0 out on sait traite\n";
      ii0=re0;
      ii1=re1;
    }
  }
  else if((re0+re1==3)) {
      ffout(0)<<"------------- re ==1 3\n";

    if(ttn0==0) {
      //ffout(0)<<"-- 1 2 pas coupe\n";
      re0=2;
      re1=2;
    }
    else {
      //ffout(0)<<"-- 1 2 on sait traite\n";
      if(re0==1) {
	ii0=0;
	ii1=1;
	re0=0;
      }
      else {
	ii0=1;
	ii1=0;
	re1=0;
      }
    }
  }
  else if( ttn0==0 and ( (re0==0 and re1==2) or (re0==2 and re1==0) ) ) {
      //ffout(0)<<"new rajout------------\n";
      re0=2;
      re1=2;
  }
  else if(re0+re1==4 and ttn0==1) {
      ffout(0)<<"warning edge ref 2 cut \n";
      printpoint(numobject,e0,K);
      printpoint(numobject,e1,K);
      re0=0;
      re1=0;
  }
  //     else
  //ffout(0)<<"--0 out 0 out rien a faire\n";

}

void SurfaceMeshGenerator::Internals::
__createPointIntersection(const size_t& numobject,const size_t& objectNumber,
			  const Cell* cell,
			  SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle1,
			  SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::const_iterator currentTriangle) {
    ObjectPair objectp(numobject,objectNumber);

    //ffout(0)<< "createpointintersection "<<numobject<<" "<<objectNumber<<"\n";
    //ffout(0)<<"*************************\n";

    PairTriangleEdges pTriangle;
    pTriangle.first=&(*currentTriangle1);
    pTriangle.second=&(*currentTriangle);

    IntersectionPoints Pinter;
    
    __CalculPoint(objectNumber,numobject,currentTriangle,currentTriangle1,Pinter);

    TinyVector<3,size_t> pintercut=Pinter.cutTriangle1;

    if(pintercut[0]+pintercut[1]+pintercut[2]!=0) {
	//ffout(0)<<"le tr est cut\n";
	if((listVertexIntersectionPerPairEdges[objectp]).find(pTriangle)==
    (listVertexIntersectionPerPairEdges[objectp]).end()) {
	    //ffout(0) << "rajout de pTriangle\n";
	    (listVertexIntersectionPerPairEdges[objectp])[pTriangle] = Pinter;
	}
    }
    else if(Pinter.size()!=0 and numobject<objectNumber) {
	(listVertexIntersectionPerPairEdges[objectp])[pTriangle] = Pinter;
    }

    if((listVertexIntersectionPerPairEdges[objectp]).find(pTriangle)!=
       (listVertexIntersectionPerPairEdges[objectp]).end() and
       numobject<objectNumber) {
	TinyVector<3,size_t>& cutTr2=
	(listVertexIntersectionPerPairEdges[objectp])[pTriangle].cutTriangle2;

	for(size_t i=0 ; i<Pinter.size() ; ++i) {
	    real_t epsilon=1e-10;
	    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo0=((*currentTriangle))[0];
	    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo1=((*currentTriangle))[1];
	    const TinyVector<2,TinyVector<2,Edge::Pair> >& eo2=((*currentTriangle))[2];
	    const Vertex& Vo0 = *__determinateVertex(objectNumber,eo0);
	    const Vertex& Vo1 = *__determinateVertex(objectNumber,eo1);
	    const Vertex& Vo2 = *__determinateVertex(objectNumber,eo2);
            std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >
		num=((listVertexIntersectionPerPairEdges[objectp])[pTriangle].listofPoints[i]);
	    Vertex P;
	    if(listVerticesIntersectionPerEdges.find(num)!=listVerticesIntersectionPerEdges.end()) {
		P=(*listVerticesIntersectionPerEdges[num]);
	    }

	    real_t Vo01=Norm(Vo1.Vector3()-Vo0.Vector3());
	    real_t Vo12=Norm(Vo2.Vector3()-Vo1.Vector3());
	    real_t Vo02=Norm(Vo2.Vector3()-Vo0.Vector3());
	    real_t norm0=Norm(P.Vector3()-Vo0.Vector3());
	    real_t norm1=Norm(P.Vector3()-Vo1.Vector3());
	    real_t norm2=Norm(P.Vector3()-Vo2.Vector3());
	    //for filter points
	    real_t eps=1e-10;
	    if(norm0>eps and norm1>eps and std::abs((norm0+norm1)-Vo01)<epsilon) {
		cutTr2[0]=i+1;
	    }
	    if(norm0>eps and norm2>eps and std::abs((norm0+norm2)-Vo02)<epsilon) {
		cutTr2[1]=i+1;
	    }
	    if(norm2>eps and norm1>eps and std::abs((norm2+norm1)-Vo12)<epsilon) {
		cutTr2[2]=i+1;
	    }
	}
    }
}	


std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > SurfaceMeshGenerator::Internals::
__determinateNumber(const int& p,
    const TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >& pointsint) {

    if(p==0) {
	return pointsint[0];
    }
    else if(p==1) {
	return pointsint[1];
    }
    else {
	return pointsint[2];
    }
}

void SurfaceMeshGenerator::Internals::
__addTriangle(const size_t& numobject,
	      const TinyVector<2,TinyVector<2,Edge::Pair> >& numA,
	      const TinyVector<2,TinyVector<2,Edge::Pair> >& numB,
	      const TinyVector<2,TinyVector<2,Edge::Pair> >& numC,
	      const Cell* cell,
	      size_t& kill) {

    TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > trianglebis;
    trianglebis[0]=numA;
    trianglebis[1]=numB;
    trianglebis[2]=numC;
    (*listTriangleintersection[numobject]).push_back(trianglebis);
    localListTriangleintersection.push_back(trianglebis);
    (*triangleListesIntersectionPerHexa[cell][numobject]).push_front(trianglebis);
    kill=1;
}

void SurfaceMeshGenerator::Internals::
__determinateCase(const int& ncase,
		  const TriangleCut & K,
		  Vertex & A,Vertex & B,Vertex & C,
		  TinyVector<2,TinyVector<2,Edge::Pair> >& e0,
		  TinyVector<2,TinyVector<2,Edge::Pair> >& e1,
		  TinyVector<2,TinyVector<2,Edge::Pair> >& e2,
		  TinyVector<2,int>& tt,
		  TinyVector<2,int>& pp) {

    const TinyVector<3,int>& tt2=K.edgecut;
    const size_t& numobject=K.numobject;
    Vertex V0,V1,V2;
    if(K.listpairedges[0][0][0]==K.listpairedges[0][1][0])
	V0=(*(*verticesListesIntersection[numobject])[K.listpairedges[0][0][0]]);
    else {
        std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0;
	p0.first=K.listpairedges[0];
	TinyVector<2,size_t> num;
	num[0]=K.numobject;
	num[1]=K.otherobject;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip0=listVerticesIntersectionPerEdges.find(p0);
	if(ip0!=listVerticesIntersectionPerEdges.end())
	    V0 =*(*ip0).second;
    }
    if(K.listpairedges[1][0][0]==K.listpairedges[1][1][0])
	V1=(*(*verticesListesIntersection[numobject])[K.listpairedges[1][0][0]]);
    else {
        std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0;
	p0.first=K.listpairedges[1];
	TinyVector<2,size_t> num;
	num[0]=0;
	num[1]=0;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip1=listVerticesIntersectionPerEdges.find(p0);
	if(ip1!=listVerticesIntersectionPerEdges.end())
	    V1 =*(*ip1).second;
    }
    
    if(K.listpairedges[2][0][0]==K.listpairedges[2][1][0])
	V2=(*(*verticesListesIntersection[numobject])[K.listpairedges[2][0][0]]);
    else {
        std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0;
	p0.first=K.listpairedges[2];
	TinyVector<2,size_t> num;
	num[0]=0;
	num[1]=0;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip2=listVerticesIntersectionPerEdges.find(p0);
	if(ip2!=listVerticesIntersectionPerEdges.end())
	    V2 =*(*ip2).second;
    }
    

    if(ncase==0) {
	tt[0]=tt2[0];
	tt[1]=tt2[1];
	pp[0]=0;
	pp[1]=1;
	A=V0;
	e0=K.listpairedges[0];
	if(tt[0]==0 and tt[1]==1) {
	    B=V2;
	    e1=K.listpairedges[2];
	}
	if(tt[0]==1 and tt[1]==0) {
	    C=V1;
	    e2=K.listpairedges[1];
	}
    }
    else if(ncase==1) {
	tt[0]=tt2[0];
	tt[1]=tt2[2];
	pp[0]=0;
	pp[1]=2;
	A=V1;
	e0=K.listpairedges[1];
	if(tt[0]==0 and tt[1]==1) {
	    B=V2;
	    e1=K.listpairedges[2];
	}
	if(tt[0]==1 and tt[1]==0) {
	    C=V0;
	    e2=K.listpairedges[0];
	}
    }
    else if(ncase==2) {
	tt[0]=tt2[1];
	tt[1]=tt2[2];
	pp[0]=1;
	pp[1]=2;
	A=V2;
	e0=K.listpairedges[2];
	if(tt[0]==0 and tt[1]==1) {
	    B=V0;
	    e1=K.listpairedges[0];
	}
	if(tt[0]==1 and tt[1]==0) {
	    C=V1;
	    e2=K.listpairedges[1];
	}
    }


}
void SurfaceMeshGenerator::Internals::
__createCase1(int ncase,
	      const TriangleCut& K,
	      const Cell* cell,
	      size_t & kill) {
    const size_t& numobject=K.numobject;
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e0=K.listpairedges[0];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e1=K.listpairedges[1];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e2=K.listpairedges[2];
    Vertex V0,V1,V2;
    std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > p0,p1,p2;

    if(e0[0][0]==e0[1][0])
	V0 = *((*verticesListesIntersection[numobject])[e0[0][0]]);
    else {
	p0.first=e0;
	TinyVector<2,size_t> num;
	num[0]=K.numobject;
	num[1]=K.otherobject;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip0=listVerticesIntersectionPerEdges.find(p0);
	if(ip0!=listVerticesIntersectionPerEdges.end())
	    V0 =*(*ip0).second;
    }
    if(e1[0][0]==e1[1][0])
	V1 = *((*verticesListesIntersection[numobject])[e1[0][0]]);
    else {
	p1.first=e1;
	TinyVector<2,size_t> num;
	num[0]=K.numobject;
	num[1]=K.otherobject;
	p0.second=num;
	SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip1=listVerticesIntersectionPerEdges.find(p1);
	if(ip1!=listVerticesIntersectionPerEdges.end())
	    V1 =*(*ip1).second;
    }
    if(e2[0][0]==e2[1][0])
	V2 = *((*verticesListesIntersection[numobject])[e2[0][0]]);
    else {
	p2.first=e2;
	TinyVector<2,size_t> num;
	num[0]=K.numobject;
	num[1]=K.otherobject;
	p0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip2=listVerticesIntersectionPerEdges.find(p2);
	if(ip2!=listVerticesIntersectionPerEdges.end())
	    V2 =*(*ip2).second;
    }
    const TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >&
	pointsint=K.pointsIntersection;
    const std::vector< std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >  >&
	pointsin=K.pointsin;
    const int& numberin=pointsin.size();
    Vertex A=V0,B=V1,C=V2;
    TinyVector<2,TinyVector<2,Edge::Pair> > eA=e0,eB=e1,eC=e2;
    std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > numA,numB,numC,numD;

    TinyVector<2,int> tt;
    TinyVector<2,int> pp;

    __determinateCase(ncase,K,A,B,C,eA,eB,eC,tt,pp);

    std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > pA,pB;
    TinyVector<2,size_t> nuum;
    nuum[0]=0;
    nuum[1]=0;
    pA.second=nuum;
    pB.second=nuum;
    pA.first=eA;
    pB.first=eB;
    numA=pA;
    if(numberin==0) {
	if(tt[0]==1) {
	    numB=__determinateNumber(pp[0],pointsint);

	    if(listVerticesIntersectionPerEdges.find(numB)!=listVerticesIntersectionPerEdges.end()) {
		B=(*listVerticesIntersectionPerEdges[numB]);
	    }
	    else {
		ffout(0)<<"1 "<<pp[0]<<" pbs point inexistant\n";
                std::exit(1);
	    }
	    if(tt[1]==1) {

		numC=__determinateNumber(pp[1],pointsint);
		if(listVerticesIntersectionPerEdges.find(numC)!=listVerticesIntersectionPerEdges.end()) {
		    C=(*listVerticesIntersectionPerEdges[numC]);
		}
		else {
		    ffout(0)<<"2 "<<pp[1]<<"  pbs point inexistant\n";
                    std::exit(1);
		}
		__addTriangle(numobject,numA.first,numB.first,numC.first,cell,kill);

	    }
	else {
	    ffout(0) <<"pbs 10\n";
	    printpoint(numobject,K.listpairedges[0],K);
	    printpoint(numobject,K.listpairedges[1],K);
	    printpoint(numobject,K.listpairedges[2],K);
	    /*listpoints.push_back(new Vertex(C.Vector3()));
	    numC=(listpoints.size()-1);
	    __addTriangle(numobject,numA,numB,numC,kill);
	    */
	}
    }
    else  {
	if(tt[1]==1) {
	    ffout(0)<<"pbs 11\n";
	    printpoint(numobject,K.listpairedges[0],K);
	    printpoint(numobject,K.listpairedges[1],K);
	    printpoint(numobject,K.listpairedges[2],K);
	    /* numC=__determinateNumber(pp[1],pointsint);
	  C=(*listpoints[numC]);
	  listpoints.push_back(new Vertex(A.Vector3()));
	  numA=(listpoints.size()-1);
	  listpoints.push_back(new Vertex(B.Vector3()));
	  numC=(listpoints.size()-1);
	  __addTriangle(numobject,numA,numB,numC,kill);*/
	}
	else {
	    ffout(0) <<"pbs 111\n";
	    printpoint(numobject,K.listpairedges[0],K);
	    printpoint(numobject,K.listpairedges[1],K);
	    printpoint(numobject,K.listpairedges[2],K);
	    
	}
    }
  }
  else if(numberin==1 or numberin==2) {
      
      numD=(pointsin[0]);
      if(listVerticesIntersectionPerEdges.find(numD)!=listVerticesIntersectionPerEdges.end()) {
      Vertex D=(*listVerticesIntersectionPerEdges[numD]);
      }
      else {
	  ffout(0)<<"3 "<<pp[0]<<"  pbs point inexistant\n";
          std::exit(1);
      }
      
      if(tt[0]==1) {
	  numB=__determinateNumber(pp[0],pointsint);
	  if(listVerticesIntersectionPerEdges.find(numB)!=listVerticesIntersectionPerEdges.end()) {
	      B=(*listVerticesIntersectionPerEdges[numB]);
	  }
	  else {
	      ffout(0)<<"4 "<<pp[0]<<"  pbs point inexistant\n";
              std::exit(1);
	  }

	  if(tt[1]==1) {
	      numC=__determinateNumber(pp[1],pointsint);
	      if(listVerticesIntersectionPerEdges.find(numC)!=listVerticesIntersectionPerEdges.end()) {
	      C=(*listVerticesIntersectionPerEdges[numC]);
	      }
	      else {
		  ffout(0)<<"5 "<<pp[1]<<"  pbs point inexistant\n";
                  std::exit(1);
	      }
	      __addTriangle(numobject,numA.first,numB.first,numD.first,cell,kill);
	      __addTriangle(numobject,numA.first,numD.first,numC.first,cell,kill);
	  }
	  else {
	      ffout(0)<<"-------- warning trou in 0\n";
	      printpoint(numobject,K.listpairedges[0],K);
	      printpoint(numobject,K.listpairedges[1],K);
	      printpoint(numobject,K.listpairedges[2],K);	
	      __addTriangle(numobject,numA.first,numB.first,numD.first,cell,kill);
	  }
      }
      else if(tt[1]==1) {
	  ffout(0)<<"-------- warning trou in\n";
	  printpoint(numobject,K.listpairedges[0],K);
	  printpoint(numobject,K.listpairedges[1],K);
	  printpoint(numobject,K.listpairedges[2],K);	
	  numB=__determinateNumber(pp[1],pointsint);
	  if(listVerticesIntersectionPerEdges.find(numB)!=listVerticesIntersectionPerEdges.end()) {
	      B=(*listVerticesIntersectionPerEdges[numB]);
	  }
	  else {
	      ffout(0)<<"6 "<<pp[0]<<"  pbs point inexistant\n";
              std::exit(1);
	  }
	  __addTriangle(numobject,numA.first,numB.first,numD.first,cell,kill);

      }
      else {
	  ffout(0) <<"pbs 1\n";
	  printpoint(numobject,K.listpairedges[0],K);
	  printpoint(numobject,K.listpairedges[1],K);
	  printpoint(numobject,K.listpairedges[2],K);	  
      }
  }
  else {
    //a faire si plus d' 1 point d'intersection pas dans le triangle
    ffout(0) << numberin<<" be careful 1\n";
  }
}

void SurfaceMeshGenerator::Internals::
__createCase2(int ncase,
	      const TriangleCut& K,
	      const Cell* cell,
	      size_t & kill) {

  int ttn0,ttn1;
  int p0,p1;
  const size_t& numobject=K.numobject;
  const TinyVector<2,TinyVector<2,Edge::Pair> >& e0=K.listpairedges[0];
  const TinyVector<2,TinyVector<2,Edge::Pair> >& e1=K.listpairedges[1];
  const TinyVector<2,TinyVector<2,Edge::Pair> >& e2=K.listpairedges[2];
  std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > pp0,pp1,pp2;

  Vertex V0,V1,V2;
  if(e0[0][0]==e0[1][0]) {
      V0 = *((*verticesListesIntersection[numobject])[e0[0][0]]);
  }
  else {
      pp0.first=e0;
      TinyVector<2,size_t> num;
      num[0]=K.numobject;
      num[1]=K.otherobject;
      pp0.second=num;
        SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	ip0=listVerticesIntersectionPerEdges.find(pp0);
	if(ip0!=listVerticesIntersectionPerEdges.end())
	    V0 =*(*ip0).second;
    }
  if(e1[0][0]==e1[1][0]) {
      V1 = *((*verticesListesIntersection[numobject])[e1[0][0]]);
  }
  else {
      pp1.first=e1;
      TinyVector<2,size_t> num;
      num[0]=K.numobject;
      num[1]=K.otherobject;
      pp1.second=num;
      SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
      ip1=listVerticesIntersectionPerEdges.find(pp1);
      if(ip1!=listVerticesIntersectionPerEdges.end())
	  V1 =*(*ip1).second;
  }
  if(e2[0][0]==e2[1][0]) {
      V2 = *((*verticesListesIntersection[numobject])[e2[0][0]]);
  }
  else {
      pp2.first=e2;
      TinyVector<2,size_t> num;
      num[0]=K.numobject;
      num[1]=K.otherobject;
      pp2.second=num;
      SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
      ip2=listVerticesIntersectionPerEdges.find(pp2);
      if(ip2!=listVerticesIntersectionPerEdges.end())
	  V2 =*(*ip2).second;
  }
  const TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >&
      pointsint=K.pointsIntersection;
  const std::vector< std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> >  >&
      pointsin=K.pointsin;
  const TinyVector<3,int>&  tt2=K.edgecut;
  const int& numberin=pointsin.size();

  Vertex A=V0,B=V1;
  TinyVector<2,TinyVector<2,Edge::Pair> > eA=e0,eB=e1;
  std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > pA=pp0,pB=pp1;
  std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > numA,numB,numC,numD,numE;

  if(ncase==0) {
      ttn0=tt2[1];
      ttn1=tt2[2];
      p0=1;
      p1=2;
  }
  else if(ncase==1) {
    ttn0=tt2[0];
    ttn1=tt2[2];
    p0=0;
    p1=2;
    A=V0;
    eA=K.listpairedges[0];
    B=V2;
    eB=K.listpairedges[2];
  }
  else if(ncase==2) {
    ttn0=tt2[0];
    ttn1=tt2[1];
    p0=0;
    p1=1;
    A=V1;
    eA=K.listpairedges[1];
    B=V2;
    eB=K.listpairedges[2];
  }

  pA.first=eA;
  pB.first=eB;
  numA=pA;
  numB=pB;
  
  if(numberin==0) {
      if(ttn0==1) {
	  Vertex C;
	  numC=__determinateNumber(p0,pointsint);
	  if(listVerticesIntersectionPerEdges.find(numC)!=listVerticesIntersectionPerEdges.end()) {
	      C=(*listVerticesIntersectionPerEdges[numC]);
	  }
	  if(ttn1==1) {
	      Vertex D;
	      numD=__determinateNumber(p1,pointsint);
	      if(listVerticesIntersectionPerEdges.find(numD)!=listVerticesIntersectionPerEdges.end()) {
		  D=(*listVerticesIntersectionPerEdges[numD]);
	      }
	      __addTriangle(numobject,numA.first,numB.first,numC.first,cell,kill);
	      __addTriangle(numobject,numC.first,numB.first,numD.first,cell,kill);
	  }
	  else {
	     // ffout(0) <<"pbs 20\n";
	      __addTriangle(numobject,numA.first,numB.first,numC.first,cell,kill);
	  }
      }
      else {
	  if(ttn1==1) {
	     // ffout(0) <<"pbs 210\n";
	      Vertex C;
	      numC=__determinateNumber(p1,pointsint);
	      if(listVerticesIntersectionPerEdges.find(numC)!=listVerticesIntersectionPerEdges.end()) {
		  C=(*listVerticesIntersectionPerEdges[numC]);
	      }
	      __addTriangle(numobject,numA.first,numB.first,numC.first,cell,kill);

	  }
	  else {
	      ffout(0) <<"pbs 21\n";
	      printpoint(numobject,K.listpairedges[0],K);
	      printpoint(numobject,K.listpairedges[1],K);
	      printpoint(numobject,K.listpairedges[2],K);
	      
	  }
      }
  }
  else if(numberin==1 or numberin==2) {
      numE=(pointsin[0]);

      if(ttn0==1) {
	  Vertex C;
	  numC=__determinateNumber(p0,pointsint);
	  if(listVerticesIntersectionPerEdges.find(numC)!=listVerticesIntersectionPerEdges.end()) {
	      C=(*listVerticesIntersectionPerEdges[numC]);
	  }
	  if(ttn1==1) {
	      Vertex D;
	      numD=__determinateNumber(p1,pointsint);
	      if(listVerticesIntersectionPerEdges.find(numD)!=listVerticesIntersectionPerEdges.end()) {
		  D=(*listVerticesIntersectionPerEdges[numD]);
	      }
	      __addTriangle(numobject,numA.first,numC.first,numE.first,cell,kill);
	      __addTriangle(numobject,numA.first,numE.first,numB.first,cell,kill);
	      __addTriangle(numobject,numB.first,numE.first,numD.first,cell,kill);
	  }
	  else {
	      __addTriangle(numobject,numA.first,numB.first,numE.first,cell,kill);
	      __addTriangle(numobject,numC.first,numE.first,numB.first,cell,kill);
	  }
      }
      else {
	  if(ttn1==1) {
	      Vertex D;
	      numD=__determinateNumber(p1,pointsint);
	      if(listVerticesIntersectionPerEdges.find(numD)!=listVerticesIntersectionPerEdges.end()) {
		  D=(*listVerticesIntersectionPerEdges[numD]);
	      }
	      __addTriangle(numobject,numD.first,numE.first,numB.first,cell,kill);
	      __addTriangle(numobject,numA.first,numB.first,numE.first,cell,kill);
	  }
	  else {
	      __addTriangle(numobject,numA.first,numB.first,numE.first,cell,kill);
	  }
      }
  }
  else if(numberin>2) {
      ffout(0) << numberin <<"be careful 2\n";
  }

}

void SurfaceMeshGenerator::Internals::
__createLocalListIntersection(const size_t& objectNumber,
			      const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
			      TriangleCut & K,
			      const Cell* cell) {

    TinyVector<3,int>& tt=K.edgecut;
    TinyVector<3,std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >&
	pointsIntersection=K.pointsIntersection;
    std::vector< std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > >&
	pointsin=K.pointsin;

    int numberin=pointsin.size();
    const size_t& numobject=K.numobject;

    ObjectPair objectp(numobject,objectNumber);
    if(numobject>objectNumber) {
	objectp.first=objectNumber;
	objectp.second=numobject;
    }

    for(SurfaceMeshGenerator::Internals::TriangleVerticesMap::iterator currentTriangle1
	= (*triangleListesIntersectionEdgesTempPerHexa[cell][objectNumber]).begin();
	currentTriangle1 != (*triangleListesIntersectionEdgesTempPerHexa[cell][objectNumber]).end();
	++currentTriangle1) {

       const SurfaceMeshGenerator::Internals::TriangleVertices& tv=(*(*currentTriangle1).second);
	
	PairTriangleEdges pT;
	if(numobject<objectNumber) {
	    pT.first=&(currentTriangle);
	    pT.second=&(tv);
	}
	else {
	    pT.first=&(tv);
	    pT.second=&(currentTriangle);
	}
	size_t temp=0;
	if((listVertexIntersectionPerPairEdges[objectp]).find(pT)!=
    (listVertexIntersectionPerPairEdges[objectp]).end()) {
	    TinyVector<3,size_t> cc;
	    if(numobject<objectNumber) {
		cc=((listVertexIntersectionPerPairEdges[objectp])[pT]).cutTriangle1;
	    }
	    else {
		cc=((listVertexIntersectionPerPairEdges[objectp])[pT]).cutTriangle2;
	    }
	    if(cc[0]!=0) {
		temp+=1;
		tt[0]=1;
		pointsIntersection[0]=
		    ((listVertexIntersectionPerPairEdges[objectp])[pT].listofPoints[cc[0]-1]);
	    }
	    if(cc[1]!=0) {
		temp+=1;
		tt[1]=1;
		pointsIntersection[1]=
		    ((listVertexIntersectionPerPairEdges[objectp])[pT].listofPoints[cc[1]-1]);
	    }
	    if(cc[2]!=0) {
		temp+=1;
		tt[2]=1;
		pointsIntersection[2]=
		    ((listVertexIntersectionPerPairEdges[objectp])[pT].listofPoints[cc[2]-1]);
	    }
	    if(temp<(listVertexIntersectionPerPairEdges[objectp])[pT].size()) {
		numberin+=1;
		size_t r;
		size_t sum=cc[0]+cc[1]+cc[2];
		//ffout(0)<<(listVertexIntersectionPerPairEdges[objectp])[pT].size()<<" "<<sum<<"\n";
		if(sum==0 or sum==2 or sum==5)
		    r=0;
		else if(sum==4 or sum==1)
		    r=1;
		else if(sum==3)
		    r=2;
		else {
		    ffout(0)<<"pbs sum = "<<sum<<" size "<<(listVertexIntersectionPerPairEdges[objectp])[pT].size()<<" \n";
		    ffout(0)<<numobject<<" "<<objectNumber<<"\n";
		    ffout(0)<<cc[0]<<" "<<cc[1]<<" "<<cc[2]<<"\n";
		}
		pointsin.push_back((listVertexIntersectionPerPairEdges[objectp])[pT].listofPoints[r]);
	    }
	    //ffout(0)<<cc[0]<<" "<<cc[1]<<" "<<cc[2]<<"\n";
     //ffout(0)<<((listVertexIntersectionPerPair[objectp])[pT]).size()<<"\n";;
	}
	else {
	   // ffout(0) <<"pasintersecte\n";
	}
    }
}

TinyVector<3,int> SurfaceMeshGenerator::Internals::
__determinateEdgeCut(const size_t& numobject,
		     const size_t & objectNumber,
		     const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
		     const Cell* cell){

    TinyVector<3,int> tt;
    tt=0;
    ObjectPair objectp(numobject,objectNumber);
    if(numobject>objectNumber) {
	objectp.first=objectNumber;
	objectp.second=numobject;
    }

    for(SurfaceMeshGenerator::Internals::TriangleVerticesMap::iterator currentTriangle1
	= (*triangleListesIntersectionEdgesTempPerHexa[cell][objectNumber]).begin();
	currentTriangle1 != (*triangleListesIntersectionEdgesTempPerHexa[cell][objectNumber]).end();
	++currentTriangle1) {

        const SurfaceMeshGenerator::Internals::TriangleVertices& tv=(*(*currentTriangle1).second);

	PairTriangleEdges pT;
	if(numobject<objectNumber) {
	    pT.first=&(currentTriangle);
	    pT.second=&(tv);
	}
	else {
	    pT.first=&(tv);
	    pT.second=&(currentTriangle);
	}

	if((listVertexIntersectionPerPairEdges[objectp]).find(pT)!=
    (listVertexIntersectionPerPairEdges[objectp]).end()) {
	  //  if((pT.first[0])[0][0]!=(pT.first[0])[1][0] or (pT.first[0])[0][1]!=(pT.first[0])[1][1])
	  //	ffout(0)<<"un determinate new intersecte ============\n";
	    
	    TinyVector<3,size_t> cc;
	    if(numobject<objectNumber) {
		cc=((listVertexIntersectionPerPairEdges[objectp])[pT]).cutTriangle1;
	    }
	    else {
		cc=((listVertexIntersectionPerPairEdges[objectp])[pT]).cutTriangle2;
	    }
	    if(cc[0]!=0) {
		tt[0]=1;
	    }
	    if(cc[1]!=0) {
		tt[1]=1;
	    }
	    if(cc[2]!=0) {
		tt[2]=1;
	    }
	}
	else {
	   // ffout(0)<<"la paire de triangle n'existe pas!\n";
	}
    }
    return tt;
}

TinyVector<3,size_t> SurfaceMeshGenerator::Internals::
__putEdgeRef(const size_t& ncase,
	     const TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > >& currentTriangle,
	     TriangleCut& K) {

    const TinyVector<3,int>  tt=K.edgecut;
    TinyVector<3,size_t>& ii=K.isInTriangle;
    size_t numobject=K.numobject;

    const TinyVector<2,Edge::Pair>& e0=(currentTriangle)[0][0];
    const TinyVector<2,Edge::Pair>& e1=(currentTriangle)[1][0];
    const TinyVector<2,Edge::Pair>& e2=(currentTriangle)[2][0];

    if(tt[0]+tt[1]+tt[2]!=0 and ((*edgesRefCreate[numobject])[e0[0]]+
				 (*edgesRefCreate[numobject])[e1[0]]+(*edgesRefCreate[numobject])[e2[0]])==6) {
	ffout(0)<<"************************ ---------tr a pbs\n";
	printpoint(numobject,e0,K);
	printpoint(numobject,e1,K);
	printpoint(numobject,e2,K);
	ffout(0)<<tt[0]<<" "<<tt[1]<<" "<<tt[2]<<"\n";
    }
    
    __inout(numobject,tt[0],e0,e1,ii[0],ii[1],K);
    __inout(numobject,tt[1],e0,e2,ii[0],ii[2],K);
    __inout(numobject,tt[2],e1,e2,ii[1],ii[2],K);
    if(ncase==0) {
	if(tt[0]+tt[1]+tt[2]==0 and ((*edgesRefCreate[numobject])[e0[0]]+
			      (*edgesRefCreate[numobject])[e1[0]]+(*edgesRefCreate[numobject])[e2[0]])>=4) {
	    //if triangle pas plat.........
	   // if(!(triangleplat(numobject,e0,e1,e2)) ) {
		(*edgesRefCreate[numobject])[e0[0]]=2;
		(*edgesRefCreate[numobject])[e1[0]]=2;
		(*edgesRefCreate[numobject])[e2[0]]=2;
	   // }
	    /*else {
		real_t eps=1e-13;
		Vertex V0,V1,V2;
		V0=(*(*verticesListesIntersection[numobject])[e0[0]]);
		V1=(*(*verticesListesIntersection[numobject])[e1[0]]);
		V2=(*(*verticesListesIntersection[numobject])[e2[0]]);
		real_t normV0V1=Norm(V0.Vector3()-V1.Vector3());
		real_t normV0V2=Norm(V0.Vector3()-V2.Vector3());
		real_t normV1V2=Norm(V2.Vector3()-V1.Vector3());
		if(normV0V1>eps and (*edgesRefCreate[numobject])[e0[0]]+
     (*edgesRefCreate[numobject])[e1[0]]==4)
		    (*edgesRefCreate[numobject])[e2[0]]=2;
		if(normV0V2>eps and (*edgesRefCreate[numobject])[e0[0]]+
     (*edgesRefCreate[numobject])[e2[0]]==4)
		    (*edgesRefCreate[numobject])[e1[0]]=2;
		if(normV1V2>eps and (*edgesRefCreate[numobject])[e1[0]]+
     (*edgesRefCreate[numobject])[e2[0]]==4)
		    (*edgesRefCreate[numobject])[e0[0]]=2;
		ffout(0)<<"triangle plat\n";
	    }*/
	}	
    }
    else if(ncase==1) {
    
	if((*edgesRefCreate[numobject])[e0[0]]==2)
	    ii[0]=1;
	if((*edgesRefCreate[numobject])[e1[0]]==2)
	    ii[1]=1;
	if((*edgesRefCreate[numobject])[e2[0]]==2)
	    ii[2]=1;
    }
   

    return ii;
}

void SurfaceMeshGenerator::Internals::
__createListTriangle(const TriangleCut& K,
		     const Cell* cell,
		     size_t & kill){
    const TinyVector<3,int>&  tt=K.edgecut;
    const TinyVector<3,size_t>& ii=K.isInTriangle;
    const size_t& numobject=K.numobject;
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e0=K.listpairedges[0];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e1=K.listpairedges[1];
    const TinyVector<2,TinyVector<2,Edge::Pair> >& e2=K.listpairedges[2];
    TinyVector<2,TinyVector<2,Edge::Pair> > pe0(e0),pe1(e1),pe2(e2);

   if(/*kill==3 and*/ ((tt[0]+tt[1]+tt[2]==0 and ii[0]+ii[1]+ii[2]==3) /*or ii[0]+ii[1]+ii[2]==3*/)) {
       TinyVector<2,TinyVector<2,Edge::Pair> > num0=pe0,num1=pe1,num2=pe2;
	__addTriangle(numobject,num0,num1,num2,cell,kill);
    }
    else if(ii[0]+ii[1]+ii[2]==1) {
	if(ii[0]==1) {
	    __createCase1(0,K,cell,kill);
	}
	if(ii[1]==1) {
	    __createCase1(1,K,cell,kill);
	}
	if(ii[2]==1) {
	    __createCase1(2,K,cell,kill);
	}
    }
    else if(ii[0]+ii[1]+ii[2]==2) {
	if(ii[0]+ii[1]==2) {
	    __createCase2(0,K,cell,kill);
	}
	if(ii[0]+ii[2]==2) {
	    __createCase2(1,K,cell,kill);
	}
	if(ii[1]+ii[2]==2) {
	    __createCase2(2,K,cell,kill);
	}
    }
}

void SurfaceMeshGenerator::Internals::
__createTrianglesIntersection(const size_t& numobject,
			      const size_t& objectNumber,
			      const size_t& nobject) {

    ffout(0)<<"numero "<<numobject<<" "<<objectNumber<<"\n";

    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
	for(SurfaceMeshGenerator::Internals::TriangleVerticesMap::iterator currentTriangle
     = (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).begin();
     currentTriangle != (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).end();
     ++currentTriangle) {
	    const SurfaceMeshGenerator::Internals::TriangleVertices& tv=(*(*currentTriangle).second);
	    const SurfaceMeshGenerator::Internals::TriangleVertices& tv2=(*(*currentTriangle).first);
	    const TinyVector<2,Edge::Pair>& e0=tv2[0][0];
	    const TinyVector<2,Edge::Pair>& e1=tv2[1][0];
	    const TinyVector<2,Edge::Pair>& e2=tv2[2][0];

	    (*edgesRefCreate[numobject])[e0[0]]=0;
	    (*edgesRefCreate[numobject])[e1[0]]=0;
	    (*edgesRefCreate[numobject])[e2[0]]=0;
	}
    }

    for(SurfaceMeshGenerator::Internals::EdgePairList::const_iterator currentTriangle
	= (*triangleListes[numobject]).begin();
	currentTriangle != (*triangleListes[numobject]).end();
	++currentTriangle) {
	const Edge& e0=(*currentTriangle)[0];
	const Edge& e1=(*currentTriangle)[1];
	const Edge& e2=(*currentTriangle)[2];
	(*edgesRefCreate[numobject])[e0]=2;
	(*edgesRefCreate[numobject])[e1]=2;
	(*edgesRefCreate[numobject])[e2]=2;
    }

    ObjectPair objectp(numobject,objectNumber);
    if(numobject>objectNumber) {
	objectp.first=objectNumber;
	objectp.second=numobject;
    }
    size_t nbinters=listVertexIntersectionPerPairEdges[objectp].size();
    ffout(0)<<"size listVertexIntersectionPerPair "<<nbinters<<"\n";

    size_t dd_max=3;
    for(size_t dd=0 ; dd<dd_max ; ++dd) {
	//ffout(0)<<"num passage "<<dd<<"\n";
	
	for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	{
	    for(SurfaceMeshGenerator::Internals::TriangleVerticesMap::iterator currentTriangle
	 = (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).begin();
	 currentTriangle != (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).end();
	 ++currentTriangle) {

		const SurfaceMeshGenerator::Internals::TriangleVertices& tv=(*(*currentTriangle).second);
		const SurfaceMeshGenerator::Internals::TriangleVertices& tv2=(*(*currentTriangle).first);
		const TinyVector<2,Edge::Pair>& e0=tv2[0][0];
		const TinyVector<2,Edge::Pair>& e1=tv2[1][0];
		const TinyVector<2,Edge::Pair>& e2=tv2[2][0];

		TriangleCut K(e0,e1,e2,numobject,objectNumber);

		K.edgecut =__determinateEdgeCut(numobject,objectNumber,(*(*currentTriangle).second),*i);
		K.isInTriangle =__putEdgeRef(0,(*(*currentTriangle).second),K);
    
	    }
	}
    }

    size_t kill=0;

    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
	for(SurfaceMeshGenerator::Internals::TriangleVerticesMap::iterator currentTriangle
     = (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).begin();
     currentTriangle != (*triangleListesIntersectionEdgesTempPerHexa[*i][numobject]).end();
     ++currentTriangle) {
	    const SurfaceMeshGenerator::Internals::TriangleVertices& tv=(*(*currentTriangle).second);
	    const SurfaceMeshGenerator::Internals::TriangleVertices& tv2=(*(*currentTriangle).first);
	    TinyVector<2,TinyVector<2,Edge::Pair> > e0,e1,e2;
	    if(tv2[0][0]==tv2[0][1]) {
		e0=tv[0];}
	    else {
		e0=tv2[0];
	    }
	    if(tv2[1][0]==tv2[1][1]) {
		e1=tv[1];}
	    else {
		e1=tv2[1];
	    }
	    if(tv2[2][0]==tv2[2][1]) {
		e2=tv[2];}
	    else {
		e2=tv2[2];
	    }

	    TriangleCut K(e0,e1,e2,numobject,objectNumber);

	    __createLocalListIntersection(objectNumber,(*(*currentTriangle).second),K,*i);
	    K.isInTriangle =__putEdgeRef(1,(*(*currentTriangle).second),K);
	   
	    kill=0;

	    if(nbinters!=0) {
		//if(!(triangleplat(numobject,e0,e1,e2)))
		__createListTriangle(K,*i,kill);
	    }
	    else {
		//ffout(0)<<"j ajoute le tr car pas d'intersection dans les 2 listes\n";
		__addTriangle(numobject,e0,e1,e2,*i,kill);
	    }
	}
    }
}

bool SurfaceMeshGenerator::Internals::
__createTriangleSurface(const size_t& nobject,
			const Shape& S ,
			const Domain& Omega,
			std::vector<const Edge*>& cutEdges,
			const Reference::Representation& ref,
			const Cell& currentCell){
    bool jobDone=true;
    switch (cutEdges.size()) {
	case 3: {
	    //! Stores the Edges on which the vertex will be computed.
	    
	    for (size_t i=0; i<cutEdges.size(); ++i) {
		TinyVector<3> V=__splitEdge(*cutEdges[i], ref, S);
		if(Omega.inside(V)) {
		    (*verticesListes[nobject])[*cutEdges[i]]
			=  new Vertex(V);
		    (*edgesRef[nobject])[*cutEdges[i]] = 1;
		}
		else {
		   // ffout(0)<<"outside\n";
		    jobDone=false;
		    break;
		}
	    }
	    //! Addes a triangle to the list.
	    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	    cellList.push_front(&currentCell);

            std::vector<TinyVector<3> > V(cutEdges.size());
	    for(size_t i=0; i<cutEdges.size(); ++i) {
		const Edge& e = *cutEdges[i];
		if(e(0).Ref().isSet(ref))
		    V[i] = (e(0).Vector3() - e(1).Vector3());
		else
		    V[i] = (e(1).Vector3() - e(0).Vector3());
	    }

	    if ((V[0]^V[1])*V[2] < 0)
                 std::swap(cutEdges[1], cutEdges[2]);

	    //! Sets the triangle vertices (actually just store the edge where it lives).
            SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
		= localTriangleList.begin();

	    for(size_t i=0; i<cutEdges.size(); ++i)
		(*currentTriangle)[i] = (Edge::Pair)(*cutEdges[i]);
	    
	    break;
	}
	case 4: {

	    for (size_t i=0; i<4; ++i) {
		TinyVector<3> V=__splitEdge(*cutEdges[i], ref, S);
		if(Omega.inside(V)) {
		    (*verticesListes[nobject])[*cutEdges[i]]
		    =  new Vertex(V);
		    (*edgesRef[nobject])[*cutEdges[i]] = 1;
		}
		else {
		    //ffout(0)<<"outside4\n";
		    jobDone=false;
		    break;
		}
	    }
	    //! Orders the Edges using a map !
	    std::map<Edge::Pair, const Edge*> cutEdgesMap;
	    for(size_t ie=0; ie<cutEdges.size(); ++ie)
		cutEdgesMap[(Edge::Pair)*(cutEdges[ie])] = (cutEdges[ie]);

	    //! Addes a triangle to the list.
	    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	    cellList.push_front(&currentCell);

            std::vector<TinyVector<3> > V(cutEdges.size());
	    std::map<Edge::Pair, const Edge*>::iterator currentCutEdge=cutEdgesMap.begin();
	    for (size_t i=0; i<V.size(); ++i) {
		const Edge& e = *(*currentCutEdge).second;
		if(e(0).Ref().isSet(ref))
		    V[i] = (e(0).Vector3() - e(1).Vector3());
		else
		    V[i] = (e(1).Vector3() - e(0).Vector3());
		++currentCutEdge;
	    }

	    bool swapEdge = ((V[0]^V[1])*V[2] > 0);

	    //! Sets the triangle vertices (actually just store the edge where it lives).
	    SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
		= localTriangleList.begin();

	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge)
		for(size_t i=0; i<3; ++i) {
		    (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
		    ++currentCutEdge;
		}
	    else
		for(int i=2; i>=0; --i) {
		    (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
		    ++currentCutEdge;
		}

	    

	    //! Addes a triangle to the list.
	    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	    cellList.push_front(&currentCell);

	    currentTriangle = localTriangleList.begin();

	    //! Sets the triangle vertices (actually just store the edge where it lives).
	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge)
		for(int i=2; i>=0; --i) {
		    ++currentCutEdge;
		    (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
		}
	    else
		for(size_t i=0; i<3; ++i) {
		    ++currentCutEdge;
		    (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
		}
	    break;
	}
	case 1:
	case 2: {
	    jobDone = false;
	    break;
	}
    }

    return jobDone;
    
}

void SurfaceMeshGenerator::Internals::
__createSurface(Structured3DMesh& SMesh,const Domain& Omega,
		const Shape& S ,
		const Reference::Representation& ref,
		size_t nobject,
		std::set<const Cell*>& cuttedHexahedra,
		std::set<const Cell*>& meshedHexahedra) {

  for (size_t i = 0; i<SMesh.nbEdges(); i++) {
    Edge& e = SMesh.edge(i);
#warning THIS TEST IS NOT ENOUGH! THINK TO THE BORDER!
    if(/*(e(0).Ref().insideDomain() xor e(1).Ref().insideDomain())
       and*/((e(0).Ref().isSet(ref)) xor (e(1).Ref().isSet(ref)))) {
      (*verticesListes[nobject])[e] = new Vertex(__splitEdge(e, ref, S));
      (*edgesRef[nobject])[e] = 1;
	    
    }
  }
    
  if ((*verticesListes[nobject]).size()==0) {

    fferr(2) << __FILE__ << ':' << __LINE__ << ": "
	     << "meshing object " << S << " a problem occured ...\n"
	     << "Check that:\n"
	     << "- the object is not to small compare to the background mesh\n"
	     << "- the object intersectes the background mesh\n\n";
    std::exit(1);
  }

  for (size_t icell=0; icell<SMesh.shape().nx()-1; ++icell)
    for (size_t jcell=0; jcell<SMesh.shape().ny()-1; ++jcell)
      for (size_t kcell=0; kcell<SMesh.shape().nz()-1; ++kcell) {
	bool intersected = false;

	const Cell& currentCell = SMesh.cell(icell, jcell, kcell);
	const size_t nx
	  = dynamic_cast<const Structured3DMesh&>(SMesh).shape().nx();
	const size_t nx_1 = nx-1;

	const size_t ny
	  = dynamic_cast<const Structured3DMesh&>(SMesh).shape().ny();
	const size_t ny_1 = ny-1;

	const size_t nz
	  = dynamic_cast<const Structured3DMesh&>(SMesh).shape().nz();
	const size_t nz_1 = nz-1;

	HexahedronByEdges H (SMesh.edge(icell*ny*nz + jcell*nz + kcell),
			     SMesh.edge(icell*ny*nz + (jcell+1)*nz + kcell),
			     SMesh.edge(icell*ny*nz + jcell*nz + kcell + 1),
			     SMesh.edge(icell*ny*nz + (jcell+1)*nz + kcell+1),
			     SMesh.edge(nx_1*ny*nz + icell*ny_1*nz + jcell*nz + kcell),
			     SMesh.edge(nx_1*ny*nz + (icell+1)*ny_1*nz + jcell*nz + kcell),
			     SMesh.edge(nx_1*ny*nz + icell*ny_1*nz + jcell*nz + kcell + 1),
			     SMesh.edge(nx_1*ny*nz + (icell+1)*ny_1*nz + jcell*nz + kcell+1),
			     SMesh.edge(nx_1*ny*nz + nx*ny_1*nz + icell*ny*nz_1 + jcell*nz_1 + kcell ),
			     SMesh.edge(nx_1*ny*nz + nx*ny_1*nz + (icell+1)*ny*nz_1 + jcell*nz_1 + kcell ),
			     SMesh.edge(nx_1*ny*nz + nx*ny_1*nz + icell*ny*nz_1 + (jcell+1)*nz_1 + kcell ),
			     SMesh.edge(nx_1*ny*nz + nx*ny_1*nz + (icell+1)*ny*nz_1 + (jcell+1)*nz_1 + kcell ));


	for (size_t l=0; l<H.numberOfEdges(); l++) {
	  Edge& e = H.edge(l);
	  if ((*verticesListes[nobject]).count(e) > 0) {
	      intersected = true;
	      cuttedHexahedra.insert(&currentCell);
	    break;
	  }
	}

	if (intersected) { // Means that the hexahedron intersectes the object.
	  int sens = (icell+jcell+kcell)%2;
	  ReferenceCounting<std::vector<Edge> > pAddedEdges;
	  pAddedEdges = new std::vector<Edge>(6);
	  std::vector<Edge>& addedEdges = *pAddedEdges;

	  std::vector<int> TverticesList(4);
	  switch (sens) {
	  case 0: {
	    TverticesList[0] = 1;
	    TverticesList[1] = 3;
	    TverticesList[2] = 4;
	    TverticesList[3] = 6;
	    break;
	  }
	  case 1: {
	    TverticesList[0] = 0;
	    TverticesList[1] = 2;
	    TverticesList[2] = 5;
	    TverticesList[3] = 7;
	  }
	  }

	  ReferenceCounting<std::vector<TetrahedronByEdges> > pT;
	  pT = new std::vector<TetrahedronByEdges>(5);

	  std::vector<TetrahedronByEdges>& T = *pT;

	  { // Create tetrahedra edge
	    std::vector<Edge>::iterator currentAddedEdge
	      = addedEdges.begin();
	    for (size_t i1=0; i1<3; ++i1) {
	      for (size_t i2=i1; i2<3; ++i2) {
		*(currentAddedEdge) = Edge(currentCell(TverticesList[i1]),
					   currentCell(TverticesList[i2+1]));
		Edge& e = (*currentAddedEdge);
		if (((e(0).Ref().isSet(ref)) xor (e(1).Ref().isSet(ref)))
		    /*and (e(0).Ref().insideDomain() xor e(1).Ref().insideDomain())*/) {
		  e.Ref() = 1;
		  (*edgesRef[nobject])[e] = 1;
		}
		currentAddedEdge++;
	      }
	    }
	  }

	  switch(sens) {
	  case 0: {
	    T[0] = TetrahedronByEdges(addedEdges[0],
				      addedEdges[1],
				      addedEdges[2],
				      addedEdges[3],
				      addedEdges[4],
				      addedEdges[5]);

	    T[1] = TetrahedronByEdges(H.edge(0),
				      H.edge(4),
				      H.edge(8),
				      addedEdges[0],
				      addedEdges[1],
				      addedEdges[3]);

	    T[2] = TetrahedronByEdges(H.edge(1),
				      H.edge(5),
				      H.edge(11),
				      addedEdges[0],
				      addedEdges[2],
				      addedEdges[4]);

	    T[3] = TetrahedronByEdges(H.edge(2),
				      H.edge(7),
				      H.edge(9),
				      addedEdges[1],
				      addedEdges[2],
				      addedEdges[5]);

	    T[4] = TetrahedronByEdges(H.edge(3),
				      H.edge(6),
				      H.edge(10),
				      addedEdges[3],
				      addedEdges[4],
				      addedEdges[5]);
	    break;
	  }
	  case 1: {
	    T[0] = TetrahedronByEdges(addedEdges[0],
				      addedEdges[1],
				      addedEdges[2],
				      addedEdges[3],
				      addedEdges[4],
				      addedEdges[5]);

	    T[1] = TetrahedronByEdges(H.edge(0),
				      H.edge(5),
				      H.edge(9),
				      addedEdges[0],
				      addedEdges[1],
				      addedEdges[3]);

	    T[2] = TetrahedronByEdges(H.edge(1),
				      H.edge(4),
				      H.edge(10),
				      addedEdges[0],
				      addedEdges[2],
				      addedEdges[4]);

	    T[3] = TetrahedronByEdges(H.edge(2),
				      H.edge(6),
				      H.edge(8),
				      addedEdges[1],
				      addedEdges[2],
				      addedEdges[5]);

	    T[4] = TetrahedronByEdges(H.edge(3),
				      H.edge(7),
				      H.edge(11),
				      addedEdges[3],
				      addedEdges[4],
				      addedEdges[5]);

	  }
	  }

	  bool jobDone = true;
	  for (std::vector<TetrahedronByEdges>::iterator currentT = T.begin();
	       currentT < T.end(); ++currentT) {
	    std::vector<const Edge*> cutEdges;

	    for(size_t ie=0; ie<6; ++ie) {
	      const Edge& e = currentT->edge(ie);
	      if ((*edgesRef[nobject]).find(e) != (*edgesRef[nobject]).end())
		cutEdges.push_back(&e);
	    }
 
	    bool jobDone2=__createTriangleSurface(nobject,S,Omega,cutEdges,
				     ref,currentCell);
	    if(!(jobDone2))
		jobDone=jobDone2;

	  }
	    
	  if(jobDone) {
	      meshedHexahedra.insert(&currentCell);
	      for (SurfaceMeshGenerator::Internals::EdgePairList::iterator t
	    = localTriangleList.begin();
	    t != localTriangleList.end(); ++t) {
		  (*triangleListes[nobject]).push_front(*t);
	      }
	  } else {
	      hexaTetraAssociation[&currentCell]
	      = std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
	      ReferenceCounting<std::vector<Edge> > >
	      (pT,pAddedEdges);
	  }
	  localTriangleList.clear();
	}
      }

}

void SurfaceMeshGenerator::Internals::
__createMeshIntersection(size_t nobjectToTreat,
			 const Scene & scene) {

    size_t nobject=scene.nbObjects();
    for(size_t no=0 ; no<nobjectToTreat ; ++no) {
	size_t begin=2;
	if(no>=2)
	    begin=no+1;
	for(size_t no2=begin ; no2<nobjectToTreat ; ++no2) {
	    if(no==0)
		__calculatePointsIntersection(scene,nobjectToTreat,nobject+no,no2);
	    else
		__calculatePointsIntersection(scene,nobjectToTreat,nobject+no,nobject+no2);

	    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ;
	 i!=toTreatHexahedra.end() ; ++i)
	    {
		(*triangleListesIntersectionEdgesTempPerHexa[*i][no]).clear();
		(*listTriangleintersection[no]).clear();
		(*triangleListesIntersectionEdgesTempPerHexa[*i][no2]).clear();
		(*listTriangleintersection[no2]).clear();

		for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::iterator currentTriangle1
      = (*triangleListesIntersectionPerHexa[*i][no]).begin();
      currentTriangle1 != (*triangleListesIntersectionPerHexa[*i][no]).end();
      ++currentTriangle1) {
		    (*
       triangleListesIntersectionEdgesTempPerHexa[*i][no])[&(*currentTriangle1)]=&(*currentTriangle1);

		}
		if(no==0) {
		    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::iterator currentTriangle1
	  = (*triangleListesIntersectionEdgesPerHexa[*i][no2]).begin();
	  currentTriangle1 != (*triangleListesIntersectionEdgesPerHexa[*i][no2]).end();
	  ++currentTriangle1) {
			(*
    triangleListesIntersectionEdgesTempPerHexa[*i][no2])[&(*currentTriangle1)]=&(*currentTriangle1);
		    }
		}
		else {
		    for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::iterator currentTriangle1
	  = (*triangleListesIntersectionPerHexa[*i][no2]).begin();
	  currentTriangle1 != (*triangleListesIntersectionPerHexa[*i][no2]).end();
	  ++currentTriangle1) {
			(*
    triangleListesIntersectionEdgesTempPerHexa[*i][no2])[&(*currentTriangle1)]=&(*currentTriangle1);

		    }
		}
	    }
	    __createTrianglesIntersection(no,no2,nobjectToTreat);
	    __createTrianglesIntersection(no2,no,nobjectToTreat);
	}
    }    
}

void
SurfaceMeshGenerator::
generatesAllSufaceMeshes(const Problem& problem,
			 BoundaryConditionSurfaceMeshAssociation& bcMeshAssociation,
			 Mesh& M)
{
  Internals::VRRefMesh vrRefMesh;

  const Domain& Omega = problem.domain();

  POVRayReferences povRefList;

  TinyVector<6,bool> faces = false;

  for (size_t i=0; i<problem.numberOfUnknown(); ++i) {
    const BoundaryConditionSet& bcSet
      = problem.boundaryConditionSet(i);

    for (size_t j=0; j<bcSet.nbBoundaryCondition(); ++j) {
      const Boundary& B = bcSet[j].boundary();
      (*__internals).__setBoundaryType(B,povRefList,faces);
    }
  }

  //! Checks boundaries coming from natural boundary conditions
  if(problem.type() == Problem::variationalProblem) {
    const VariationalProblem& VP = dynamic_cast<const VariationalProblem&>(problem);
    for (VariationalProblem::bilinearBorderOperatorConst_iterator i = VP.beginBilinearBorderOperator();
	 i != VP.endBilinearBorderOperator(); ++i) {
      const Boundary& B = dynamic_cast<const Boundary&>((*(*i)).boundary());
      (*__internals).__setBoundaryType(B,povRefList,faces);
    }

    for (VariationalProblem::linearBorderOperatorConst_iterator i = VP.beginLinearBorderOperator();
	 i != VP.endLinearBorderOperator(); ++i) {
      const Boundary& B = dynamic_cast<const Boundary&>((*(*i)).boundary());
      (*__internals).__setBoundaryType(B,povRefList,faces);
    }
  }

  dynamic_cast<Structured3DMesh&>(M).createReferences(Omega);

  const Scene& scene =Omega.scene();

  std::set<Reference::Representation> referencesList;
  for(POVRayReferences::iterator povRef = povRefList.begin();
      povRef!= povRefList.end(); ++povRef) {
    Reference::Representation ref;
    ref.resize(scene.nbObjects());
    for (size_t i=0; i<scene.nbObjects(); ++i) {
      const Object& O = scene.object(i);
      if (O.reference() == povRef->first) {
	dynamic_cast<Structured3DMesh&>(M).createReferences(Omega,O.reference());
      }
    }
    referencesList.insert(ref);
  }

  for(POVRayReferences::iterator povRef = povRefList.begin();
      povRef!= povRefList.end(); ++povRef) {
    for (size_t i=0; i<scene.nbObjects(); ++i) {
      const Object& O = scene.object(i);
      if (O.reference() == povRef->first) {

	SurfaceMeshOfTriangles* surfMesh
	  = new SurfaceMeshOfTriangles;

	Reference::Representation ref;
	ref.resize(scene.nbObjects());

	ref[i] = true;

	this->generateSurfacicMesh(O,
				   Omega,
				   *surfMesh,
				   dynamic_cast<Structured3DMesh&>(M),
				   ref,
				   referencesList);

	vrRefMesh[povRef->first].push_back(surfMesh);
      }
    }
  }

  // Now we must create the association between bc and surfMeshes

  // This map contains the association between bc and the surface meshes it
  // uses. (For each variable).
  bcMeshAssociation.bcSetSize(problem.numberOfUnknown());

  for (size_t i=0; i<problem.numberOfUnknown(); ++i) {
    const BoundaryConditionSet& bcSet
      = problem.boundaryConditionSet(i);

    for(size_t j=0; j<bcSet.nbBoundaryCondition(); ++j) {
      const BoundaryCondition& BC = bcSet[j];
      const Boundary& B = BC.boundary();
      switch(B.type()) {
      case (Boundary::structured3DMesh): {
	const BoundaryStructured3DMesh& bs
	  = dynamic_cast<const BoundaryStructured3DMesh&>(B);
	for (size_t k=0; k<6; ++k) {
	  Structured3DMesh& SMesh = dynamic_cast<Structured3DMesh&>(M);
	  if(bs.structMesh(k))
	    bcMeshAssociation.addPDEBoundaryConditionAndMesh(i,&BC,&SMesh.surfaceMeshOfQuadrangles(k));
	}
	break;
      }
      case (Boundary::povRay): {
	const BoundaryPOVRay& bp = dynamic_cast<const BoundaryPOVRay&>(B);
	for(size_t k=0; k<bp.nbPOVRef(); ++k) {
	  std::vector<SurfaceMesh*>& refMeshes = vrRefMesh[bp.POVRef(k)];
	  for(size_t l=0; l<refMeshes.size(); ++l)
	    bcMeshAssociation.addPDEBoundaryConditionAndMesh(i,&BC,refMeshes[l]);
	}
	break;
      }
      case (Boundary::surfaceMesh): {
	const BoundarySurfaceMesh& bs
	  = dynamic_cast<const BoundarySurfaceMesh&>(B);
	bcMeshAssociation.addPDEBoundaryConditionAndMesh(i,&BC,bs.surfaceMesh());
	break;
      }
      default: {
	fferr(2) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }
  }

  // Now sets the natural boundary conditions coming from a variational problem
  if(problem.type() == Problem::variationalProblem) {
    const VariationalProblem& VP = dynamic_cast<const VariationalProblem&>(problem);
    for (VariationalProblem::bilinearBorderOperatorConst_iterator i = VP.beginBilinearBorderOperator();
	 i != VP.endBilinearBorderOperator(); ++i) {
      const Boundary& B = dynamic_cast<const Boundary&>((*(*i)).boundary());

      switch(B.type()) {
      case (Boundary::structured3DMesh): {
	const BoundaryStructured3DMesh& bs
	  = dynamic_cast<const BoundaryStructured3DMesh&>(B);
	for (size_t k=0; k<6; ++k) {
	  Structured3DMesh& SMesh = dynamic_cast<Structured3DMesh&>(M);
	  if(bs.structMesh(k))
	    bcMeshAssociation.bilinearBorderOperatorAdd(*i, &SMesh.surfaceMeshOfQuadrangles(k));
	}
	break;
      }
      case (Boundary::povRay): {
	const BoundaryPOVRay& bp = dynamic_cast<const BoundaryPOVRay&>(B);
	for(size_t k=0; k<bp.nbPOVRef(); ++k) {
	  std::vector<SurfaceMesh*>& refMeshes = vrRefMesh[bp.POVRef(k)];
	  for(size_t l=0; l<refMeshes.size(); ++l)
	    bcMeshAssociation.bilinearBorderOperatorAdd(*i, refMeshes[l]);
	}
	break;
      }
      case (Boundary::surfaceMesh): {
	const BoundarySurfaceMesh& bs
	  = dynamic_cast<const BoundarySurfaceMesh&>(B);
	bcMeshAssociation.bilinearBorderOperatorAdd(*i, bs.surfaceMesh());
	break;
      }
      default: {
	fferr(2) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }

    for (VariationalProblem::linearBorderOperatorConst_iterator i = VP.beginLinearBorderOperator();
	 i != VP.endLinearBorderOperator(); ++i) {
      const Boundary& B = dynamic_cast<const Boundary&>((*(*i)).boundary());

      switch(B.type()) {
      case (Boundary::structured3DMesh): {
	const BoundaryStructured3DMesh& bs
	  = dynamic_cast<const BoundaryStructured3DMesh&>(B);
	for (size_t k=0; k<6; ++k) {
	  Structured3DMesh& SMesh = dynamic_cast<Structured3DMesh&>(M);
	  if(bs.structMesh(k))
	    bcMeshAssociation.linearBorderOperatorAdd(*i, &SMesh.surfaceMeshOfQuadrangles(k));
	}
	break;
      }
      case (Boundary::povRay): {
	const BoundaryPOVRay& bp = dynamic_cast<const BoundaryPOVRay&>(B);
	for(size_t k=0; k<bp.nbPOVRef(); ++k) {
	  std::vector<SurfaceMesh*>& refMeshes = vrRefMesh[bp.POVRef(k)];
	  for(size_t l=0; l<refMeshes.size(); ++l)
	    bcMeshAssociation.linearBorderOperatorAdd(*i, refMeshes[l]);
	}
	break;
      }
      case (Boundary::surfaceMesh): {
	const BoundarySurfaceMesh& bs
	  = dynamic_cast<const BoundarySurfaceMesh&>(B);
	bcMeshAssociation.linearBorderOperatorAdd(*i, bs.surfaceMesh());
	break;
      }
      default: {
	fferr(2) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
	std::exit(1);
      }
      }
    }    
  }
}

#warning REMOVE THIS NOW !
void plot(const SurfaceMeshOfTriangles& s,
	  std::set<const Cell*>& hlist,
	  Structured3DMesh& SMesh);
void plot2(const SurfaceMeshOfTriangles& s,
	   std::set<const Cell*>& hlist,
	   Structured3DMesh& SMesh);


void plotmedit(const size_t& nobject,
	       const SurfaceMeshOfTriangles& s_mesh,
	       std::set<const Cell*>& toTreatHexahedra,
	       std::set<const Cell*>& cuttedHexahedra,
	       std::vector<ReferenceCounting<std::map<Edge::Pair, Vertex*> > > verticesListesIntersection,
	       std::vector<ReferenceCounting<std::list<TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > > > >
	       triangleListesIntersectionEdges,
	       size_t nobjother,size_t ninter,size_t ninter2,size_t ntr1);

void plothexa(size_t ncase,std::set<const Cell*>& cuttedHexahedra);


/*! Generates a surfacic mesh using only characteristic function of an object
  and the Structured 3D Mesh.

  \warning Implementation could be improved and function size reduced.
*/
void SurfaceMeshGenerator::
generateSurfacicMesh(const Object& O,
		     const Domain& Omega,
		     SurfaceMeshOfTriangles& s_mesh,
		     Structured3DMesh& SMesh,
		     const Reference::Representation& ref,
		     const std::set<Reference::Representation>& referencesList) {

  const Shape& S = *(O.shape());
    
  typedef std::map<TinyVector<3>, Object*,
  SurfaceMeshGenerator::Internals::__ltv> ObjectReferences;

  ObjectReferences otherReferences;

  const Object& object = Omega.object();
  const Scene& scene = Omega.scene();

  switch (object.shapeType()) {
  case Shape::union_: {
    const Union& U = static_cast<const Union&>(*(object.shape()));
    for(Union::const_iterator i = U.begin();
	i != U.end(); ++i) {
      otherReferences[(*(*i)).reference()] = *i;
    }
    break;
  }  case Shape::intersection: {
    const Intersection& I = static_cast<const Intersection&>(*(object.shape()));
    Internals::__getIntersectionReferences(I, otherReferences);
    break;
  } case Shape::difference: {
      fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      break;
  } case Shape::not_: {
    //  fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      break;
  } default: {  
  //std::exit(1);
  }
  }	

  //  for(ObjectReferences::iterator i=otherReferences.begin();i!=otherReferences.end();++i)
  //    ffout(0) << (*i).first <<"\n";

  size_t nobject = scene.nbObjects();
  size_t nobjectToTreat = otherReferences.size();
  //ffout(0)<<"size other ref "<<nobjectToTreat<<"\n";

  (*__internals).verticesListes.resize(nobject);
  (*__internals).triangleListes.resize(nobject);
  (*__internals).triangleListesIntersectionEdges.resize(nobject);
  (*__internals).localTriangleListesEdges.resize(nobject);
  (*__internals).localTriangleList2Edges.resize(nobject);
  (*__internals).verticesListesIntersection.resize(nobject);
  (*__internals).edgesRef.resize(nobject);
  (*__internals).edgesRefCreate.resize(nobject);
  (*__internals).listTriangleintersection.resize(nobject);

    
  for(size_t no=0 ; no<nobject ; ++no) {
      (*__internals).triangleListes[no]= new SurfaceMeshGenerator::Internals::EdgePairList;
      (*__internals).triangleListesIntersectionEdges[no]=
	  new SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList;
      (*__internals).localTriangleListesEdges[no]= new SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList;
      (*__internals).localTriangleList2Edges[no]=
	  new SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList2;
      (*__internals).verticesListes[no]= new SurfaceMeshGenerator::Internals::VerticesList;
      (*__internals).verticesListesIntersection[no]= new SurfaceMeshGenerator::Internals::VerticesList;

      (*__internals).edgesRef[no]= new std::map<Edge::Pair, size_t> ;
      (*__internals).edgesRefCreate[no]= new std::map<Edge::Pair, size_t> ;
      (*__internals).listTriangleintersection[no]=
	  new SurfaceMeshGenerator::Internals::TriangleVerticesEdges;
  }

  
  /// at least one edge of the hexa has reference 1
  std::set<const Cell*> cuttedHexahedra;

  /// a triangulation has been generated inside the hexahedron
  std::set<const Cell*> meshedHexahedra;

  int num=0;
  if(nobjectToTreat==0) {
      (*__internals).__createSurface(SMesh,Omega,S,ref,num,
				     cuttedHexahedra,meshedHexahedra);
  }
  else {
      for(ObjectReferences::iterator i = otherReferences.begin();
	  i != otherReferences.end(); ++i) {
	  for(size_t n = 0; n<scene.nbObjects(); ++n) {
              Reference::Representation otherRef;
	      otherRef.resize(scene.nbObjects());
	      //ffout(0) << scene.object(n).reference() << ":"<< ((*i).first) << '\n';
	      if (scene.object(n).reference() == ((*i).first)) {
		  otherRef[n] = true;
		  //create surface objects
		  (*__internals).__createSurface(SMesh,Omega,*(scene.object(n).shape()),otherRef,num,
				   cuttedHexahedra,meshedHexahedra);
	      }
	  }
	  plothexa(num,meshedHexahedra);
	  if(num==0)
	      plothexa(num-1,cuttedHexahedra);
	  num++;
      }
  }

  std::set_difference (cuttedHexahedra.begin(), cuttedHexahedra.end(),
		     meshedHexahedra.begin(), meshedHexahedra.end(),
		     inserter((*__internals).toTreatHexahedra, (*__internals).toTreatHexahedra.begin()));

  std::set<const Cell*>::iterator iterat=(*__internals).toTreatHexahedra.begin();
  size_t treatsize=(*__internals).toTreatHexahedra.size();
  for(size_t yy=0 ; yy<treatsize ; ++yy)
  {
      SurfaceMeshGenerator::Internals::HexaTetraAssociation::iterator
      j=(*__internals).hexaTetraAssociation.find(*iterat);
      std::vector<TetrahedronByEdges>& T = *(((*j).second).first);
      const CartesianHexahedron& currentCell
	  = static_cast<const CartesianHexahedron&>(*(*iterat));
     // ffout(0)<<"*********************************\n";
      size_t test=0;
      std::set<const Cell*>::iterator temp=iterat++;
      for (std::vector<TetrahedronByEdges>::iterator currentT = T.begin();
	   currentT < T.end(); ++currentT) {

          std::vector<ReferenceCounting< std::vector<const Edge*> > > cutEdges;
	  cutEdges.resize(nobject);
	  for(size_t no=0 ; no<nobject ; ++no) {
	      cutEdges[no]= new std::vector<const Edge*>;
	  }
	  (*__internals).__createCutEdges(scene,cutEdges,otherReferences,currentT);
	  for(size_t no=0 ; no<nobject ; ++no) {
	      if((*cutEdges[no]).size()>0) {
		  test++;
	      }
	  }
	  if(test<2)
	      test=0;
	  else
	      test=2;
      }
      if(test!=2) {
	  (*__internals).toTreatHexahedra.erase(temp);
      }
  }
  //ffout(0)<<"nb tr objet 0 complet "<<(*(*__internals).triangleListes[0]).size()<<" \n";
  
  //  ffout(0)<<"liste points "<<(*__internals).listVerticesIntersectionPerEdges.size()<<"\n";
  //ffout(0)<<"nb tr intersection objet 0 "<<(*(*__internals).triangleListesIntersectionEdges[0]).size()<<" \n";

  size_t nobjother=0;
  for(size_t no=0;no<nobjectToTreat;++no) {
      nobjother+=(*(*__internals).triangleListes[no]).size();
  }
 // ffout(0)<<"nb tr objet1 complet "<<nobjother<<" \n";
 // ffout(0)<<"nb tr objet1 intersection "<<(*(*__internals).triangleListesIntersectionEdges[1]).size()<<" \n";

 /* if(scene.nbObjects()>2) {
      ffout(0)<<"nb tr objet2 intersection "<<(*(*__internals).triangleListesIntersectionEdges[2]).size()<<" \n";
  }*/

  ffout(0)<<"calculate points intersection\n";
  
  //create triangleListesIntersectionEdgesPerHexa for all objects
  (*__internals).__calculateListesIntersection(scene,otherReferences);

  //triangleListesIntersectionPerHexa is for the triangle creating by intersection 
  for(std::set<const Cell*>::iterator i=(*__internals).toTreatHexahedra.begin() ;
      i!=(*__internals).toTreatHexahedra.end() ; ++i)
  {
      (*__internals).triangleListesIntersectionPerHexa[*i].resize(nobject);
      for(size_t no=0 ; no<nobjectToTreat; ++no) {
	  (*__internals).triangleListesIntersectionPerHexa[*i][no]=
	      new SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList;
      }
  }
  if(nobjectToTreat!=0) {
      //calculate points intersection between object 0 and object 1
      (*__internals).__calculatePointsIntersection(scene,nobjectToTreat,0,1);

      for(std::set<const Cell*>::iterator i=(*__internals).toTreatHexahedra.begin() ;
	  i!=(*__internals).toTreatHexahedra.end() ; ++i)
      {
	  (*__internals).triangleListesIntersectionEdgesTempPerHexa[*i].resize(nobject);
	  for(size_t no=0 ; no<nobjectToTreat ; ++no) {
	      (*__internals).triangleListesIntersectionEdgesTempPerHexa[*i][no]=
	      new SurfaceMeshGenerator::Internals::TriangleVerticesMap;
	  }
	  for(size_t no=0 ; no<nobjectToTreat ; ++no) {
	      for(SurfaceMeshGenerator::Internals::TriangleVerticesEdgesList::iterator currentTriangle1
	   = (*(*__internals).triangleListesIntersectionEdgesPerHexa[*i][no]).begin();
	   currentTriangle1 != (*(*__internals).triangleListesIntersectionEdgesPerHexa[*i][no]).end();
	   ++currentTriangle1) {
		  (*(*__internals).
     triangleListesIntersectionEdgesTempPerHexa[*i][no])[&(*currentTriangle1)]=&(*currentTriangle1);
	      }
	  }
      }

      //create mesh intersection for the object 0 and 1
      (*__internals).__createTrianglesIntersection(0,1,nobjectToTreat);
      (*__internals).__createTrianglesIntersection(1,0,nobjectToTreat);
  }
  
  if(nobjectToTreat>2) {
      (*__internals).__createMeshIntersection(nobjectToTreat,scene);
  }

  (*__internals).plotlistenew(nobject,nobjectToTreat);

  //ajout des points de verticesListesIntersection qui sont dans le maillage final
  //ffout(0)<<"nb vertices object 0 "<<(*(*__internals).verticesListes[0]).size()<<"\n";
 // ffout(0)<<"nb vertices object 1 "<<(*(*__internals).verticesListes[1]).size()<<"\n";

  for(size_t kk=0 ; kk<nobject ; ++kk) {

      for(size_t n=0 ; n<(*(*__internals).listTriangleintersection[kk]).size(); ++n) {
	  TinyVector<2,TinyVector<2,Edge::Pair> > p0=((*(*__internals).listTriangleintersection[kk]))[n][0];
	  TinyVector<2,TinyVector<2,Edge::Pair> > p1=((*(*__internals).listTriangleintersection[kk]))[n][1];
	  TinyVector<2,TinyVector<2,Edge::Pair> > p2=((*(*__internals).listTriangleintersection[kk]))[n][2];
	  if(p0[0]==p0[1]) {
	      if((*(*__internals).verticesListesIntersection[kk]).find(p0[1][0])!=
	  (*(*__internals).verticesListesIntersection[kk]).end()) {
		  if((*(*__internals).verticesListes[kk]).find(p0[1][0])==(*(*__internals).verticesListes[kk]).end())
		  {
		      (*(*__internals).verticesListes[kk])[p0[1][0]]
		      =((*(*__internals).verticesListesIntersection[kk])[p0[1][0]]);
		  }
	      }
	      else
		  ffout(0)<<"pbs point 0 pas dans vertices\n";
	  }
	  if(p1[0]==p1[1]) {
	      if((*(*__internals).verticesListesIntersection[kk]).find(p1[1][0])!=
	  (*(*__internals).verticesListesIntersection[kk]).end()) {
		  if((*(*__internals).verticesListes[kk]).find(p1[1][0])==(*(*__internals).verticesListes[kk]).end())
		  {
		      (*(*__internals).verticesListes[kk])[p1[1][0]]=
		      ((*(*__internals).verticesListesIntersection[kk])[p1[1][0]]);
		  }
	      }
	      else
		  ffout(0)<<"pbs point 1 pas dans vertices\n";
	  }
	  if(p2[0]==p2[1]) {
	      if((*(*__internals).verticesListesIntersection[kk]).find(p2[1][0])!=
	  (*(*__internals).verticesListesIntersection[kk]).end()) {
		  if((*(*__internals).verticesListes[kk]).find(p2[1][0])==(*(*__internals).verticesListes[kk]).end())
		  {
		      (*(*__internals).verticesListes[kk])[p2[1][0]]=
		      ((*(*__internals).verticesListesIntersection[kk])[p2[1][0]]);
		  }
	      }
	      else
		  ffout(0)<<"pbs point 0 pas dans vertices\n";
	  }
      }
  }

 // ffout(0)<<"apres nb vertices object 0 "<<(*(*__internals).verticesListes[0]).size()<<"\n";
 // ffout(0)<<"apres nb vertices object 1 "<<(*(*__internals).verticesListes[1]).size()<<"\n";

#warning remove this
  (*__internals).plotliste(nobject); 

  size_t ntr=0;

  for(size_t n = 0; n<nobject; ++n)
    ntr+=(*(*__internals).verticesListes[n]).size();

  ntr+=(*__internals).listVerticesIntersectionPerEdges.size();
  
  s_mesh.setNumberOfVertices(ntr);
 // ffout(0)<<"nb vertices intersection "<<(*__internals).listVerticesIntersectionPerEdges.size()<<"\n";
  ffout(0)<<"nb tot vertices "<<s_mesh.numberOfVertices()<<"\n";

  //! copies vertices into the s_mesh.
  int i = 0;
  for(size_t n = 0; n<scene.nbObjects(); ++n) {
      for(SurfaceMeshGenerator::Internals::VerticesList::iterator splitVertex
	    =  (*(*__internals).verticesListes[n]).begin();
	  splitVertex != (*(*__internals).verticesListes[n]).end(); ++splitVertex) {
	  s_mesh.vertex(i) = (*(*splitVertex).second);
	  delete (*splitVertex).second;
	  (*splitVertex).second = &s_mesh.vertex(i);
	  i++;
	}
    }
  
  for(SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
      n=(*__internals).listVerticesIntersectionPerEdges.begin() ;
      n!=(*__internals).listVerticesIntersectionPerEdges.end() ; ++n) {
      s_mesh.vertex(i)=(*((*n).second));
      delete (*n).second;
      (*n).second = &s_mesh.vertex(i);
      i++;
  }

  i = 0;
  size_t ncell=0;

  for(size_t n = 0; n<scene.nbObjects(); ++n)
    ncell+=(*(*__internals).triangleListes[n]).size();

  size_t ntr1=(*(*__internals).triangleListes[0]).size();
  for(size_t no=0 ; no<nobject ; ++no) {
      ncell+=(*(*__internals).listTriangleintersection[no]).size();
  }
  size_t ninter=(*(*__internals).listTriangleintersection[0]).size();
  size_t ninter2=(*(*__internals).listTriangleintersection[1]).size();

  s_mesh.setNumberOfCells(ncell);
  ffout(0)<<"nb tot cells "<<s_mesh.numberOfCells()<<" \n";

  SurfaceMeshGenerator::Internals::MotherCellList::iterator motherCell
    = (*__internals).cellList.begin();


  for(size_t n = 0; n<scene.nbObjects(); ++n) {
    for(SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
	  = (*(*__internals).triangleListes[n]).begin();
	currentTriangle != (*(*__internals).triangleListes[n]).end();
	++currentTriangle) {
      Vertex& V0 = *((*(*__internals).verticesListes[n])[(*currentTriangle)[0]]);
      Vertex& V1 = *((*(*__internals).verticesListes[n])[(*currentTriangle)[1]]);
      Vertex& V2 = *((*(*__internals).verticesListes[n])[(*currentTriangle)[2]]);

	
      s_mesh.cell(i) = Triangle(V0,V1,V2);
#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
      s_mesh.cell(i).reference() = 1;
      s_mesh.cell(i).setMother(*motherCell);
      i++;
      motherCell++;
    }
  }

  for(size_t kk=0 ; kk<nobject ; ++kk) {
      for(size_t n=0 ; n<(*(*__internals).listTriangleintersection[kk]).size(); ++n) {

	  TinyVector<2,TinyVector<2,Edge::Pair> > p0=((*(*__internals).listTriangleintersection[kk]))[n][0];
	  TinyVector<2,TinyVector<2,Edge::Pair> > p1=((*(*__internals).listTriangleintersection[kk]))[n][1];
	  TinyVector<2,TinyVector<2,Edge::Pair> > p2=((*(*__internals).listTriangleintersection[kk]))[n][2];
	  Vertex *V0,*V1,*V2;
          std::pair<TinyVector<2,TinyVector<2,Edge::Pair> >,TinyVector<2,size_t> > pp0,pp1,pp2;
	  TinyVector<2,size_t> nuum;
	  nuum[0]=0;
	  nuum[1]=0;
	  pp0.second=nuum;
	  pp1.second=nuum;
	  pp2.second=nuum;
	  pp0.first=p0;
	  pp1.first=p1;
	  pp2.first=p2;

	  if(p0[0][0]==p0[1][0]) {
	      V0=((*(*__internals).verticesListes[kk])[p0[0][0]]);
	  }
	  else {
              SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	      ip0=(*__internals).listVerticesIntersectionPerEdges.find(pp0);
	      if(ip0!=(*__internals).listVerticesIntersectionPerEdges.end())
		  V0 =(*ip0).second;
	  }
	  if(p1[0][0]==p1[1][0]) {
	      V1=((*(*__internals).verticesListes[kk])[p1[0][0]]);
	  }
	  else {
              SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	      ip0=(*__internals).listVerticesIntersectionPerEdges.find(pp1);
	      if(ip0!=(*__internals).listVerticesIntersectionPerEdges.end())
		  V1 =(*ip0).second;
	  }
	  if(p2[0][0]==p2[1][0]) {
	      V2=((*(*__internals).verticesListes[kk])[p2[0][0]]);
	  }
	  else {
              SurfaceMeshGenerator::Internals::ListVerticesIntersectionPerEdges::iterator
	      ip0=(*__internals).listVerticesIntersectionPerEdges.find(pp2);
	      if(ip0!=(*__internals).listVerticesIntersectionPerEdges.end())
		  V2 =(*ip0).second;
	  }
	  s_mesh.cell(i) = Triangle(*V0,*V1,*V2);

#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
	  s_mesh.cell(i).reference() = 1;
	  s_mesh.cell(i).setMother(*motherCell);
	  i++;
	  motherCell++;
      }
  }

  //  plot2(s_mesh, (*__internals).toTreatHexahedra, SMesh);
  //ffout(0) << "plot medit \n";
  plotmedit(nobject,s_mesh, (*__internals).toTreatHexahedra,cuttedHexahedra,
	    (*__internals).verticesListesIntersection,(*__internals).triangleListesIntersectionEdges,
	    nobjother,ninter,ninter2,ntr1);
}

SurfaceMeshGenerator::SurfaceMeshGenerator()
  : __internals(new SurfaceMeshGenerator::Internals())
{
  ;
}

SurfaceMeshGenerator::~SurfaceMeshGenerator()
{
  ;
}

void plothexa(size_t ncase,std::set<const Cell*>& cuttedHexahedra) {
    char* cccc="hhhhhhhhhhhhh";
    if(ncase==0) {
        cccc="meshed1.mesh";
    }
    else if(ncase==1) {
        cccc="meshed2.mesh";
    }
    else {
        cccc="meshed3.mesh";
    }
    std::ofstream sortie3(cccc);
    sortie3<<"MeshVersionFormatted 1"<<" \n";
    sortie3<<" \n";
    sortie3<<"Dimension"<<" \n";
    sortie3<<"3"<<" \n";
    sortie3<<" \n";
    sortie3<<"Vertices"<<" \n";
    sortie3<<8*cuttedHexahedra.size()<<" \n";
    for (std::set<const Cell*>::iterator i = cuttedHexahedra.begin();
	 i != cuttedHexahedra.end(); ++i)
    {
	const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
	for (size_t j=0; j<8; ++j)
	{
	    sortie3<<H(j)[0]<<" "<<H(j)[1]<<" "<<H(j)[2]<<" 0"<<" \n";
	}
    }
    sortie3<<" \n";
    sortie3<<"Hexahedra"<<"\n";
    sortie3<<cuttedHexahedra.size()<<" \n";

    for(size_t i=0;i<cuttedHexahedra.size();i++)
	sortie3<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
    sortie3<<"End"<<" \n";
    
}

    


void plotmedit(const size_t& nobject,
	       const SurfaceMeshOfTriangles& s_mesh,
	       std::set<const Cell*>& toTreatHexahedra,
	       std::set<const Cell*>& cuttedHexahedra,
	       std::vector<ReferenceCounting<std::map<Edge::Pair, Vertex*> > > verticesListesIntersection,
	       std::vector<ReferenceCounting<std::list<TinyVector<3,TinyVector<2,TinyVector<2,Edge::Pair> > > > > >
	       triangleListesIntersectionEdges,
	       size_t nobjother,size_t ninter,size_t ninter2,size_t ntr1) {

  // **********************************************************************
std::ofstream sortie3("cutted.mesh");

    sortie3<<"MeshVersionFormatted 1"<<" \n";
    sortie3<<" \n";
    sortie3<<"Dimension"<<" \n";
    sortie3<<"3"<<" \n";
    sortie3<<" \n";
    sortie3<<"Vertices"<<" \n";
    sortie3<<8*cuttedHexahedra.size()<<" \n";
    for (std::set<const Cell*>::iterator i = cuttedHexahedra.begin();
	 i != cuttedHexahedra.end(); ++i)
    {
	const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
	for (size_t j=0; j<8; ++j)
	{
	    sortie3<<H(j)[0]<<" "<<H(j)[1]<<" "<<H(j)[2]<<" 0"<<" \n";
	}
    }
    sortie3<<" \n";
    sortie3<<"Hexahedra"<<"\n";
    sortie3<<cuttedHexahedra.size()<<" \n";

    for(size_t i=0;i<cuttedHexahedra.size();i++)
	sortie3<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
    sortie3<<"End"<<" \n";
    

    
  std::ofstream sortie("intersection.mesh");
       
  sortie<<"MeshVersionFormatted 1"<<" \n";
  sortie<<" \n";
  sortie<<"Dimension"<<" \n";
  sortie<<"3"<<" \n";
  sortie<<" \n";
  sortie<<"Vertices"<<" \n";
  sortie<<8*toTreatHexahedra.size()+s_mesh.numberOfVertices()<<" \n";
  for (std::set<const Cell*>::iterator i = toTreatHexahedra.begin();
       i != toTreatHexahedra.end(); ++i)
    {
      const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
      for (size_t j=0; j<8; ++j)
	{
	  sortie<<H(j)[0]<<" "<<H(j)[1]<<" "<<H(j)[2]<<" 0"<<" \n";
	}
    }
  for(size_t i=0;i<s_mesh.numberOfVertices();++i)
    {
      sortie<<s_mesh.vertex(i)[0]<<" "<<s_mesh.vertex(i)[1]<<" "<<s_mesh.vertex(i)[2]<<" 0"<<" \n";
    }

  /*        for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
	    {
	    const Triangle& T = s_mesh.cell(i);
	    sortie<<T(0)[0]<<" "<<T(0)[1]<<" "<<T(0)[2]<<" 0"<<" \n";
	    sortie<<T(1)[0]<<" "<<T(1)[1]<<" "<<T(1)[2]<<" 0"<<" \n";
	    sortie<<T(2)[0]<<" "<<T(2)[1]<<" "<<T(2)[2]<<" 0"<<" \n";
  
	    }*/
  sortie<<" \n";
  sortie<<"Triangles"<<"\n";
  sortie<<s_mesh.numberOfCells()<<"\n";
 // ffout(0)<<"fin ecriture vertex\n";
  for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
    {
      const Triangle& T = s_mesh.cell(i);
     // ffout(0)<<s_mesh.vertexNumber(T(0))<<" "<<s_mesh.vertexNumber(T(1))<<" "<<s_mesh.vertexNumber(T(2))<<"\n";
      sortie<<s_mesh.vertexNumber(T(0))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(1))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(2))+8*toTreatHexahedra.size()+1;
      
//      	  sortie<<3*i+1+8*toTreatHexahedra.size()<<" "<<3*i+2+8*toTreatHexahedra.size()<<" //"<<3*i+3+8*toTreatHexahedra.size()<<" "<<1<<"\n";
      if(i<ntr1)
	  sortie<<" 1"<<"\n";
      else if(i<(nobjother))
	  sortie<<" 2"<<"\n";
      else if(i<(nobjother+ninter))
	  sortie<<" 3"<<"\n";
      else if(i<(nobjother+ninter+ninter2))
	  sortie<<" 4"<<"\n";
      else
	  sortie<<" 5"<<"\n";
    }
 // ffout(0)<<"fin ecriture triangles\n";
  sortie<<" \n";
  sortie<<"Hexahedra"<<"\n";
  sortie<<toTreatHexahedra.size()<<" \n";

  for(size_t i=0;i<toTreatHexahedra.size();i++)
    sortie<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
  sortie<<"End"<<" \n";
 // ffout(0)<<"fin ecriture intersection.mesh\n";

}


#warning REMOVE THIS
void SurfaceMeshGenerator::Internals::__getIntersectionReferences(const Intersection& I,
								  std::map<TinyVector<3>, Object*, SurfaceMeshGenerator::Internals::__ltv>& otherReferences)
{
  for(Intersection::const_iterator i = I.begin();
      i != I.end(); ++i) {
    if ((*(*i)).shapeType() == Shape::intersection) {
      const Intersection& I2 = static_cast<const Intersection&>(*(*(*i)).shape());
      SurfaceMeshGenerator::Internals::__getIntersectionReferences(I2, otherReferences);
    } else {
      otherReferences[(*(*i)).reference()] = *i;
      ffout(0) << (*(*i)).reference() << "\n";
    }
  }
}

// #include <vtkPolyDataMapper.h>
// #include <vtkRenderWindow.h>
// #include <vtkRenderWindowInteractor.h>
// #include <vtkTriangle.h>
// #include <vtkHexahedron.h>
// #include <vtkTetra.h>
// #include <vtkUnstructuredGrid.h>
// #include <vtkDataSetMapper.h>
// #include <vtkDataSetToPolyDataFilter.h>
// #include <vtkDoubleArray.h>

// void plot2(const SurfaceMeshOfTriangles& s,
// 	   std::set<const Cell*>& hlist,
// 	   Structured3DMesh& m)
// {
//   vtkRenderer *ren1= vtkRenderer::New();

//   vtkActor *anActor1 = vtkActor::New();
//   vtkActor *anActor2 = vtkActor::New();

//   {
//     vtkPoints* vertices = vtkPoints::New();

//     vertices->SetNumberOfPoints(m.numberOfVertices());

//     for (size_t i=0; i<m.numberOfVertices(); ++i) {
//       const Vertex& X = m.vertex(i);
//       vertices->InsertPoint(i,X[0],X[1],X[2]);
//     }

//     vtkHexahedron* hexahedron = vtkHexahedron::New();

//     vtkUnstructuredGrid* anHexahedraGrid = vtkUnstructuredGrid::New();
//     anHexahedraGrid->Allocate(m.numberOfCells(),1);

//     for (std::set<const Cell*>::iterator i = hlist.begin();
// 	 i != hlist.end(); ++i) {
//       const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
//       for (size_t j=0; j<8; ++j)
// 	hexahedron->GetPointIds()->SetId(j,m.vertexNumber(H(j)));

//       anHexahedraGrid->InsertNextCell(hexahedron->GetCellType(),
// 				      hexahedron->GetPointIds());
//     }

//     anHexahedraGrid->SetPoints(vertices);

//     vtkDoubleArray* values = vtkDoubleArray::New();
//     values->Resize(m.numberOfVertices());
//     for (size_t i=0; i<m.numberOfVertices(); ++i) {
//       values->InsertNextValue(1);
//     }

//     anHexahedraGrid->GetPointData()->SetScalars(values);

//     // We create an instance of vtkPolyDataMapper to map the polygonal data 
//     // into graphics primitives. We connect the output of the cone souece 
//     // to the input of this mapper 

//     vtkDataSetMapper* mapper = vtkDataSetMapper::New();
//     mapper->SetInput(anHexahedraGrid);

//     // create an actor to represent the cone. The actor coordinates rendering of
//     // the graphics primitives for a mapper. We set this actor's mapper to be
//     // coneMapper which we created above.
//     //

//     vtkProperty* prop = vtkProperty::New();
//     prop->SetRepresentationToWireframe();

//     anActor1->SetMapper( mapper );
//     anActor1->SetProperty(prop);

//   }


//   {
//     vtkPoints* vertices = vtkPoints::New();

//     vertices->SetNumberOfPoints(s.numberOfVertices());

//     for (size_t i=0; i<s.numberOfVertices(); ++i) {
//       const Vertex& X = s.vertex(i);
//       vertices->InsertPoint(i,X[0],X[1],X[2]);
//     }

//     vtkTriangle* triangle = vtkTriangle::New();

//     vtkUnstructuredGrid* aTriangleGrid = vtkUnstructuredGrid::New();
//     aTriangleGrid->Allocate(s.numberOfCells(),1);

//     for (size_t i=0; i<s.numberOfCells(); ++i) {
//       const Triangle& T = s.cell(i);
//       triangle->GetPointIds()->SetId(0,s.vertexNumber(T(0)));
//       triangle->GetPointIds()->SetId(1,s.vertexNumber(T(1)));
//       triangle->GetPointIds()->SetId(2,s.vertexNumber(T(2)));

//       aTriangleGrid->InsertNextCell(triangle->GetCellType(),
// 				    triangle->GetPointIds());
//     }

//     aTriangleGrid->SetPoints(vertices);

//     vtkDoubleArray* values = vtkDoubleArray::New();
//     values->Resize(s.numberOfVertices());
//     for (size_t i=0; i<s.numberOfVertices(); ++i) {
//       values->InsertNextValue(0);
//     }

//     aTriangleGrid->GetPointData()->SetScalars(values);

//     // We create an instance of vtkPolyDataMapper to map the polygonal data 
//     // into graphics primitives. We connect the output of the cone souece 
//     // to the input of this mapper 

//     vtkDataSetMapper* mapper = vtkDataSetMapper::New();
//     mapper->SetInput(aTriangleGrid);


//     // create an actor to represent the cone. The actor coordinates rendering of
//     // the graphics primitives for a mapper. We set this actor's mapper to be
//     // coneMapper which we created above.
//     //
//     anActor2->SetMapper( mapper );

//   }

//   // Create the Renderer and assign actors to it. A renderer is like a
//   // viewport. It is part or all of a window on the screen and it is
//   // responsible for drawing the actors it has.  We also set the background
//   // color here
//   //
//   //  ren1->AddActor( anActor1 );
//   ren1->AddActor( anActor2 );
//   ren1->SetBackground( 0.1, 0.2, 0.4 );

//   //
//   // Finally we create the render window which will show up on the screen
//   // We put our renderer into the render window using AddRenderer. We also
//   // set the size to be 300 pixels by 300
//   //
//   vtkRenderWindow *renWin = vtkRenderWindow::New();
//   renWin->AddRenderer( ren1 );
//   renWin->SetSize( 300, 300 );

//   vtkRenderWindowInteractor* iren = vtkRenderWindowInteractor::New();
//   iren->SetRenderWindow(renWin);

//   // now we loop over 360 degreeees and render the cone each time
//   //
//   // render the image
//   renWin->Render();
//   iren->Start();
//   //
//   // Free up any objects we created
//   //
//   //   cone->Delete();
//   //   coneMapper->Delete();
//   //   coneActor->Delete();
//   //   ren1->Delete();
// }
