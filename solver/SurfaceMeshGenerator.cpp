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
  class IntersectionPoints
  //class SurfaceMeshGenerator::Internals::IntersectionPoints
{
public :
    TinyVector<2,size_t> numpair;
    std::vector<const  Vertex* > listofPoints;
    TinyVector< 3,size_t > cutTriangle1;
    TinyVector< 3,size_t > cutTriangle2;

    inline const size_t size() const {
	return listofPoints.size();
    }

    void addPoint(const Vertex*&  V) {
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

  typedef std::map<TinyVector<3,real_t>,
		   std::vector<SurfaceMesh*>, __ltv> VRRefMesh;

  typedef std::list<TinyVector<3,Edge::Pair> > EdgePairList;      
  typedef std::list<const Cell*> MotherCellList;

  typedef std::map<const Cell*, 
		   std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
			     ReferenceCounting<std::vector<Edge> > > > HexaTetraAssociation;

  typedef std::map<Edge::Pair, Vertex*> VerticesList;
  typedef std::map<TinyVector<3>, Object*, SurfaceMeshGenerator::Internals::__ltv> ObjectReferences;

  //! list of cut edges and intersection vertex.
  std::vector<ReferenceCounting<std::map<Edge::Pair, size_t> > > edgesRef;

  typedef std::map<const Cell*, std::vector<ReferenceCounting<EdgePairList> > >
  TriangleListesIntersectionEdgesPerHexa;
  TriangleListesIntersectionEdgesPerHexa triangleListesIntersectionEdgesPerHexa;

  std::vector<ReferenceCounting<EdgePairList> > triangleListes;
  std::vector<ReferenceCounting<EdgePairList> > localTriangleListesEdges;
  EdgePairList localTriangleList;
 

  //! This list is used to provide an orientation to the Surfacic Elements.
  std::list<TinyVector<3> > InsideVertexList;

  //! list of cut edges and intersection vertex.
  std::vector<ReferenceCounting<VerticesList> > verticesListes;
  std::vector<ReferenceCounting<VerticesList> > verticesListesIntersection;

  HexaTetraAssociation hexaTetraAssociation;
  std::set<const Cell*> toTreatHexahedra;

  typedef std::list<ReferenceCounting<Vector<Triangle> > > ListOfTriangleList;
  typedef std::list<ReferenceCounting<Vector<Vertex*> > > ListOfVertexList;

  ListOfVertexList  listOfVertexList;
  ListOfVertexList  listOfVertexListIntersection;
  std::map<const Vertex*,const Vertex*>   listOfVertexMesh;
  ListOfTriangleList listOfTriangleList;
  ListOfTriangleList listOfTriangleListIntersection;
  
  typedef std::map<const Cell*, std::list<Triangle*> > MapCellTriangle;
  typedef std::list<ReferenceCounting< MapCellTriangle > > ListOfHexaToTriangle;
  ListOfHexaToTriangle listOfHexaToTriangle;

  typedef std::pair<const Triangle*,const Triangle*> PairTriangleNew;
  //std::vector<Vertex*> listVertexIntersectionNew;
  typedef std::map< std::pair<const Vertex*,const Vertex*> ,
        TinyVector<2,const Vertex* > > PIntersection;
  PIntersection listVertexIntersectionNew;

  typedef std::map< PairTriangleNew , IntersectionPoints> PairTriangleToIntersectionPoints;
  PairTriangleToIntersectionPoints pairTriangleToIntersectionPoints;

  std::vector<ReferenceCounting< std::map<const Vertex*,size_t> > > edgesRefVertex;

  std::vector<Triangle> triangleListIntersectionNew;

  std::map<const Vertex*,TinyVector<2,const Triangle*> > vertexInTriangles;
  std::map<const Triangle*,TinyVector<2,const Vertex*> > triangleWithVertex;

  MotherCellList cellList;
  std::vector<ReferenceCounting<MotherCellList> > cellListObject;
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
				     size_t no,
				     size_t no2);

  void __setBoundaryType(const Boundary& B,
			 POVRayReferences& vrRefList,
			 TinyVector<6,bool>& faces);

  size_t __IsInTriangle(const TinyVector<2,size_t> & num,
			const TinyVector<3,TinyVector<3> > & triangleVector );
  
  void __InTriangle(const Vertex& P,
		    TinyVector<3,const Vertex *> & V,
		    size_t& ncompt);

  void __inout(const size_t& numobject,
	       const int& ttn0,
	       const Vertex*& V0,
	       const Vertex*& V1);

  TinyVector<4, real_t>  __EquationPlan(const TinyVector<3,const Vertex *> & V);
  void __DeterminatePoint(const size_t& ncase,
			  const Vertex* & Vo0,
			  const Vertex* & Vo1,
			  TinyVector<3, const Vertex* > & V,
			  IntersectionPoints& Pinter);
  void __CalculPoint(const size_t& objectNumber,
		     const size_t& numobject,
		     std::list<Triangle*>::iterator & currentTriangle,
		     std::list<Triangle*>::iterator & currentTriangle1,
		     IntersectionPoints & Pinter);

  void __createPointIntersection(const size_t& numobject,
				 const size_t& objectNumber,
				 std::list<Triangle*>::iterator currentTriangle1,
				 std::list<Triangle*>::iterator currentTriangle);
  
  const Vertex& __determinateNumber(const int& p,
				    const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint);
 void __determinateCase(const int& ncase,
			   const TriangleCut & K,
			   TinyVector<3,int>& tt,
			   TinyVector<3,int>& pp);
  void __addTriangle(const Vertex& V0,
		     const Vertex& V1,
		     const Vertex& V2,
		     const Cell* cell);
  void __createCase1(int ncase,
		     const TriangleCut& K,
		     const Cell* cell);

  void __createCase2(int ncase,
		     const TriangleCut& K,
		     const Cell* cell);

  void __createLocalListIntersection(const size_t& objectNumber,
				     const Triangle*& currentTriangle,
				     TriangleCut & K,
				     const Cell* cell);
  
  TinyVector<3,TinyVector<2,int> > __determinateEdgeCut(const size_t& numobject,
					 const size_t & objectNumber,
					 const Triangle*& currentTriangle,
					 const Cell* cell);

  TinyVector<3,size_t> __putEdgeRef(const size_t& ncase,
				    const Triangle& currentTriangle,
				    TriangleCut& K);

  void __createListTriangle(const TriangleCut& K,
			    const Cell* cell);

  void __createByEdges(const TriangleCut& K,const Cell* cell) ;
  void  __createNotIn(const TriangleCut& K,const Cell* cell);
  void  __createNotIn2(const TriangleCut& K,const Cell* cell);
  void __createTrianglesIntersection(const size_t& numobject,
				     const size_t& objectNumber);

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

  bool __isDegenerate(const Triangle& T);
  void __casePinterNotInList(const TriangleCut& K,const Cell* cell);
  TinyVector<3,const Vertex*> __determinatePinterNotInList(const TriangleCut& K, TinyVector<3,size_t>);
/// @todo FUNCTION TO REMOVE
  static void __getIntersectionReferences(const Intersection& I,
					  std::map<TinyVector<3>, Object*, Internals::__ltv>& otherReferences);
  void plotliste();
  void plotini(size_t nobjectToTreat);

public:
  Internals()
  {
    ;
  }
};



class SurfaceMeshGenerator::Internals::TriangleCut
: public Triangle
{
public :
    TinyVector<3,TinyVector<2,int> > edgecut;
    TinyVector<3,size_t> isInTriangle;
    TinyVector<3,TinyVector<2,const Vertex*> > pointsIntersection;
    std::map< const Vertex* ,const Vertex*> pointsin;
    size_t numobject;
    size_t otherobject;

    //constructor
    TriangleCut() {
    }
    TriangleCut(const TriangleCut& K) {
	edgecut=K.edgecut;
	isInTriangle=K.isInTriangle;
	pointsIntersection=K.pointsIntersection;
	pointsin=K.pointsin;
	numobject=K.numobject;
	otherobject=K.otherobject;
    }
    TriangleCut(const Vertex& v0,
		const Vertex& v1,
		const Vertex& v2,
		size_t num,
		size_t num2)
    {
	__vertices[0] = (Vertex*)&v0;
	__vertices[1] = (Vertex*)&v1;
	__vertices[2] = (Vertex*)&v2;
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

  for (int l = 0; l<20; l++) { // 3% error after 5 iterations.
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

 // return vs;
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
	    (*localTriangleListesEdges[objectNumber]).push_front( TinyVector<3,Edge::Pair>());
	  //  cellList.push_front(&currentCell);

	    //! Sets the triangle vertices (actually just store the edge where it lives).
            EdgePairList::iterator currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();

	    for(size_t i=0; i<cutEdges.size(); ++i) {
                Edge::Pair e=(*cutEdges[i]);
		(*currentTriangleEdges)[i] = e;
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
	    (*localTriangleListesEdges[objectNumber]).push_front(TinyVector<3,Edge::Pair>());

	 //   cellList.push_front(&currentCell);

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
            EdgePairList::iterator currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();
	    	    
	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge) {
		for(size_t i=0; i<3; ++i) {
                    Edge::Pair e=(currentCutEdge->first);
		    (*currentTriangleEdges)[i] = e;
		    ++currentCutEdge;
		}
	    }
	    else {
		for(int i=2; i>=0; --i) {
                    Edge::Pair e=(currentCutEdge->first);
		    (*currentTriangleEdges)[i] = e;
		    ++currentCutEdge;
		}
	    }
	    for (size_t i=0; i<4; ++i) {
		(*verticesListesIntersection[objectNumber])[*cutEdges[i]] =
		new Vertex(__splitEdge(*cutEdges[i], ref, S));

	    }

	    //! Addes a triangle to the list.
	    (*localTriangleListesEdges[objectNumber]).push_front( TinyVector<3,Edge::Pair>());

	    //cellList.push_front(&currentCell);

	    currentTriangleEdges
		= (*localTriangleListesEdges[objectNumber]).begin();
	    
	    //! Sets the triangle vertices (actually just store the edge where it lives).
	    currentCutEdge = cutEdgesMap.begin();
	    if (!swapEdge) {
		for(int i=2; i>=0; --i) {
		    ++currentCutEdge;
		  //  (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
                    Edge::Pair e=(currentCutEdge->first);
		    (*currentTriangleEdges)[i] = e;
		}
	    }
	    else {
		for(size_t i=0; i<3; ++i) {
		    ++currentCutEdge;
		   // (*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
                    Edge::Pair e=(currentCutEdge->first);
		    (*currentTriangleEdges)[i] = e;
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
			      size_t no,
			      size_t no2) {
    size_t nobject=scene.nbObjects();

    if(no< nobject and no2<nobject) {
        ListOfHexaToTriangle::iterator hexait=listOfHexaToTriangle.begin();
        ListOfHexaToTriangle::iterator hexait0=hexait;
	++hexait;
        ListOfHexaToTriangle::iterator hexait1=hexait;
	MapCellTriangle hexaToTriangle0=*(*hexait0);
	MapCellTriangle hexaToTriangle1=*(*hexait1);

	for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	{
	    MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
            MapCellTriangle::iterator it1=hexaToTriangle1.find(*i);
	    if(it0!=hexaToTriangle0.end() and it1!=hexaToTriangle1.end()) {
                   std::list<Triangle*> listTriangle0=(*it0).second;
                   std::list<Triangle*> listTriangle1=(*it1).second;
	    for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	 jt0!=listTriangle0.end() ; ++jt0) {
		    for(std::list<Triangle*>::iterator jt1=listTriangle1.begin() ;
	   jt1!=listTriangle1.end() ; ++jt1) {
			__createPointIntersection(no,no2,jt0,jt1);
		    }
		}
		
	    }
	    else {
		//ffout(0)<<"pas d'intersection dans l'hexa\n";
	    }
	}
    }
}

void SurfaceMeshGenerator::Internals::
__calculateListesIntersection(const Scene& scene,
			      ObjectReferences& otherReferences) {
    size_t nobject = scene.nbObjects();
    size_t nobjectToTreat = otherReferences.size();
    if(nobjectToTreat==0)
	nobjectToTreat=1;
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
	    new EdgePairList;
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
	    for (EdgePairList::iterator t = (*localTriangleListesEdges[no]).begin();
	  t != (*localTriangleListesEdges[no]).end(); ++t) {
		(*triangleListesIntersectionEdgesPerHexa[*i][no]).push_front(*t);

	    }
	}

	for(size_t no=0 ; no<nobject ; ++no) {
	    (*localTriangleListesEdges[no]).clear();
	}
    }

}

bool SurfaceMeshGenerator::Internals::__isDegenerate(const Triangle& T) {

    if(&(T(0))==&(T(1)) or &(T(0))==&(T(2)) or &(T(1))==&(T(2)))
	return true;
    else
	return false;
}

TinyVector<3,const Vertex*> SurfaceMeshGenerator::Internals::__determinatePinterNotInList(const TriangleCut& K,
											  TinyVector<3,size_t> ncase) {
    TinyVector<3,const Vertex*> ABC;
    ABC[0]=(K.pointsIntersection[ncase[0]][0]);
    if(K.pointsIntersection[ncase[1]][0]!=ABC[0]) {
	ABC[1]=(K.pointsIntersection[ncase[1]][0]);
    }
    else {
	ABC[1]=(K.pointsIntersection[ncase[1]][1]);
    }
    if(K.pointsIntersection[ncase[2]][0]!=ABC[0] and K.pointsIntersection[ncase[2]][0]!=ABC[1]) {
	ABC[2]=(K.pointsIntersection[ncase[2]][0]);
    }
    else {
	ABC[2]=(K.pointsIntersection[ncase[2]][1]);
    }
    return ABC;

}
void SurfaceMeshGenerator::Internals::__casePinterNotInList(const TriangleCut& K,
							    const Cell* cell){
    TinyVector<3,const Vertex*> ABC;
    TinyVector<3,size_t> ncase;
    if(K.pointsIntersection[0][0]==K.pointsIntersection[0][1]) {
	ncase[0]=0;
	ncase[1]=1;
	ncase[2]=2;
	ABC=__determinatePinterNotInList(K,ncase);
    }
    else if(K.pointsIntersection[1][0]==K.pointsIntersection[1][1]) {
	ncase[0]=1;
	ncase[1]=0;
	ncase[2]=2;
	ABC=__determinatePinterNotInList(K,ncase);

    }
    else if(K.pointsIntersection[2][0]==K.pointsIntersection[2][1]) {
	ncase[0]=2;
	ncase[1]=1;
	ncase[2]=0;
	ABC=__determinatePinterNotInList(K,ncase);

    }
    else {
	ABC[0]=K.pointsIntersection[0][0];
	ABC[1]=K.pointsIntersection[1][0];
	ABC[2]=K.pointsIntersection[2][0];
    }
    __addTriangle(*ABC[0],*ABC[1],*ABC[2],cell);
}

void SurfaceMeshGenerator::Internals::plotini(size_t nobjectToTreat) {
    std::ofstream sortie2("ini.mesh");
    sortie2<<"MeshVersionFormatted 1"<<" \n";
    sortie2<<" \n";
    sortie2<<"Dimension"<<" \n";
    sortie2<<"3"<<" \n";
    sortie2<<" \n";
    sortie2<<"Vertices"<<" \n";
    size_t nn=0,compt=0;
    TinyVector<10,size_t> num;
    for(size_t numObj=0 ; numObj<nobjectToTreat ; ++numObj) {
	nn+=(*triangleListes [numObj]).size();
	if(compt<10)
	    num[compt]=nn;
	++compt;
    }
    sortie2<<3*nn<<"\n";

    for(size_t numObj=0 ; numObj<nobjectToTreat ; ++numObj) {
	for (SurfaceMeshGenerator::Internals::EdgePairList::iterator
      i = (*triangleListes[numObj]).begin();
      i != (*triangleListes [numObj]).end(); ++i) {
            SurfaceMeshGenerator::Internals::VerticesList& V = (*verticesListes[numObj]);
	    const Vertex& V0=* V[(*i)[0]];
	    const Vertex& V1=* V[(*i)[1]];
	    const Vertex& V2=* V[(*i)[2]];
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
	if(nj<num[0])
	    sortie2<<" 2 \n";
	else if(nj<num[1])
	    sortie2<<" 3 \n";
	else if(nj<num[2])
	    sortie2<<" 4 \n";
	else if(nj<num[3])
	    sortie2<<" 5 \n";
	else if(nj<num[4])
	    sortie2<<" 6 \n";
	else 
	    sortie2<<" 7 \n";
    }
    sortie2<<"End"<<" \n";
}

void SurfaceMeshGenerator::Internals::plotliste() {
    std::ofstream sortie2("liste2.mesh");
    sortie2<<"MeshVersionFormatted 1"<<" \n";
    sortie2<<" \n";
    sortie2<<"Dimension"<<" \n";
    sortie2<<"3"<<" \n";
    sortie2<<" \n";
    sortie2<<"Vertices"<<" \n";
    size_t nn=0,compt=0;
    TinyVector<10,size_t> num;
    for(std::list<ReferenceCounting<Vector<Triangle> > >::iterator 	i=(listOfTriangleListIntersection).begin();
	i!=(listOfTriangleListIntersection).end();++i) {
	nn+=(*(*i)).size();
	if(compt<10)
	    num[compt]=nn;
	++compt;
    }
    sortie2<<3*nn<<"\n";
    for(std::list<ReferenceCounting<Vector<Triangle> > >::iterator 	i=(listOfTriangleListIntersection).begin();
	i!=(listOfTriangleListIntersection).end();++i) {
	Vector<Triangle> triangleListIntersection=*(*i);
	for(size_t size=0 ; size<triangleListIntersection.size() ; ++size) {
	    const Triangle& T=triangleListIntersection[size];
	    const Vertex& V0=T(0);
	    const Vertex& V1=T(1);
	    const Vertex& V2=T(2);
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
	if(nj<num[0])
	    sortie2<<"  "<<2<<" \n";
	else if(nj<num[1])
	    sortie2<<" 3 \n";
	else if(nj<num[2])
	    sortie2<<" 4 \n";
	else if(nj<num[3])
	    sortie2<<" 5 \n";
	else if(nj<num[4])
	    sortie2<<" 6 \n";
	else
	    sortie2<<" 7 \n";
    }
    sortie2<<"End"<<" \n";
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
	if(bary[0]>=eps && bary[1]>=eps && (1.-bary[0]-bary[1])>=eps) {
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
	     TinyVector<3,const Vertex* > & V,
	     size_t& compt) {

    compt=0;
    TinyVector<3,TinyVector<3,real_t> >  triangleVector;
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
__EquationPlan(const TinyVector<3,const Vertex *> & V){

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
		   const Vertex* & Vo0,
		   const Vertex* & Vo1,
		   TinyVector<3,const Vertex* > & V,
		   IntersectionPoints& Pinter) {
    std::pair<const Vertex*,const Vertex*> pV(Vo0,Vo1);
    std::pair<const Vertex*,const Vertex*> pV2(Vo1,Vo0);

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

    TinyVector<3> Vo01 = (*Vo1).Vector3() - (*Vo0).Vector3();
    TinyVector<3> V01 = (*V[1]).Vector3() - (*V[0]).Vector3();
    TinyVector<3> V12 = (*V[2]).Vector3() - (*V[1]).Vector3();
    TinyVector<3> V02 = (*V[2]).Vector3() - (*V[0]).Vector3();
    
    real_t norm1=Norm(Vo01);
    pscalar=coeff*Vo01;
    num=0;
    if(std::abs(pscalar)>1e-10) {
	k=-(coeff*(*Vo0).Vector3()+d)/pscalar;
	P=(*Vo0)+k*Vo01;
	
	TinyVector<3> V0P=P.Vector3()-(*V[0]).Vector3();
	TinyVector<3> V1P=P.Vector3()-(*V[1]).Vector3();
	TinyVector<3> V2P=P.Vector3()-(*V[2]).Vector3();

	real_t norm2=Norm(P.Vector3()-(*Vo0).Vector3());
	real_t norm3=Norm(P.Vector3()-(*Vo1).Vector3());
	real_t inV01=Norm(V01^V0P);
	real_t inV12=Norm(V12^V1P);
	real_t inV02=Norm(V02^V2P);

	if(/*norm2>epsilon and norm3>epsilon and*/ std::abs((norm2+norm3)-norm1) < epsilon ) {
	    if(ncase<3) {
		__InTriangle(P,V,num);
		if(num==3) {
		    if(!(norm2>epsilon)) {
			Pinter.addPoint(Vo0);
		    }
		    else if(!(norm3>epsilon)) {
			Pinter.addPoint(Vo1);
		    }
		    else if(listVertexIntersectionNew.find(pV)==listVertexIntersectionNew.end()
	 and listVertexIntersectionNew.find(pV2)==listVertexIntersectionNew.end()) {
			listVertexIntersectionNew[pV][0]=new Vertex (P.Vector3());
			listVertexIntersectionNew[pV][1]=new Vertex (P.Vector3());
			Pinter.addPoint(listVertexIntersectionNew[pV][0]);
		    }
		    else {
			if(listVertexIntersectionNew.find(pV)!=listVertexIntersectionNew.end()) {
			    if(Norm((*(*listVertexIntersectionNew.find(pV)).second[0]).Vector3()
	   -P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[0]);
			    }
			    else if(Norm((*(*listVertexIntersectionNew.find(pV)).second[1]).Vector3()
		-P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[1]);
			    }
			    else {
				listVertexIntersectionNew[pV][1]=new Vertex (P.Vector3());
				Pinter.addPoint(listVertexIntersectionNew[pV][1]);
			    }
			}
			else {
			    if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[0]).Vector3()
	     -P.Vector3())<1e-6) {
			    Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[0]);
			}
			    else if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[1]).Vector3()
		-P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[1]);
			    }
			    else {
				listVertexIntersectionNew[pV2][1]=new Vertex (P.Vector3());
				Pinter.addPoint(listVertexIntersectionNew[pV2][1]);
			    }
			}
		    }
		    Pinter.cutTriangle1[ncase]=Pinter.size();
		    
		}
	    }
	    else if(inV01> epsilon and inV02> epsilon and inV12> epsilon ) {
		__InTriangle(P,V,num);
		if(num==3) {
		    //ffout(0)<<"ajout du point cas 2\n";
		    //ffout(0)<<P.Vector3()[0]<<" "<<P.Vector3()[1]<<" "<<P.Vector3()[2]<<" \n";
		    //listVertexIntersectionNew.push_back(new Vertex (P.Vector3()));
		    PIntersection PIn;
		    if(!(norm2>epsilon)) {
			Pinter.addPoint(Vo0);
		    }
		    else if(!(norm3>epsilon)) {
			Pinter.addPoint(Vo1);
		    }
		    else if(listVertexIntersectionNew.find(pV)==listVertexIntersectionNew.end()
	 and listVertexIntersectionNew.find(pV2)==listVertexIntersectionNew.end()) {
			listVertexIntersectionNew[pV][0]=new Vertex (P.Vector3());
			listVertexIntersectionNew[pV][1]=new Vertex (P.Vector3());
			Pinter.addPoint(listVertexIntersectionNew[pV][0]);
		    }
		    else {
			if(listVertexIntersectionNew.find(pV)!=listVertexIntersectionNew.end()) {
			    if(Norm((*(*listVertexIntersectionNew.find(pV)).second[0]).Vector3()
	       -P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[0]);
			    }
			    else if(Norm((*(*listVertexIntersectionNew.find(pV)).second[1]).Vector3()
		    -P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[1]);
			    }
			    else {
				listVertexIntersectionNew[pV][1]=new Vertex (P.Vector3());
				Pinter.addPoint(listVertexIntersectionNew[pV][1]);
			    }
			}
			else {
			    if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[0]).Vector3()
	       -P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[0]);
			    }
			    else if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[1]).Vector3()
		    -P.Vector3())<1e-6) {
				Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[1]);
			    }
			    else {
				listVertexIntersectionNew[pV2][1]=new Vertex (P.Vector3());
				Pinter.addPoint(listVertexIntersectionNew[pV2][1]);
			    }
			}
			
		    }
		   // Pinter.addPoint(listVertexIntersectionNew[listVertexIntersectionNew.size()-1]);
		}
	    }
	}
    }
}

void SurfaceMeshGenerator::Internals::
__CalculPoint(const size_t& objectNumber,const size_t& numobject,
	      std::list<Triangle*>::iterator & currentTriangle,
	      std::list<Triangle*>::iterator & currentTriangle1,
	      IntersectionPoints& Pinter) {

    size_t num1=objectNumber,num0=numobject;
    
    TinyVector<3,const Vertex * > V012;
    const Triangle& T0=*(*currentTriangle1);
    V012[0] = &T0(0);
    V012[1] = &T0(1);
    V012[2] = &T0(2);
    TinyVector<3,const Vertex* > Vo012;
    Triangle& To0=*(*currentTriangle);
    Vo012[0] = &To0(0);
    Vo012[1] = &To0(1);
    Vo012[2] = &To0(2);
    //for each edge of the triangle V0V1V2
    Pinter.numpair[0]=num0;
    Pinter.numpair[1]=num1;

    __DeterminatePoint(0,(V012[0]),(V012[1]),Vo012,Pinter);
    __DeterminatePoint(1,(V012[0]),(V012[2]),Vo012,Pinter);
    __DeterminatePoint(2,(V012[1]),(V012[2]),Vo012,Pinter);

    __DeterminatePoint(3,(Vo012[0]),(Vo012[1]),V012,Pinter);
    __DeterminatePoint(3,(Vo012[0]),(Vo012[2]),V012,Pinter);
    __DeterminatePoint(3,(Vo012[1]),(Vo012[2]),V012,Pinter);

}

void SurfaceMeshGenerator::Internals::
__inout(const size_t& numobject,
	const int & ttn0,
	const Vertex*& V0,
	const Vertex*& V1) {

    size_t& re0=(*edgesRefVertex[numobject])[V0];
    size_t& re1=(*edgesRefVertex[numobject])[V1];

    if(re0+re1==4 and ttn0==1) {
	ffout(0)<<"warning edge ref 2 cut \n";
	ffout(0)<<(*V0).Vector3()[0]<<" "<<(*V0).Vector3()[1]<<" "<<(*V0).Vector3()[2]<<" \n";
	ffout(0)<<(*V1).Vector3()[0]<<" "<<(*V1).Vector3()[1]<<" "<<(*V1).Vector3()[2]<<" \n";
	re0=0;
	re1=0;
    }
    else if(re0+re1==2 and ttn0==0) {
	re0=2;
	re1=2;
    }
}

void SurfaceMeshGenerator::Internals::
__createPointIntersection(const size_t& numobject,const size_t& objectNumber,
			  std::list<Triangle*>::iterator currentTriangle1,
			  std::list<Triangle*>::iterator currentTriangle) {

    
    //ffout(0)<< "createpointintersection "<<numobject<<" "<<objectNumber<<"\n";
    //ffout(0)<<"*************************\n";

    PairTriangleNew pTriangle;
    pTriangle.first=(*currentTriangle1);
    pTriangle.second=(*currentTriangle);

    IntersectionPoints Pinter;
    
    __CalculPoint(objectNumber,numobject,currentTriangle,currentTriangle1,Pinter);

    const TinyVector<3,size_t >& pintercut=Pinter.cutTriangle1;

    if(pintercut[0]+pintercut[1]+pintercut[2]!=0) {
	//ffout(0)<<"le tr est cut\n";
	if(pairTriangleToIntersectionPoints.find(pTriangle)==pairTriangleToIntersectionPoints.end()) {
	    //ffout(0) << "rajout de pTriangle\n";
	    pairTriangleToIntersectionPoints[pTriangle] = Pinter;
	}
    }
    else if(Pinter.size()!=0 and numobject<objectNumber) {
	//ffout(0)<<"rajout2 \n";
	pairTriangleToIntersectionPoints[pTriangle] = Pinter;
    }

    if(pairTriangleToIntersectionPoints.find(pTriangle)!= pairTriangleToIntersectionPoints.end()
       and numobject<objectNumber) {
	TinyVector<3,size_t >& cutTr2= pairTriangleToIntersectionPoints[pTriangle].cutTriangle2;

	for(size_t i=0 ; i<Pinter.size() ; ++i) {
	    real_t epsilon=1e-10;
	    const Triangle& To=(*(*currentTriangle));
	    const Vertex& Vo0 = To(0);
	    const Vertex& Vo1 = To(1);
	    const Vertex& Vo2 = To(2);
            const Vertex& P=*(pairTriangleToIntersectionPoints[pTriangle].listofPoints[i]);
	    
	    real_t Vo01=Norm(Vo1.Vector3()-Vo0.Vector3());
	    real_t Vo12=Norm(Vo2.Vector3()-Vo1.Vector3());
	    real_t Vo02=Norm(Vo2.Vector3()-Vo0.Vector3());
	    real_t norm0=Norm(P.Vector3()-Vo0.Vector3());
	    real_t norm1=Norm(P.Vector3()-Vo1.Vector3());
	    real_t norm2=Norm(P.Vector3()-Vo2.Vector3());
	    //for filter points
	    real_t eps=1e-10;
	    if(/*norm0>eps and norm1>eps and*/ std::abs((norm0+norm1)-Vo01)<epsilon) {
		cutTr2[0]=i+1;
	    }
	    if(/*norm0>eps and norm2>eps and */std::abs((norm0+norm2)-Vo02)<epsilon) {
		cutTr2[1]=i+1;
	    }
	    if(/*norm2>eps and norm1>eps and */std::abs((norm2+norm1)-Vo12)<epsilon) {
		cutTr2[2]=i+1;
	    }
	}
    }
}	


const Vertex& SurfaceMeshGenerator::Internals::
__determinateNumber(const int& p,
		    const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint) {
    if(p<=2)
	return *pointsint[p][0];
    else
	return *pointsint[2][0];
}

void SurfaceMeshGenerator::Internals::
__addTriangle(const Vertex& V0,
	      const Vertex& V1,
	      const Vertex& V2,
	      const Cell* cell) {
    Triangle T(V0,V1,V2);
    T.setMother(cell);
    if(!__isDegenerate(T)) {
	triangleListIntersectionNew.push_back(T);
    }
}

void SurfaceMeshGenerator::Internals::
__determinateCase(const int& ncase,
		  const TriangleCut & K,
		  TinyVector<3,int>& tt,
		  TinyVector<3,int>& pp) {

    const TinyVector<3,TinyVector<2,int> >& tt2=K.edgecut;
    if(ncase==0) {
	tt[0]=tt2[0][0];
	tt[1]=tt2[1][0];
	tt[2]=tt2[2][0];
	pp[0]=0;
	pp[1]=1;
	pp[2]=2;
    }
    else if(ncase==1) {
	tt[0]=tt2[0][0];
	tt[1]=tt2[2][0];
	tt[2]=tt2[1][0];
	pp[0]=0;
	pp[1]=2;
	pp[2]=1;
    }
    else if(ncase==2) {
	tt[0]=tt2[1][0];
	tt[1]=tt2[2][0];
	tt[2]=tt2[0][0];
	pp[0]=1;
	pp[1]=2;
    }
}

void SurfaceMeshGenerator::Internals::
__createCase1(int ncase,
	      const TriangleCut& K,
	      const Cell* cell) {
    const Vertex& V0=K(0);
    const Vertex& V1=K(1);
    const Vertex& V2=K(2);
    
    const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint=K.pointsIntersection;
    const std::map< const Vertex* ,const Vertex* >& pointsin=K.pointsin;
    const size_t& numberin=pointsin.size();
    const Vertex& A=K(ncase);

    TinyVector<3,int> tt;
    TinyVector<3,int> pp;

    __determinateCase(ncase,K,tt,pp);

    if(numberin==0) {
	if(tt[0]==1) {
	    const Vertex& B=__determinateNumber(pp[0],pointsint);
	    if(tt[1]==1) {
		const Vertex& C=__determinateNumber(pp[1],pointsint);
		__addTriangle(A,B,C,cell);
	    }
	else {
	    ffout(0) <<"pbs 10\n"<<std::flush;
	    ffout(0)<<V0.Vector3()<<"\n";
	    ffout(0)<<V1.Vector3()<<"\n";
	    ffout(0)<<V2.Vector3()<<"\n";
	}
    }
    else  {
	if(tt[1]==1) {
	    ffout(0)<<"pbs 11\n"<<std::flush;
	}
	else {
	    ffout(0) <<"pbs 111\n";
	}
    }
  }
  else if(numberin==1) {
      std::map<const Vertex*,const Vertex*>::const_iterator it=pointsin.begin();
      const Vertex&  D=*((*it).second);
      if(tt[0]==1) {
	  const Vertex& B=__determinateNumber(pp[0],pointsint);
	  if(tt[1]==1) {
	      const Vertex& C=__determinateNumber(pp[1],pointsint);
	      __addTriangle(A,B,D,cell);
	      __addTriangle(A,D,C,cell);
	  }
	  else {
	      ffout(0)<<"-------- warning trou in 0\n"<<std::flush;
	      ffout(0)<<V0.Vector3()<<"\n";
	      ffout(0)<<V1.Vector3()<<"\n";
	      ffout(0)<<V2.Vector3()<<"\n";
	      __addTriangle(A,B,D,cell);
	  }
      }
      else if(tt[1]==1) {
	  ffout(0)<<"-------- warning trou in\n"<<std::flush;
	  const Vertex& B=__determinateNumber(pp[1],pointsint);
	  __addTriangle(A,B,D,cell);

      }
      else {
	  ffout(0) <<"pbs 1\n"<<std::flush;
      }
  }
  else {
#warning is it true?
    //a faire si plus d' 1 point d'intersection pas dans le triangle
    ffout(0) << numberin<<" be careful 1\n"<<std::flush;
      //POUR STEPH :  peut generer des tr plats
    //  ffout(0)<<V0.Vector3()<<"\n";
      //ffout(0)<<V1.Vector3()<<"\n";
      //ffout(0)<<V2.Vector3()<<"\n";
      TinyVector<10,const Vertex*> P,Ptemp;
      size_t i=0;
      for(std::map<const Vertex*,const Vertex*>::const_iterator it=pointsin.begin();
	  it!=pointsin.end() ; ++it) {
	  P[i+1]=(*it).second;
	  ++i;
      }
      if(tt[0]==1) {
	  const Vertex& B=__determinateNumber(pp[0],pointsint);
	  P[0]=&B;
	  if(tt[1]==1) {
	      const Vertex& C=__determinateNumber(pp[1],pointsint);
	      size_t size=numberin+1;
	      for(size_t boucle=0 ; boucle<numberin-1 ; ++boucle) {
		  size_t num=1;
		  real_t norm=Norm((*P[0]).Vector3()-(*P[1]).Vector3());
		  for(size_t i=2 ; i<size ; ++i) {
		      real_t normtemp=Norm((*P[0]).Vector3()-(*P[i]).Vector3());
		      if(normtemp<=norm) {
			  norm=normtemp;
			  Ptemp[i-1]=P[num];
			  num=i;
		      }
		      else {
			  Ptemp[i-1]=P[i];
		      }
		  }
		  __addTriangle(A,*P[0],*P[num],cell);
		  Ptemp[0]=P[num];
		  P=Ptemp;
		  --size;
		 // ffout(0)<<"size = "<<size<<"\n";
	      }
	      __addTriangle(A,*P[0],*P[1],cell);
	      __addTriangle(A,*P[1],C,cell);
	    /*  if(tt[2]==1) {
		  const Vertex& D=__determinateNumber(pp[2],pointsint);
		  for(size_t i=0 ; i<numberin ; ++i) {
		      P[i+1]=(pointsin[i]);
		  }
		  P[0]=&B;
		  size=numberin+1;
		  for(size_t boucle=0 ; boucle<numberin-1 ; ++boucle) {
		      size_t num=1;
		      real_t norm=Norm((*P[0]).Vector3()-(*P[1]).Vector3());
		      for(size_t i=2 ; i<size ; ++i) {
			  real_t normtemp=Norm((*P[0]).Vector3()-(*P[i]).Vector3());
			  if(normtemp<=norm) {
			      norm=normtemp;
			      Ptemp[i-1]=P[num];
			      num=i;
			  }
			  else {
			      Ptemp[i-1]=P[i];
			  }
		      }
		      __addTriangle(D,*P[0],*P[num],cell);
		      Ptemp[0]=P[num];
		      P=Ptemp;
		      --size;
		      // ffout(0)<<"size = "<<size<<"\n";
		  }
		  __addTriangle(D,*P[0],*P[1],cell);
		//  __addTriangle(D,*P[1],C,cell);
	      }*/
	  }
	  else {
	      ffout(0)<<"une seule arete cut pbs\n";
	  }
      }
      else {
	  ffout(0)<<"une seule arete cut pbs2\n";
      }

  }
}

void SurfaceMeshGenerator::Internals::
__createCase2(int ncase,
	      const TriangleCut& K,
	      const Cell* cell) {
   
  int ttn0,ttn1;
  int p0,p1;
  const Vertex& V0=K(0);
  const Vertex& V1=K(1);
  const Vertex& V2=K(2);

  const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint=K.pointsIntersection;
  const std::map<const Vertex* ,const Vertex*>& pointsin=K.pointsin;
  const TinyVector<3,TinyVector<2,int> >&  tt2=K.edgecut;
  const int& numberin=pointsin.size();

  size_t ncase0=0,ncase1=1;
  
  if(ncase==0) {
      ttn0=tt2[1][0];
      ttn1=tt2[2][0];
      p0=1;
      p1=2;
  }
  else if(ncase==1) {
    ttn0=tt2[0][0];
    ttn1=tt2[2][0];
    p0=0;
    p1=2;
    ncase0=0;
    ncase1=2;
  }
  else if(ncase==2) {
    ttn0=tt2[0][0];
    ttn1=tt2[1][0];
    p0=0;
    p1=1;
    ncase0=1;
    ncase1=2;
  }

  const Vertex& A=K(ncase0);
  const Vertex& B=K(ncase1);
  if(numberin==0) {
      if(ttn0==1) {
	  const Vertex& C=__determinateNumber(p0,pointsint);
	  if(ttn1==1) {
	      const Vertex& D=__determinateNumber(p1,pointsint);
	      __addTriangle(A,B,C,cell);
	      __addTriangle(C,B,D,cell);
	  }
	  else {
	     // ffout(0) <<"pbs 20\n";
	      __addTriangle(A,B,C,cell);
	  }
      }
      else {
	  if(ttn1==1) {
	     // ffout(0) <<"pbs 210\n";
	      const Vertex& C=__determinateNumber(p1,pointsint);
	      __addTriangle(A,B,C,cell);

	  }
	  else {
	      ffout(0) <<"pbs 21\n"<<std::flush;
	      ffout(0)<<V0.Vector3()<<"\n";
	      ffout(0)<<V1.Vector3()<<"\n";
	      ffout(0)<<V2.Vector3()<<"\n";
	  }
      }
  }
  else if(numberin==1 /*or numberin==2*/) {
      std::map<const Vertex*,const Vertex*>::const_iterator it=pointsin.begin();
      const Vertex& E=*((*it).second);

      if(ttn0==1) {
	  const Vertex& C=__determinateNumber(p0,pointsint);
	  if(ttn1==1) {
	      const Vertex& D=__determinateNumber(p1,pointsint);
	      __addTriangle(A,C,E,cell);
	      __addTriangle(A,E,B,cell);
	      __addTriangle(B,E,D,cell);
	  }
	  else {
	      __addTriangle(A,B,E,cell);
	      __addTriangle(C,E,B,cell);
	  }
      }
      else {
	  if(ttn1==1) {
	      const Vertex& D=__determinateNumber(p1,pointsint);
	      __addTriangle(D,E,B,cell);
	      __addTriangle(A,B,E,cell);
	  }
	  else {
	      __addTriangle(A,B,E,cell);
	  }
      }
  }
  else if(numberin>=2) {
      //POUR STEPH :  peut generer des tr plats
      ffout(0) << numberin <<"be careful 2\n"<<std::flush;
 //     ffout(0)<<V0.Vector3()<<"\n";
   //   ffout(0)<<V1.Vector3()<<"\n";
     // ffout(0)<<V2.Vector3()<<"\n";
      TinyVector<10,const Vertex*> P,Ptemp;
      size_t i=0;
      for(std::map<const Vertex*,const Vertex*>::const_iterator it=pointsin.begin();
	  it!=pointsin.end() ; ++it) {
	  P[i+1]=(*it).second;
	  ++i;
      }
      if(ttn0==1) {
	  const Vertex& C=__determinateNumber(p0,pointsint);
	  __addTriangle(A,B,C,cell);
	  P[0]=&C;
	  if(ttn1==1) {
	      const Vertex& D=__determinateNumber(p1,pointsint);
	      size_t size=numberin+1;
	      for(size_t boucle=0 ; boucle<numberin-1 ; ++boucle) {
		  size_t num=1;
		  real_t norm=Norm((*P[0]).Vector3()-(*P[1]).Vector3());
		  for(size_t i=2 ; i<size ; ++i) {
		      real_t normtemp=Norm((*P[0]).Vector3()-(*P[i]).Vector3());
		      if(normtemp<=norm) {
			  norm=normtemp;
			  Ptemp[i-1]=P[num];
			  num=i;
		      }
		      else {
			  Ptemp[i-1]=P[i];
		      }
		  }
		  __addTriangle(B,*P[0],*P[num],cell);
		  Ptemp[0]=P[num];
		  P=Ptemp;
		  --size;
		  // ffout(0)<<"size = "<<size<<"\n";
	      }
	      __addTriangle(B,*P[0],*P[1],cell);
	      __addTriangle(B,*P[1],D,cell);
	      //__addTriangle(A,B,D,cell);
	  }
	  else {
	      ffout(0)<<"une seule arete cut pbs\n";
	  }
      }
      else {
	  ffout(0)<<"une seule arete cut pbs2\n";
      }
  }
}

void SurfaceMeshGenerator::Internals::
__createLocalListIntersection(const size_t& objectNumber,
			      const Triangle*& currentTriangle,
			      TriangleCut & K,
			      const Cell* cell) {

    TinyVector<3,TinyVector<2,int> >& tt=K.edgecut;
    TinyVector<3,TinyVector<2,const Vertex*> > & pointsIntersection=K.pointsIntersection;
    std::map<const Vertex* ,const Vertex*>& pointsin=K.pointsin;

    int numberin=pointsin.size();
    const size_t& numobject=K.numobject;

    ListOfHexaToTriangle::iterator hexait=listOfHexaToTriangle.begin();
    MapCellTriangle hexaToTriangle1;
    if(numobject!=0)
	hexaToTriangle1=*(*hexait);
    else {
	++hexait;
	hexaToTriangle1=*(*hexait);
    }
	
    MapCellTriangle::iterator it1=hexaToTriangle1.find(cell);
    if(it1!=hexaToTriangle1.end()) {
    std::list<Triangle*> listTriangle1=(*it1).second;
	for(std::list<Triangle*>::iterator jt0=listTriangle1.begin() ;
     jt0!=listTriangle1.end() ; ++jt0) {
 
	    PairTriangleNew pT;
	    if(numobject<objectNumber) {
		pT.first=(currentTriangle);
		pT.second=(*jt0);
	    }
	    else {
		pT.second=(currentTriangle);
		pT.first=(*jt0);
	    }
	    size_t temp=0;
	    
	    if(pairTriangleToIntersectionPoints.find(pT)!=pairTriangleToIntersectionPoints.end()) {
		TinyVector<3,size_t > cc;
		if(numobject<objectNumber) {
		    cc=(pairTriangleToIntersectionPoints[pT]).cutTriangle1;
		}
		else {
		    cc=(pairTriangleToIntersectionPoints[pT]).cutTriangle2;
		}
		//detection tr plat
		size_t isDegenerate=0;
		if(__isDegenerate(*(*jt0))) {
		   // ffout(0)<<"degenerate triangle\n";
		    isDegenerate=1;
		}
		if(pairTriangleToIntersectionPoints[pT].size()==2 and isDegenerate==0) {
		    const Vertex*& V0=pairTriangleToIntersectionPoints[pT].listofPoints[0];
		    const Vertex*& V1=pairTriangleToIntersectionPoints[pT].listofPoints[1];
		    if((V0==&(*(*jt0))(0) or V0==&(*(*jt0))(1) or V0==&(*(*jt0))(2))
	 and (V1==&(*(*jt0))(0) or V1==&(*(*jt0))(1) or V1==&(*(*jt0))(2))) {
			//ffout(0)<<"inter confondu avec arete\n";
			isDegenerate=1;
		    }
		}
		if(pairTriangleToIntersectionPoints[pT].size()>=2 and isDegenerate==0) {
		    for(size_t b=0; b<pairTriangleToIntersectionPoints[pT].size() ; ++b) {
			const Vertex*& V=pairTriangleToIntersectionPoints[pT].listofPoints[b];
			if(!(V==&(*(*jt0))(0) or V==&(*(*jt0))(1) or V==&(*(*jt0))(2)) or b==0) { 
			if(vertexInTriangles.find(V)==vertexInTriangles.end()) {
			    TinyVector<2,const Triangle*> TT;
			    TT[0]=*jt0;
			    TT[1]=*jt0;
			    vertexInTriangles[V]=TT;
			}
			else {
			    (*vertexInTriangles.find(V)).second[1]=*jt0;
			}
			if(triangleWithVertex.find(*jt0)==triangleWithVertex.end()) {
			    TinyVector<2,const Vertex*> VV;
			    VV[0]=V;
			    VV[1]=V;
			    triangleWithVertex[*jt0]=VV;
			}
			else {
			    (*triangleWithVertex.find(*jt0)).second[1]=V;
			}
			}
		    }
		}
		if(cc[0]!=0) {
		    temp+=1;
		    if(tt[0][0]==0) {
			tt[0][0]=1;
			pointsIntersection[0][0]=
			(pairTriangleToIntersectionPoints[pT].listofPoints[cc[0]-1]);
		    }
		    else {
			tt[0][1]=1;
			pointsIntersection[0][1]=
			    (pairTriangleToIntersectionPoints[pT].listofPoints[cc[0]-1]);
		    }
		}
		if(cc[1]!=0) {
		    temp+=1;
		    if(tt[1][0]==0) {
			tt[1][0]=1;
			pointsIntersection[1][0]=
			    (pairTriangleToIntersectionPoints[pT].listofPoints[cc[1]-1]);
		    }
		    else{
			tt[1][1]=1;
			pointsIntersection[1][1]=
			    (pairTriangleToIntersectionPoints[pT].listofPoints[cc[1]-1]);
		    }
		    
		}
		if(cc[2]!=0) {
		    temp+=1;
		    if(tt[2][0]==0) {
			tt[2][0]=1;
			pointsIntersection[2][0]=
			    (pairTriangleToIntersectionPoints[pT].listofPoints[cc[2]-1]);
		    }
		    else{
			tt[2][1]=1;
			pointsIntersection[2][1]=
			    (pairTriangleToIntersectionPoints[pT].listofPoints[cc[2]-1]);
		    }
		    
		}
		if(temp<pairTriangleToIntersectionPoints[pT].size()) {
		    numberin+=1;
		    size_t r=0;
		    size_t sum=cc[0]+cc[1]+cc[2];
		    if(sum>3)
			ffout(0)<<"sum "<<sum<<"\n"<<std::flush;
		    if(sum==0) {
			r=0;
			for(size_t i=1 ; i<pairTriangleToIntersectionPoints[pT].size() ;++i)
			    pointsin[(pairTriangleToIntersectionPoints[pT].listofPoints[i])]=
				(pairTriangleToIntersectionPoints[pT].listofPoints[i]);
		    }
		    else if(sum==2 or sum==5)
			r=0;
		    else if(sum==4 or sum==1)
			r=1;
		    else if(sum==3)
			r=2;
		    else {
			ffout(0)<<"pbs sum = "<<sum<<" size "<<
			pairTriangleToIntersectionPoints[pT].size()<<" \n";
			ffout(0)<<K(0)<<"\n";
			ffout(0)<<K(1)<<"\n";
			ffout(0)<<K(2)<<"\n";
			ffout(0)<<cc[0]<<" "<<cc[1]<<" "<<cc[2]<<"\n";
		    }
		    if(pointsin.find(pairTriangleToIntersectionPoints[pT].listofPoints[r])
	 ==pointsin.end())
			pointsin[(pairTriangleToIntersectionPoints[pT].listofPoints[r])]
			    =(pairTriangleToIntersectionPoints[pT].listofPoints[r]);
		}
	    }
	    //ffout(0)<<cc[0]<<" "<<cc[1]<<" "<<cc[2]<<"\n";
     //ffout(0)<<((listVertexIntersectionPerPair[objectp])[pT]).size()<<"\n";;
	    else {
	   // ffout(0) <<"pasintersecte\n";
	    }
	}
    }
}

TinyVector<3,TinyVector<2,int> > SurfaceMeshGenerator::Internals::
__determinateEdgeCut(const size_t& numobject,
		     const size_t & objectNumber,
		     const Triangle*& currentTriangle,
		     const Cell* cell){
    
    TinyVector<3,TinyVector<2,int> > tt;
    tt=0;

    ListOfHexaToTriangle::iterator hexait=listOfHexaToTriangle.begin();
    MapCellTriangle hexaToTriangle1;
    if(numobject!=0)
	hexaToTriangle1=*(*hexait);
    else {
	++hexait;
	hexaToTriangle1=*(*hexait);
    }
    
    MapCellTriangle::iterator it1=hexaToTriangle1.find(cell);
    
    if(it1!=hexaToTriangle1.end()) {
	std::list<Triangle*> listTriangle1=(*it1).second;
	for(std::list<Triangle*>::iterator jt0=listTriangle1.begin() ;
     jt0!=listTriangle1.end() ; ++jt0) {

	    PairTriangleNew pT;
	    if(numobject<objectNumber) {
		pT.first=(currentTriangle);
		pT.second=(*jt0);
	    }
	    else {
		pT.second=(currentTriangle);
		pT.first=(*jt0);
	    }

	    if(pairTriangleToIntersectionPoints.find(pT)!=
	pairTriangleToIntersectionPoints.end()) {

		TinyVector<3,size_t >cc;
		if(numobject<objectNumber) {
		    cc=(pairTriangleToIntersectionPoints[pT]).cutTriangle1;
		}
		else {
		    cc=(pairTriangleToIntersectionPoints[pT]).cutTriangle2;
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
    }
    return tt;
}

TinyVector<3,size_t> SurfaceMeshGenerator::Internals::
__putEdgeRef(const size_t& ncase,
	     const Triangle& currentTriangle,
	     TriangleCut& K) {

    const TinyVector<3,TinyVector<2,int> >&  tt=K.edgecut;
    TinyVector<3,size_t>& ii=K.isInTriangle;
    size_t numobject=K.numobject;
    const Vertex* V0=&currentTriangle(0);
    const Vertex* V1=&currentTriangle(1);
    const Vertex* V2=&currentTriangle(2);

    
    if(tt[0][0]+tt[1][0]+tt[2][0]!=0 and ((*edgesRefVertex[numobject])[V0]+
				 (*edgesRefVertex[numobject])[V1]+(*edgesRefVertex[numobject])[V2])==6) {
	ffout(0)<<"************************ ---------tr a pbs\n"<<std::flush;
	ffout(0)<<tt[0]<<" "<<tt[1]<<" "<<tt[2]<<"\n";
	ffout(0)<<*V0<<"\n";
	ffout(0)<<*V1<<"\n";
	ffout(0)<<*V2<<"\n";
    }

    __inout(numobject,tt[0][0],V0,V1);
    __inout(numobject,tt[1][0],V0,V2);
    __inout(numobject,tt[2][0],V1,V2);
    
    if(ncase==0) {
	if(tt[0][0]+tt[1][0]+tt[2][0]==0 and ((*edgesRefVertex[numobject])[V0]+
			      (*edgesRefVertex[numobject])[V1]+(*edgesRefVertex[numobject])[V2])>=4) {
	    (*edgesRefVertex[numobject])[V0]=2;
	    (*edgesRefVertex[numobject])[V1]=2;
	    (*edgesRefVertex[numobject])[V2]=2;
	}	
    }
    else if(ncase==1 or ncase==0) {
	if((*edgesRefVertex[numobject])[V0]==2 )
	    ii[0]=1;
	else
	    ii[0]=0;
	if((*edgesRefVertex[numobject])[V1]==2 )
	    ii[1]=1;
	else
	    ii[1]=0;
	if((*edgesRefVertex[numobject])[V2]==2 )
	    ii[2]=1;
	else
	    ii[2]=0;
    }
   

    return ii;
}

void SurfaceMeshGenerator::Internals::
__createListTriangle(const TriangleCut& K,
		     const Cell* cell){
    const TinyVector<3,TinyVector<2,int> >&  tt=K.edgecut;
    const TinyVector<3,size_t>& ii=K.isInTriangle;
    const Vertex& V0=K(0);
    const Vertex& V1=K(1);
    const Vertex& V2=K(2);
   
   if(((tt[0][0]+tt[1][0]+tt[2][0]==0 and ii[0]+ii[1]+ii[2]==3) /*or ii[0]+ii[1]+ii[2]==3*/)) {
       __addTriangle(V0,V1,V2,cell);
    }
    else if(ii[0]+ii[1]+ii[2]==1) {
	if(ii[0]==1) {
	    __createCase1(0,K,cell);
	}
	if(ii[1]==1) {
	    __createCase1(1,K,cell);
	}
	if(ii[2]==1) {
	    __createCase1(2,K,cell);
	}
    }
    else if(ii[0]+ii[1]+ii[2]==2) {
	if(ii[0]+ii[1]==2) {
	    __createCase2(0,K,cell);
	}
	if(ii[0]+ii[2]==2) {
	    __createCase2(1,K,cell);
	}
	if(ii[1]+ii[2]==2) {
	    __createCase2(2,K,cell);
	}
    }
}

void SurfaceMeshGenerator::Internals::
__createNotIn(const TriangleCut& K,const Cell* cell) {
    size_t place0=0;
    if(K.edgecut[1][0]==1 and K.edgecut[1][1]==1) {
	place0=1;
    }
    else if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
	place0=2;
    }
    const Vertex* Pend=K.pointsIntersection[place0][1];
    TinyVector<10,const Vertex*> P;
    TinyVector<10,const Triangle*> T;
    P[0]=K.pointsIntersection[place0][0];
    if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
	T[0]=(*vertexInTriangles.find(P[0])).second[0];
    }
    else {
	ffout(0)<<"pbs 0 existe pas\n";
    }
    size_t b=0;
    while(P[b]!=Pend and b<9) {
	if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
	    TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
	    if(VV[0]==P[b]) {
		if(Pend!=VV[1])
		    __addTriangle(*Pend,*P[b],*VV[1],cell);
		P[b+1]=VV[1];
	    }
	    else {
		if(Pend!=VV[0])
		    __addTriangle(*Pend,*P[b],*VV[0],cell);
		P[b+1]=VV[0];
	    }
	}
	else
	    ffout(0)<<"pbs 1 existe pas\n";
	TinyVector<2,const Triangle*> T2;
	if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
	    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
	    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	}
	if(T2[0]==T[b]) {
	    if(T2[1]==T[b]) {
		//point edge
	    }
	    else
		T[b+1]=T2[1];
	}
	else {
	    T[b+1]=T2[0];
	}
	++b;
    }
}

void SurfaceMeshGenerator::Internals::
__createNotIn2(const TriangleCut& K,const Cell* cell) {
    size_t place0=0;
    if(K.edgecut[1][0]==1 and K.edgecut[1][1]==1) {
	place0=1;
    }
    else if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
	place0=2;
    }
    //ffout(0)<<"place = "<<place0<<"\n";
    const Vertex* Pend=K.pointsIntersection[place0][1];
    TinyVector<10,const Vertex*> P;
    TinyVector<10,const Triangle*> T;
    P[0]=K.pointsIntersection[place0][0];
    if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
	T[0]=(*vertexInTriangles.find(P[0])).second[0];
    }
    else {
	ffout(0)<<"pbs 0 existe pas\n";
    }
    size_t b=0;
    while(P[b]!=Pend and b<9) {
	//ffout(0)<<"------------------- b "<<b<<"\n";
	if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
	    TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
	    if(VV[0]==P[b]) {
		if(Pend!=VV[1]) {
		    __addTriangle(*Pend,*P[b],*VV[1],cell);
		  //  ffout(0)<<"1 "<<*Pend<<"\n";
		  //  ffout(0)<<*P[b]<<"\n";
		  //  ffout(0)<<*VV[1]<<"\n";
		}
		P[b+1]=VV[1];
	    }
	    else {
		if(Pend!=VV[0]) {
		    __addTriangle(*Pend,*P[b],*VV[0],cell);
		    //ffout(0)<<"2 "<<*Pend<<"\n";
		    //ffout(0)<<*P[b]<<"\n";
		    //ffout(0)<<*VV[0]<<"\n";
		}
		P[b+1]=VV[0];
	    }
	}
	else {
	    ffout(0)<<"pbs 1 existe pas\n";
	}
	TinyVector<2,const Triangle*> T2;
	if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
	    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
	    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	}
	else {
	    ffout(0)<<"points exisste pas \n";
	}
	if(K.edgecut[0][0]==1 and K.edgecut[0][1]==1) {
	    if(P[b+1]==K.pointsIntersection[0][1] or P[b+1]==K.pointsIntersection[0][0]) {
		T2[0]=T[b];
		T2[1]=T[b];
	    }
	}
	else if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
	    if(P[b+1]==K.pointsIntersection[2][1] or P[b+1]==K.pointsIntersection[2][0]) {
		T2[0]=T[b];
		T2[1]=T[b];
	    }
	}
	if(T2[0]==T[b]) {
	    if(T2[1]==T[b]) {
		//point edge
		//ffout(0)<<"here\n";
		if(K.edgecut[0][0]==1 and K.edgecut[0][1]==1) {
		    //ffout(0)<<"here2\n";
		    if(P[b+1]==K.pointsIntersection[0][1]) {
			__addTriangle(*Pend,*P[b+1],*K.pointsIntersection[0][0],cell);
			P[b+1]=K.pointsIntersection[0][0];			
			if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
			    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
			    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
			}
			T[b+1]=T2[0];
		    }
		    else if(P[b+1]==K.pointsIntersection[0][0]){
			__addTriangle(*Pend,*P[b+1],*K.pointsIntersection[0][1],cell);
			P[b+1]=K.pointsIntersection[0][1];
			if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
			    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
			    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
			}
			else {
			    ffout(0)<<"le tr e pas\n";
			}
			T[b+1]=T2[0];
		    }
		    else if(P[b+1]!=Pend) {
			ffout(0)<<"point pas sur edge trou???? \n";
			ffout(0)<<*P[b+1]<<"\n";
			ffout(0)<<*Pend<<"\n";
			P[b+1]=Pend;
		    }
		}
		else if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
		    ffout(0)<<"here3\n";
		    if(P[b+1]==K.pointsIntersection[2][1]) {
			__addTriangle(*Pend,*P[b+1],*K.pointsIntersection[2][0],cell);
			P[b+1]=K.pointsIntersection[2][0];
			if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
			    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
			    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
			}
			T[b+1]=T2[0];
			
		    }
		    else if(P[b+1]==K.pointsIntersection[2][0]){
			__addTriangle(*Pend,*P[b+1],*K.pointsIntersection[2][1],cell);
			P[b+1]=K.pointsIntersection[2][1];
			if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
			    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
			    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
			}
			T[b+1]=T2[0];
		    }
		}
		else
		    ffout(0)<<"pas trouve l'egde et le point\n";
	    }
	    else
		T[b+1]=T2[1];
	}
	else {
	    T[b+1]=T2[0];
	}
	++b;
    }
}

void SurfaceMeshGenerator::Internals::
__createByEdges(const TriangleCut& K,const Cell* cell) {

    size_t in0=0,place0=0,place1=1,place2=2;
    if(K.isInTriangle[1]==1) {
	in0=1;
	place1=2;
	place2=1;
    }
    else if(K.isInTriangle[2]==1) {
	in0=2;
	place0=1;
	place1=2;
	place2=0;
    }
    const Vertex* Pend=K.pointsIntersection[place1][0];
    TinyVector<10,const Vertex*> P;
    TinyVector<10,const Triangle*> T;
    P[0]=K.pointsIntersection[place0][0];
    if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
	T[0]=(*vertexInTriangles.find(P[0])).second[0];
    }
    else {
	ffout(0)<<"pbs 0 existe pas\n";
    }
    size_t b=0;
    while(P[b]!=Pend and b<9) {
	if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
	    TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
	    if(VV[0]==P[b]) {
		if(VV[1]==P[b]) {
		    ffout(0)<<"egal\n";
		    if(K.pointsIntersection[place2][0]==P[b]) {
			P[b+1]=K.pointsIntersection[place2][1];
			__addTriangle(K(in0),*P[b],*P[b+1],cell);
		    }
		    else if(K.pointsIntersection[place2][1]==P[b]){
			P[b+1]=K.pointsIntersection[place2][0];
			__addTriangle(K(in0),*P[b],*P[b+1],cell);
		    }
		    else {
			ffout(0)<<"pbs pbs\n";
			ffout(0)<<*P[b]<<"\n";
                        std::exit(0);
		    }
		}
		else {
		__addTriangle(K(in0),*P[b],*VV[1],cell);
		P[b+1]=VV[1];
		}
	    }
	    else {
		__addTriangle(K(in0),*P[b],*VV[0],cell);
		P[b+1]=VV[0];
	    }
	}
	else
	    ffout(0)<<"pbs 1 existe pas\n";
	TinyVector<2,const Triangle*> T2;
	if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
	    T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
	    T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	}
	else {
	    ffout(0)<<"pbs tr existe pas\n";
	}
	if(T2[0]==T[b] and T2[1]==T[b]) {
	   // ffout(0)<<"here0\n";
	    //point edge
	    if(P[b+1]!=Pend) {
		if(K.pointsIntersection[place2][0]==P[b+1]) {
		    const Vertex* A=K.pointsIntersection[place2][1];
		    __addTriangle(K(in0),*P[b+1],*A,cell);
		    if(vertexInTriangles.find(A)!=vertexInTriangles.end()) {
			T[b+1]=(*vertexInTriangles.find(A)).second[0];
			P[b+1]=A;
		    }
		}
		else {
		    const Vertex* A=K.pointsIntersection[place2][0];
		    __addTriangle(K(in0),*P[b+1],*A,cell);
		    if(vertexInTriangles.find(A)!=vertexInTriangles.end()) {
			T[b+1]=(*vertexInTriangles.find(A)).second[0];
			P[b+1]=A;
		    }
		}
	    }
	}
	else if(T2[0]==T[b]) {
	    T[b+1]=T2[1];
	}
	else {
	    T[b+1]=T2[0];
	}
	++b;
    }
    
}


void SurfaceMeshGenerator::Internals::
__createTrianglesIntersection(const size_t& numobject,
			      const size_t& objectNumber) {

    ffout(0)<<"numero "<<numobject<<" "<<objectNumber<<"\n"<<std::flush;

    ListOfHexaToTriangle::iterator hexait=listOfHexaToTriangle.begin();
    MapCellTriangle hexaToTriangle0;
    if(numobject==0)
	hexaToTriangle0=*(*hexait);
    else {
	++hexait;
	hexaToTriangle0=*(*hexait);
    }
//Initialize edgesRefVertex
    size_t taille=0;
    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i) {
        MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
	if(it0!=hexaToTriangle0.end()) {
            std::list<Triangle*> listTriangle0=(*it0).second;
	    taille +=listTriangle0.size();
	    for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	 jt0!=listTriangle0.end() ; ++jt0) {
		const Triangle& T = *(*jt0);
		
		(*edgesRefVertex[numobject])[&(T(0))]=0;
		(*edgesRefVertex[numobject])[&(T(1))]=0;
		(*edgesRefVertex[numobject])[&(T(2))]=0;
	    }
	}
    }

    ListOfTriangleList::iterator triangleit=listOfTriangleList.begin();
    if(numobject!=0) {
	++triangleit;
    }
    for(size_t size=0 ; size<(*(*triangleit)).size() ; ++size)  {
	const Triangle& T=(*(*triangleit))[size];
	(*edgesRefVertex[numobject])[&T(0)]=2;
	(*edgesRefVertex[numobject])[&T(1)]=2;
	(*edgesRefVertex[numobject])[&T(2)]=2;
    }
    
   size_t nbinters=listVertexIntersectionNew.size();
    ffout(0)<<"size listVertexIntersectionNew "<<nbinters<<"\n"<<std::flush;

    size_t dd_max=4;//4
    ffout(0)<<"size liste intersection "<<taille<<"\n"<<std::flush;
    for(size_t dd=0 ; dd<dd_max ; ++dd) {
	ffout(0)<<"num passage "<<dd<<"\n"<<std::flush;
	for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
	{
            MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
	    if(it0!=hexaToTriangle0.end()) {
	        std::list<Triangle*> listTriangle0=(*it0).second;
		for(std::list<Triangle*>::iterator jt0=listTriangle0.begin()
      ; jt0!=listTriangle0.end() ; ++jt0) {
		    const Triangle* T=(*jt0);
		    const Vertex V0=(*T)(0);
		    const Vertex V1=(*T)(1);
		    const Vertex V2=(*T)(2);
		    TriangleCut K(V0,V1,V2,numobject,objectNumber);

		    K.edgecut =__determinateEdgeCut(numobject,objectNumber,T,*i);
		    K.isInTriangle =__putEdgeRef(0,(*T),K);
		}
	    }
	}
    }	

    size_t err=0,err2=0;
    for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin() ; i!=toTreatHexahedra.end() ; ++i)
    {
        MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
		
	if(it0!=hexaToTriangle0.end()) {
            std::list<Triangle*> listTriangle0=(*it0).second;
	    for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	 jt0!=listTriangle0.end() ; ++jt0) {
		const Triangle* T=(*jt0);
		const Vertex& V0=(*T)(0);
		const Vertex& V1=(*T)(1);
		const Vertex& V2=(*T)(2);
		TriangleCut K(V0,V1,V2,numobject,objectNumber);
		triangleWithVertex.clear();
		vertexInTriangles.clear();

		__createLocalListIntersection(objectNumber,T,K,*i);
		K.isInTriangle =__putEdgeRef(1,*T,K);
		
		if(K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==0 ) {
		    ++err;
		}
		if(K.edgecut[0]+K.edgecut[1]+K.edgecut[2]==0 ) {
		    ++err2;
		}
		/*TinyVector<3> A(1.000000, -1.800000, -0.800000);
		TinyVector<3> B(1.000000 ,-1.800000 ,-1.200000);
		TinyVector<3> C(1.000000 ,-1.600000 ,-1.000000 );
		real_t ee=1e-5;
		if((Norm(V0.Vector3()-A)<=ee or Norm(V1.Vector3()-A)<=ee or Norm(V2.Vector3()-A)<=ee)
     and (Norm(V0.Vector3()-B)<=ee or Norm(V1.Vector3()-B)<=ee or Norm(V2.Vector3()-B)<=ee)
     and (Norm(V0.Vector3()-C)<=ee or Norm(V1.Vector3()-C)<=ee or Norm(V2.Vector3()-C)<=ee)) {
		    ffout(0)<<"*****************\n";
		    ffout(0)<<V0<<"\n";
		    ffout(0)<<V1<<"\n";
		    ffout(0)<<V2<<"\n";
		    ffout(0)<<K.edgecut<<"\n";
		    ffout(0)<<K.isInTriangle<<"\n";
		    ffout(0)<<vertexInTriangles.size()<<"\n";
		    for(std::map<const Vertex*,TinyVector<2,const Triangle*> >::iterator
	  it=vertexInTriangles.begin() ; it!=vertexInTriangles.end() ; ++it) {
			ffout(0)<<*(*it).first<<"\n";
		    }
		}*/
		if(K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==0
     and K.edgecut[0]+K.edgecut[1]+K.edgecut[2]==3 and vertexInTriangles.size()<3){
		    ffout(0)<<"tous les points d'inter ne sont pas dans la liste\n";
		    //ffout(0)<<V0<<"\n";
		    //ffout(0)<<V1<<"\n";
		    //ffout(0)<<V2<<"\n";
		    //ffout(0)<<K.edgecut<<"\n";
		    //ffout(0)<<K.isInTriangle<<"\n";
		    __casePinterNotInList(K,*i);
		    
		}
		if(K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==0
     and K.edgecut[0]+K.edgecut[1]+K.edgecut[2]!=0) {
		    if(vertexInTriangles.size()==3) {
			TinyVector<3,const Vertex*> V;
			size_t num=0;
			for(std::map<const Vertex*,TinyVector<2,const Triangle*> >::iterator
       it=vertexInTriangles.begin() ; it!=vertexInTriangles.end() ; ++it , ++num) {
			    V[num]=(*it).first;
			}
			if(V[0]!=V[1] and V[1]!=V[2] and V[2]!=V[0]) {
			    __addTriangle(*V[0],*V[1],*V[2],*i);
			    ffout(0)<<"on comble le trou\n"<<std::flush;
			    //ffout(0)<<V0<<"\n";
			    //ffout(0)<<V1<<"\n";
			    //ffout(0)<<V2<<"\n";
			}
			else {
			    ffout(0)<<"----- deux inter =\n";
			    ffout(0)<<V[0]<<"\n";
			    ffout(0)<<V[1]<<"\n";
			    ffout(0)<<V[2]<<"\n";
			}
		    }
		    else if(vertexInTriangles.size()>3 and
	      K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==1){
			//one edge cut but twice
			//ffout(0)<<"createNotIn\n";
			//POUR STEPH : createNotIn peut generer des tr plats
			__createNotIn(K,*i);
		    }
		    else if(vertexInTriangles.size()>3 and
	      K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==2){
			//two edge cut but twice
			//ffout(0)<<"createNotIn2\n";
			__createNotIn2(K,*i);
		    }
		    else if(K.edgecut[0]!=0) {
			if(K.pointsIntersection[0][0]==&V0
      or K.pointsIntersection[0][0]==&V1
      or K.pointsIntersection[0][0]==&V2 or vertexInTriangles.size()==1) {
			   // ffout(0)<<"**********normal\n";
			}
			else {
			    if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3
	  and K.edgecut[0][1]+K.edgecut[1][1]+K.edgecut[2][1]==3) {
				if(K.pointsIntersection[0][1]==K.pointsIntersection[0][0]) {
				    K.edgecut[0][0]=0;
				    K.edgecut[0][1]=0;
				}
				if(K.pointsIntersection[1][1]==K.pointsIntersection[1][0]) {
				    K.edgecut[1][0]=0;
				    K.edgecut[1][1]=0;
				}
				if(K.pointsIntersection[2][1]==K.pointsIntersection[2][0]) {
				    K.edgecut[2][0]=0;
				    K.edgecut[2][1]=0;
				}
				if(vertexInTriangles.size()>3 and
	      K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==2){
				    ffout(0)<<"hhhhhhhh\n";
				    __createNotIn2(K,*i);
				}
				else if(vertexInTriangles.size()>3 and
	    K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==1) {
				    ffout(0)<<"case\n";
				    __createNotIn(K,*i);
				}
			    }
			    else if(vertexInTriangles.size()>=3) {
			    ffout(0)<<"triangle cut but outside1\n";
			    ffout(0)<<V0<<"\n";
			    ffout(0)<<V1<<"\n";
			    ffout(0)<<V2<<"\n";
			    ffout(0)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
			    }
			}
		    }
		    else if(K.edgecut[1]!=0) {
			if(K.pointsIntersection[1][0]==&V0
      or K.pointsIntersection[1][0]==&V1
      or K.pointsIntersection[1][0]==&V2 or vertexInTriangles.size()<3) {
			  //  ffout(0)<<"**********normal\n";
			}
			else {
			    ffout(0)<<"triangle cut but outside2\n";
			    ffout(0)<<V0<<"\n";
			    ffout(0)<<V1<<"\n";
			    ffout(0)<<V2<<"\n";
			    ffout(0)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
			}
		    }
		    else if(K.edgecut[2]!=0) {
			if(K.pointsIntersection[2][0]==&V0
      or K.pointsIntersection[2][0]==&V1
      or K.pointsIntersection[2][0]==&V2 or vertexInTriangles.size()<3) {
			    //ffout(0)<<"**********normal\n";
			}
			else {
			    ffout(0)<<"triangle cut but outside3\n";
			    ffout(0)<<V0<<"\n";
			    ffout(0)<<V1<<"\n";
			    ffout(0)<<V2<<"\n";
			    ffout(0)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
			}
		    }
		}
		if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3
     and K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==1) {
		    if(K.pointsIntersection[0][0]!=K.pointsIntersection[1][0]
	 and K.pointsIntersection[1][0]!=K.pointsIntersection[2][0]
	 and K.pointsIntersection[2][0]!=K.pointsIntersection[0][0]) {
			//ffout(0)<<"---------------- 3 edge cut \n";
			//ffout(0)<<V0<<"\n";
			//ffout(0)<<V1<<"\n";
			//ffout(0)<<V2<<"\n";
			//ffout(0)<<"createByEdges\n";
			__createByEdges(K,*i);
		    }
		    else {
			__createListTriangle(K,*i);
		    }
		}
		else if(nbinters!=0) {
		    __createListTriangle(K,*i);
		}
		else {
			//ffout(0)<<"j ajoute le tr car pas d'intersection dans les 2 listes\n";
			__addTriangle(V0,V1,V2,*i);
		}
	    }
	}
    }
    if(err==taille)
	ffout(0)<<"tous les triangles de la liste d'intersection sont dehors\n";
    if(err2==taille)
	ffout(0)<<"aucun triangle de la liste d'intersection n'est coupe\n";


    (*edgesRefVertex[numobject]).clear();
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
	     // meshedHexahedra.insert(&currentCell);
              SurfaceMeshGenerator::Internals::MotherCellList::iterator itcell
	      =cellList.begin();
	      for (SurfaceMeshGenerator::Internals::EdgePairList::iterator t
	    = localTriangleList.begin();
	    t != localTriangleList.end(); ++t) {
		  (*triangleListes[nobject]).push_front(*t);
		  (*cellListObject[nobject]).push_front(*itcell);
		  ++itcell;
	      }
	      hexaTetraAssociation[&currentCell]
	      = std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
	      ReferenceCounting<std::vector<Edge> > >
	      (pT,pAddedEdges);
	  } else {
	      hexaTetraAssociation[&currentCell]
	      = std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
	      ReferenceCounting<std::vector<Edge> > >
	      (pT,pAddedEdges);
	  }
	  localTriangleList.clear();
	  cellList.clear();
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
	       size_t nobjother,size_t n0,size_t n1);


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
  ffout(0)<<"size other ref "<<nobjectToTreat<<"\n";

  (*__internals).verticesListes.resize(nobject);
  (*__internals).triangleListes.resize(nobject);
  (*__internals).localTriangleListesEdges.resize(nobject);
  (*__internals).verticesListesIntersection.resize(nobject);
  (*__internals).edgesRef.resize(nobject);
  (*__internals).cellListObject.resize(nobject);
  (*__internals).edgesRefVertex.resize(nobject);

  for(size_t no=0 ; no<nobject ; ++no) {
      (*__internals).triangleListes[no]= new SurfaceMeshGenerator::Internals::EdgePairList;
      (*__internals).localTriangleListesEdges[no]= new SurfaceMeshGenerator::Internals::EdgePairList;
      (*__internals).verticesListes[no]= new SurfaceMeshGenerator::Internals::VerticesList;
      (*__internals).verticesListesIntersection[no]= new SurfaceMeshGenerator::Internals::VerticesList;
      (*__internals).cellListObject[no]= new SurfaceMeshGenerator::Internals::MotherCellList;

      (*__internals).edgesRef[no]= new std::map<Edge::Pair, size_t> ;
      (*__internals).edgesRefVertex[no] = new std::map<const Vertex*,size_t> ;
  }

  
  /// at least one edge of the hexa has reference 1
  std::set<const Cell*> cuttedHexahedra;

  /// a triangulation has been generated inside the hexahedron
  std::set<const Cell*> meshedHexahedra;

  int num=0;
  if(nobjectToTreat<2) {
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
		  (*__internals).__createSurface(SMesh,Omega,
				   *(scene.object(n).shape()),otherRef,num,
				   cuttedHexahedra,meshedHexahedra);
	      }
	  }
	  plothexa(num,cuttedHexahedra);
	  if(num==0)
	      plothexa(num-1,cuttedHexahedra);
	  num++;
      }
  }

std::set_difference (cuttedHexahedra.begin(), cuttedHexahedra.end(),
		     meshedHexahedra.begin(), meshedHexahedra.end(),
		     inserter((*__internals).toTreatHexahedra, (*__internals).toTreatHexahedra.begin()));

//  ffout(0)<<(*__internals).toTreatHexahedra.size()<<"\n";
//  (*__internals).toTreatHexahedra=meshedHexahedra;
/*  std::set<const Cell*>::iterator iterat=(*__internals).toTreatHexahedra.begin();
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
  }*/
  ffout(0)<<"nb tr objet 0 complet "<<(*(*__internals).triangleListes[0]).size()<<" \n";
    
  size_t nobjother=0;
  for(size_t no=0;no<nobjectToTreat;++no) {
      nobjother+=(*(*__internals).triangleListes[no]).size();
  }
 // ffout(0)<<"nb tr objet1 complet "<<nobjother<<" \n";

  (*__internals).plotini(nobjectToTreat);
  
  ffout(0)<<"calculate listes intersection\n";
  
  //create triangleListesIntersectionEdgesPerHexa for all objects
  (*__internals).__calculateListesIntersection(scene,otherReferences);

  size_t nb=nobjectToTreat;
  if(nb==0)
      nb=1;
  for (size_t numObj = 0; numObj<nb; ++numObj) {
    // Data structure convertion
    {
#warning keep this ?
      size_t n=0;

      ReferenceCounting<Vector<Vertex*> > pVertexList
	= new Vector<Vertex*>((*(*__internals).verticesListes[numObj]).size());
      (*__internals).listOfVertexList.push_back(pVertexList);
      Vector<Vertex*>& vertexList = *pVertexList;

      for (SurfaceMeshGenerator::Internals::VerticesList::iterator
	     i = (*(*__internals).verticesListes[numObj]).begin();
	   i != (*(*__internals).verticesListes[numObj]).end(); ++i, ++n) {
	vertexList[n] = (*i).second;
      }
    }

    {
      size_t n=0;

      ReferenceCounting<Vector<Triangle> > pTriangleList
	= new Vector<Triangle> ((*(*__internals).triangleListes[numObj]).size());
      (*__internals).listOfTriangleList.push_back(pTriangleList);
      Vector<Triangle>& triangleList = *pTriangleList;

      SurfaceMeshGenerator::Internals::MotherCellList::iterator
	  itcell=(*(*__internals).cellListObject[numObj]).begin();
      for (SurfaceMeshGenerator::Internals::EdgePairList::iterator
	     i = (*(*__internals).triangleListes[numObj]).begin();
	   i != (*(*__internals).triangleListes [numObj]).end(); ++i, ++n) {
	SurfaceMeshGenerator::Internals::VerticesList& V = (*(*__internals).verticesListes[numObj]);
	Triangle T(* V[(*i)[0]],
		   * V[(*i)[1]],
		   * V[(*i)[2]], 1);

#warning Store mother cell here
	T.setMother(*itcell);
	triangleList[n] = T;
	++itcell;
      }
    }

    //(*(*__internals).verticesListes[numObj]).clear();
    (*(*__internals).triangleListes[numObj]).clear();

    // Intersection lists
      
  
    {
#warning keep this ?
      size_t n=0;
      ReferenceCounting<Vector<Vertex*> > pVertexListIntersection
	= new Vector<Vertex*> ((*(*__internals).verticesListesIntersection[numObj]).size());
      (*__internals).listOfVertexListIntersection.push_back(pVertexListIntersection);
      Vector<Vertex*>& vertexListIntersection = *pVertexListIntersection;

      //for not have double points
	for (SurfaceMeshGenerator::Internals::VerticesList::iterator
      i = (*(*__internals).verticesListesIntersection[numObj]).begin();
      i != (*(*__internals).verticesListesIntersection[numObj]).end(); ++i, ++n) {
	    if((*(*__internals).verticesListes[numObj]).find((*i).first)
	!=(*(*__internals).verticesListes[numObj]).end()) {
		//ffout(0)<<"point existe deja\n";
		SurfaceMeshGenerator::Internals::VerticesList::iterator
		j=(*(*__internals).verticesListes[numObj]).find((*i).first);
		vertexListIntersection[n] = (*j).second;
	    }
	    else {
		vertexListIntersection[n] = (*i).second;
		(*(*__internals).verticesListes[numObj])[(*i).first]
		     		      =(*i).second;		
	    }
	}
    }
    (*(*__internals).verticesListesIntersection[numObj]).clear();
    {
      size_t n=0;

#warning precompute this:
      size_t size = 0;
      for (SurfaceMeshGenerator::Internals::TriangleListesIntersectionEdgesPerHexa::iterator
	     i = (*__internals).triangleListesIntersectionEdgesPerHexa.begin();
	   i != (*__internals).triangleListesIntersectionEdgesPerHexa.end(); ++i) {
	size += (*(*i).second[numObj]).size();
      }

      ReferenceCounting<Vector<Triangle> > pTriangleListIntersection
	= new Vector<Triangle>(size);
      (*__internals).listOfTriangleListIntersection.push_back(pTriangleListIntersection);
      Vector<Triangle>& triangleListIntersection = *pTriangleListIntersection;

      ReferenceCounting<std::map<const Cell*, std::list<Triangle*> > > pHexaToTriangle
	= new std::map<const Cell*, std::list<Triangle*> >;
      (*__internals).listOfHexaToTriangle.push_back(pHexaToTriangle);
      std::map<const Cell*, std::list<Triangle*> >& hexaToTriangle = *pHexaToTriangle;

      for (SurfaceMeshGenerator::Internals::TriangleListesIntersectionEdgesPerHexa::iterator
	     i = (*__internals).triangleListesIntersectionEdgesPerHexa.begin();
	   i != (*__internals).triangleListesIntersectionEdgesPerHexa.end(); ++i) {
	for (SurfaceMeshGenerator::Internals::EdgePairList::iterator
	       j = (*(*i).second[numObj]).begin();
	     j !=  (*(*i).second[numObj]).end(); ++j) {
	  SurfaceMeshGenerator::Internals::VerticesList& V = (*(*__internals).verticesListes[numObj]);
	    Triangle T(* V[(*j)[0]],
		* V[(*j)[1]],
		* V[(*j)[2]], 1);
	    
	    T.setMother((*i).first);

	    triangleListIntersection[n] = T;

	    hexaToTriangle[(*i).first].push_back(&triangleListIntersection[n]);
	    ++n;
	}
      }
    }

    (*(*__internals).verticesListes[numObj]).clear();
  }
  (*__internals).triangleListesIntersectionEdgesPerHexa.clear();

  (*__internals).plotliste();

  size_t n0=0,n1=0;
  if(nobjectToTreat>1) {
      //for(size_t ncompt=0 ; ncompt<=nobjectToTreat-5; ++ncompt) {
      for(size_t ncompt=0 ; ncompt<=nobjectToTreat-2; ++ncompt) {
	  ffout(0)<<"treat object "<<ncompt+1<<"\n"<<std::flush;
	  //calculate points intersection between object 0 and object 1
	  (*__internals).__calculatePointsIntersection(scene,0,1);
	  //  ffout(0)<<"end calculatePointsIntersection\n";
   //create mesh intersection for the object 0 and 1
	  (*__internals).__createTrianglesIntersection(0,1);
	  ffout(0)<<"nb triangles in intersection 0 "<<(*__internals).triangleListIntersectionNew.size()<<"\n"<<std::flush;
	  (*__internals).__createTrianglesIntersection(1,0);
	  ffout(0)<<"nb triangles in intersection 1 "<<(*__internals).triangleListIntersectionNew.size()<<"\n"<<std::flush;

  //erase triangles from object 0 and 1 and add triangle from intersection of objects 0-1
          SurfaceMeshGenerator::Internals::ListOfTriangleList::iterator
	      it=(*__internals).listOfTriangleListIntersection.begin();
          SurfaceMeshGenerator::Internals::ListOfTriangleList::iterator
	      er=(*__internals).listOfTriangleListIntersection.erase(it);
	  it=(*__internals).listOfTriangleListIntersection.begin();
	  er=(*__internals).listOfTriangleListIntersection.erase(it);

	  size_t sizeinter=(*__internals).triangleListIntersectionNew.size();
	  ReferenceCounting<Vector<Triangle> > pTriangleListIntersection = new Vector<Triangle>(sizeinter);
	  (*__internals).listOfTriangleListIntersection.push_front(pTriangleListIntersection);
	  Vector<Triangle>& triangleListIntersection = *pTriangleListIntersection;

          SurfaceMeshGenerator::Internals::ListOfHexaToTriangle::iterator
	      ithexa=(*__internals).listOfHexaToTriangle.begin();
          SurfaceMeshGenerator::Internals::ListOfHexaToTriangle::iterator
	      erhexa=(*__internals).listOfHexaToTriangle.erase(ithexa);
	  ithexa=(*__internals).listOfHexaToTriangle.begin();
	  erhexa=(*__internals).listOfHexaToTriangle.erase(ithexa);
	  (*__internals).listOfHexaToTriangle.push_front(new std::map<const Cell*, std::list<Triangle*> >);
	  ithexa=(*__internals).listOfHexaToTriangle.begin();

	  for(size_t size=0 ; size<sizeinter ; ++size) {
	      triangleListIntersection[size]=(*__internals).triangleListIntersectionNew[size];
	      (*(*ithexa))[&triangleListIntersection[size].mother()].push_back(&triangleListIntersection[size]);
	  }
	  (*__internals).triangleListIntersectionNew.clear();

	  //copy meshes not intersected of object 0 and 1
	  ReferenceCounting<Vector<Triangle> > triangleListTemp;
	  size_t size=0;
          SurfaceMeshGenerator::Internals::ListOfTriangleList::iterator
	      triangleit=(*__internals).listOfTriangleList.begin();
	  size+=(*(*triangleit)).size();
	  n0=size;
	  ++triangleit;
	  size+=(*(*triangleit)).size();
	  n1=size;
	  triangleListTemp=new Vector<Triangle>(size);
	  triangleit=(*__internals).listOfTriangleList.begin();
	  for(size_t s=0 ; s<(*(*triangleit)).size() ; ++s) {
	      (*triangleListTemp)[s]=(*(*triangleit))[s];
	  }
	  size_t numsize=(*(*triangleit)).size();
	  ++triangleit;
	  for(size_t s=0 ; s<(*(*triangleit)).size() ; ++s) {
	      (*triangleListTemp)[numsize+s]=(*(*triangleit))[s];
	  }

	  it=(*__internals).listOfTriangleList.begin();
	  er=(*__internals).listOfTriangleList.erase(it);
	  it=(*__internals).listOfTriangleList.begin();
	  er=(*__internals).listOfTriangleList.erase(it);
	  (*__internals).listOfTriangleList.push_front(new Vector<Triangle>(size));
	  it=(*__internals).listOfTriangleList.begin();
	  for(size_t s=0 ; s<(*triangleListTemp).size() ; ++s) {
	      (*(*it))[s]=(*triangleListTemp)[s];
	  }
      }
  }
  //end intersection mesh

  //construction of list vertices
  
  SurfaceMeshGenerator::Internals::ListOfTriangleList::const_iterator
      itcell=((*__internals).listOfTriangleList).begin();
  SurfaceMeshGenerator::Internals::ListOfTriangleList::const_iterator
      intertr=((*__internals).listOfTriangleListIntersection).begin();
  if(nobjectToTreat==0){
  for(size_t size=0 ; size< (*(*itcell)).size() ; ++size) {
      const Triangle& T=(*(*itcell))[size];
      if((*__internals).listOfVertexMesh.find(&T(0))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(0)]=(&T(0));
      }
      if((*__internals).listOfVertexMesh.find(&T(1))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(1)]=(&T(1));
      }
      if((*__internals).listOfVertexMesh.find(&T(2))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(2)]=(&T(2));
      }
  }
  }
  for(size_t size=0 ; size< (*(*intertr)).size() ; ++size) {
      const Triangle& T=(*(*intertr))[size];
      if((*__internals).listOfVertexMesh.find(&T(0))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(0)]=(&T(0));
      }
      if((*__internals).listOfVertexMesh.find(&T(1))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(1)]=(&T(1));
      }
      if((*__internals).listOfVertexMesh.find(&T(2))==(*__internals).listOfVertexMesh.end()) {
	  (*__internals).listOfVertexMesh[&T(2)]=(&T(2));
      }
  }
 /* Vector<const Vertex*> listVertexFinal((*__internals).listOfVertexMesh.size());
  Vector<Vertex> listVertexFinal2((*__internals).listOfVertexMesh.size());
  size_t number=0;
  for(std::map<const Vertex*,const Vertex*>::iterator it=(*__internals).listOfVertexMesh.begin() ;
      it!=(*__internals).listOfVertexMesh.end() ; it++) {
      listVertexFinal[number]=(*it).second;
      listVertexFinal2[number]=*((*it).second);
      ++number;
  }*/
   size_t ntr=0;

   //ntr+=listVertexFinal.size();
  ntr+=(*__internals).listOfVertexMesh.size();
  
   s_mesh.setNumberOfVertices(ntr);
   ffout(0)<<"nb tot vertices "<<s_mesh.numberOfVertices()<<"\n"<<std::flush;

   //! copies vertices into the s_mesh.
   int i = 0;
  /* for(size_t v=0 ; v<ntr ; ++v) {
       s_mesh.vertex(i) = *listVertexFinal[v];
       listVertexFinal[v] = &s_mesh.vertex(i);
       i++;
     }*/
   for(std::map<const Vertex*,const Vertex*>::iterator it=(*__internals).listOfVertexMesh.begin() ;
       it!=(*__internals).listOfVertexMesh.end() ; it++) {
       s_mesh.vertex(i) = *((*it).second);
       delete (*it).second;
       (*it).second = &s_mesh.vertex(i);
       i++;
   }

   i = 0;
   size_t ncell=0;
   if(nobjectToTreat==0){
       ncell+=(*(*itcell)).size();
   }
 //  ffout(0)<<"ncell "<<ncell<<" n0 "<<n0<<" n1 "<<n1<<"\n";
    ncell+=(*(*intertr)).size();

    s_mesh.setNumberOfCells(ncell);
    ffout(0)<<"nb tot cells "<<s_mesh.numberOfCells()<<" \n"<<std::flush;

//   SurfaceMeshGenerator::Internals::MotherCellList::iterator motherCell
//     = (*__internals).cellList.begin();

   /* for(size_t size=0 ; size< (*(*itcell)).size() ; ++size) {
	const Triangle& T=(*(*itcell))[size];
	Vertex P=T(0);
	size_t n0=listVertexFinal2.number(P);
	size_t n1=listVertexFinal2.number(T(1));
	size_t n2=listVertexFinal2.number(T(2));
	const Vertex& V0=*listVertexFinal[n0];
	const Vertex& V1=*listVertexFinal[n1];
	const Vertex& V2=*listVertexFinal[n2];
	s_mesh.cell(i) = Triangle(V0,V1,V2);
#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
	s_mesh.cell(i).reference() = 1;
	s_mesh.cell(i).setMother(&T.mother());
	i++;
	//motherCell++;
    }	*/
     if(nobjectToTreat==0){
     SurfaceMeshGenerator::Internals::MotherCellList::iterator motherCell
	      = (*__internals).cellList.begin();
   for(size_t size=0 ; size< (*(*itcell)).size() ; ++size) {
	const Triangle& T=(*(*itcell))[size];
	std::map<const Vertex*,const Vertex*>::iterator
	it0=(*__internals).listOfVertexMesh.find(&T(0));
	const Vertex& V0=*((*it0).second);
        std::map<const Vertex*,const Vertex*>::iterator
	    it1=(*__internals).listOfVertexMesh.find(&T(1));
	const Vertex& V1=*((*it1).second);
        std::map<const Vertex*,const Vertex*>::iterator
	    it2=(*__internals).listOfVertexMesh.find(&T(2));
	const Vertex& V2=*((*it2).second);
	s_mesh.cell(i) = Triangle(V0,V1,V2);
#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
	s_mesh.cell(i).reference() = 1;
	s_mesh.cell(i).setMother(&T.mother());
	i++;
	//motherCell++;
    }
     }
    for(size_t size=0 ; size< (*(*intertr)).size() ; ++size) {
	const Triangle& T=(*(*intertr))[size];
        std::map<const Vertex*,const Vertex*>::iterator
	it0=(*__internals).listOfVertexMesh.find(&T(0));
	const Vertex& V0=*((*it0).second);
        std::map<const Vertex*,const Vertex*>::iterator
        it1=(*__internals).listOfVertexMesh.find(&T(1));
	const Vertex& V1=*((*it1).second);
	std::map<const Vertex*,const Vertex*>::iterator
	it2=(*__internals).listOfVertexMesh.find(&T(2));
	const Vertex& V2=*((*it2).second);
	s_mesh.cell(i) = Triangle(V0,V1,V2);
	
#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
	s_mesh.cell(i).reference() = 1;
	s_mesh.cell(i).setMother(&T.mother());
	i++;
	//motherCell++;
    }
    
    
//   //  plot2(s_mesh, (*__internals).toTreatHexahedra, SMesh);
//   //ffout(0) << "plot medit \n";
   plotmedit(nobject,s_mesh, (*__internals).toTreatHexahedra,cuttedHexahedra,
 	    nobjother,n0,n1);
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
	       size_t nobjother,size_t n0,size_t n1) {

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
  sortie<<8*toTreatHexahedra.size()/*+3*s_mesh.numberOfCells()*/+s_mesh.numberOfVertices()<<" \n";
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

     /*  for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
	    {
	    const Triangle& T = s_mesh.cell(i);
	    sortie<<T(0)[0]<<" "<<T(0)[1]<<" "<<T(0)[2]<<" 0"<<" \n";
	    sortie<<T(1)[0]<<" "<<T(1)[1]<<" "<<T(1)[2]<<" 0"<<" \n";
	    sortie<<T(2)[0]<<" "<<T(2)[1]<<" "<<T(2)[2]<<" 0"<<" \n";
  
	    }*/
  sortie<<" \n";
  sortie<<"Triangles"<<"\n";
  sortie<<s_mesh.numberOfCells()<<"\n";
  ffout(0)<<"fin ecriture vertex\n";
  for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
    {
      const Triangle& T = s_mesh.cell(i);
     // ffout(0)<<s_mesh.vertexNumber(T(0))<<" "<<s_mesh.vertexNumber(T(1))<<" "<<s_mesh.//vertexNumber(T(2))<<"\n";
      sortie<<s_mesh.vertexNumber(T(0))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(1))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(2))+8*toTreatHexahedra.size()+1;
      
     // sortie<<3*i+1+8*toTreatHexahedra.size()<<" "<<3*i+2+8*toTreatHexahedra.size()<<" //"<<3*i+3+8*toTreatHexahedra.size();//<<" "<<1<<"\n";
      if(i<n0)
	  sortie<<" 1"<<"\n";
      else if(i<n1)
	  sortie<<" 2"<<"\n";
     /* else if(i<(nobjother+ninter))
	  sortie<<" 3"<<"\n";
      else if(i<(nobjother+ninter+ninter2))
	  sortie<<" 4"<<"\n";*/
      else
	  sortie<<" 4"<<"\n";
    }
  ffout(0)<<"fin ecriture triangles\n";
  sortie<<" \n";
  sortie<<"Hexahedra"<<"\n";
  sortie<<toTreatHexahedra.size()<<" \n";

  for(size_t i=0;i<toTreatHexahedra.size();i++)
    sortie<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
  sortie<<"End"<<" \n";
  ffout(0)<<"fin ecriture intersection.mesh\n";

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
