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
#include <Not.hpp>

#include <Problem.hpp>

#include <Mesh.hpp>
#include <ConnectivityBuilder.hpp>
#include <Connectivity.hpp>
#include <Cell.hpp>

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
#include <stack>

class SurfaceMeshGenerator::Internals
{
private:
  class IntersectionPoints
  {
  private:
    std::vector<const Vertex* > __listOfPoints;
    TinyVector<3, size_t> __cutTriangle1;
    TinyVector<3, size_t> __cutTriangle2;

  public:

    TinyVector<3, size_t>& cutTriangle1()
    {
      return __cutTriangle1;
    }

    std::vector<const Vertex*>& listOfPoints()
    {
      return __listOfPoints;
    }

    TinyVector<3, size_t>& cutTriangle2()
    {
      return __cutTriangle2;
    }  

    const TinyVector<3, size_t>& cutTriangle1() const
    {
      return __cutTriangle1;
    }

    const TinyVector<3, size_t>& cutTriangle2() const
    {
      return __cutTriangle2;
    }

    inline size_t size() const
    {
      return __listOfPoints.size();
    }

    const Vertex*& operator[](const size_t& i)
    {
      assert(i<__listOfPoints.size());
      return __listOfPoints[i];
    }

    void addPoint(const Vertex*&  V)
    {
      __listOfPoints.push_back( V );
    }
    const IntersectionPoints& operator=(const IntersectionPoints& P)
    {
      __listOfPoints=P.__listOfPoints;
      __cutTriangle1=P.__cutTriangle1;
      __cutTriangle2=P.__cutTriangle2;
      return *this;
    }

    //constructor
    IntersectionPoints()
      : __cutTriangle1(0),
	__cutTriangle2(0)
    {
      ;
    }


    IntersectionPoints(const IntersectionPoints& P)
      : __listOfPoints(P.__listOfPoints),
	__cutTriangle1(P.__cutTriangle1),
	__cutTriangle2(P.__cutTriangle2)

    {
      ;
    }

    //! Destructor.
    ~IntersectionPoints()
    {
      ;
    }
  };

  struct IntersectionTest
  {
    static bool compute(const Cell& C)
    {
      for (size_t i=0; i<C.numberOfVertices(); ++i) {
	if(C(i).reference()==0)
	  return false;
      }
      return true;
    }
  };

  struct UnionTest
  {
    static bool compute(const Cell& C)
    {
      for (size_t i=0; i<C.numberOfVertices(); ++i) {
	if(C(i).reference()==2) {
	  return false;
	}
      }
      return true;
    }
  };

  class TriangleCut;
  class ObjectToTreat;
  friend class SurfaceMeshGenerator;

  typedef std::map<TinyVector<3,real_t>, std::vector<SurfaceMesh*> > VRRefMesh;

  typedef std::list<TinyVector<3,Edge::Pair> > EdgePairList;      
  typedef std::list<const Cell*> MotherCellList;

  typedef std::map<const Cell*, 
		   std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
			     ReferenceCounting<std::vector<Edge> > > > HexaTetraAssociation;

  typedef std::map<TinyVector<3>, Object*> ObjectReferences;

  //! list of cut edges and intersection vertex.
  typedef std::map<Edge::Pair, size_t> EdgesRef;

  //! list of cut edges and intersection vertex.
  typedef std::map<Edge::Pair, Vertex*> VerticesList;

  typedef std::vector<ReferenceCounting<ObjectToTreat > > ListOfObjectToTreat;
  
  typedef std::map<const Cell*, std::list<Triangle*> > MapCellTriangle;
 
  typedef std::pair<const Triangle*,const Triangle*> PairTriangleNew;
  //std::vector<Vertex*> listVertexIntersectionNew;

  typedef std::map<std::pair<const Vertex*,const Vertex*> ,
		   TinyVector<2,const Vertex* > > PIntersection;

  typedef std::map< PairTriangleNew , IntersectionPoints> PairTriangleToIntersectionPoints;

  std::map<const Vertex*, const Vertex*>   listOfVertexMesh;
  std::map<const Triangle*, const Triangle*>   listOfTriangleMeshFront;

  PairTriangleToIntersectionPoints pairTriangleToIntersectionPoints;

  std::vector<ReferenceCounting< std::map<const Vertex*,size_t> > > edgesRefVertex;

  std::map<const Vertex*,TinyVector<2,const Triangle*> > vertexInTriangles;
  std::map<const Triangle*,TinyVector<2,const Vertex*> > triangleWithVertex;

  TinyVector<3> __splitEdge(const Edge& e,
			    const Shape& S);

  void __dataStructureConvertion(ObjectToTreat& O,
				 EdgePairList& triangleListes,
				 VerticesList& verticesListes,
				 MotherCellList& cellListObject);

  void __constructionVerticesList(const ObjectToTreat& O0);

  void __constructionFinalMesh(const ObjectToTreat& O0,
			       SurfaceMeshOfTriangles& s_mesh);

  void __createCutEdges(const Scene& scene,
			std::vector<ReferenceCounting< std::vector<const Edge*> > > & cutEdges,
			ObjectReferences& otherReferences,
			const std::vector<TetrahedronByEdges>::iterator& currentT);

  void __calculatePointsIntersection(const ObjectToTreat& O1,
				     const ObjectToTreat& O2,
				     const std::set<const Cell*>& toTreatHexahedra,
				     PIntersection& listVertexIntersectionNew);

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
			  IntersectionPoints& Pinter,
			  PIntersection& listVertexIntersectionNew);

  void __CalculPoint(std::list<Triangle*>::iterator & currentTriangle,
		     std::list<Triangle*>::iterator & currentTriangle1,
		     IntersectionPoints & Pinter,
		     PIntersection& listVertexIntersectionNew);

  void __createPointIntersection(std::list<Triangle*>::iterator currentTriangle1,
				 std::list<Triangle*>::iterator currentTriangle2,
				 PIntersection& listVertexIntersectionNew);
  
  const Vertex& __determinateNumber(const int& p,
				    const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint);

  void __determinateCase(const int& ncase,
			 const TriangleCut & K,
			 TinyVector<3,int>& tt,
			 TinyVector<3,int>& pp);

  void __addTriangle(const Triangle& T,
		     const Cell* cell,
		     std::vector<Triangle>& triangleListIntersectionNew);

  void __createCase1(int ncase,
		     const TriangleCut& K,
		     const Cell* cell,
		     std::vector<Triangle>& triangleListIntersectionNew);

  void __createCase2(int ncase,
		     const TriangleCut& K,
		     const Cell* cell,
		     std::vector<Triangle>& triangleListIntersectionNew);

  void __createLocalListIntersection(const size_t& objectNumber,
				     const ObjectToTreat& O2,
				     const Triangle*& currentTriangle,
				     TriangleCut & K,
				     const Cell* cell);
  
  TinyVector<3,TinyVector<2,int> > __determinateEdgeCut(const size_t& numobject,
							const ObjectToTreat& O1,
							const ObjectToTreat& O2,
							const Triangle*& currentTriangle,
							const Cell* cell);

  void __putEdgeRef(const Triangle*& currentTriangle,
		    const size_t numobject,
		    const ObjectToTreat& O1,
		    const ObjectToTreat& O2);

  void __putRefByFront(const size_t numobject,
		       const ObjectToTreat& O1,
		       const ObjectToTreat& O2,
		       const SurfaceMeshOfTriangles& surfmesh,
		       const Connectivity<Triangle>& connect,
		       const std::set<const Cell*>& toTreatHexahedra);
  
  void __createListTriangle(const TriangleCut& K,
			    const Cell* cell,
			    std::vector<Triangle>& triangleListIntersectionNew);

  void __createByEdges(const TriangleCut& K,const Cell* cell,
		       std::vector<Triangle>& triangleListIntersectionNew);

  void  __createNotIn(const TriangleCut& K,const Cell* cell,
		      std::vector<Triangle>& triangleListIntersectionNew);

  void  __createNotIn2(const TriangleCut& K,const Cell* cell,
		       std::vector<Triangle>& triangleListIntersectionNew);

  void __3pointsintersection(const TriangleCut& K,const Cell* cell,
			     std::vector<Triangle>& triangleListIntersectionNew);

  template <typename booleanTest>
  void __createTrianglesIntersection(const size_t numobject,
				     const ObjectToTreat& O1,
				     const ObjectToTreat& O2,
				     const std::set<const Cell*>& toTreatHexahedra,
				     std::vector<Triangle>& triangleListIntersectionNew,
				     PIntersection& listVertexIntersectionNew);

  bool __createTriangleSurface(VerticesList& verticesListes,
			       EdgePairList& localTriangleList,
			       EdgesRef& edgesRef,
			       const Shape& S ,
			       std::vector<const Edge*>& cutEdges,
			       const Cell& currentCell,
			       MotherCellList& cellList);

  void __createSurface(Structured3DMesh& SMesh,
		       const Shape& S,
		       EdgePairList& triangleListes,
		       EdgePairList& localTriangleListesEdges,
		       VerticesList& verticesListes,
		       EdgesRef& edgesRef,
		       MotherCellList& cellListObject);

  bool __isDegenerate(const Triangle& T);

  void __casePinterNotInList(const TriangleCut& K,const Cell* cell, std::vector<Triangle>& triangleListIntersectionNew);

  TinyVector<3,const Vertex*> __determinatePinterNotInList(const TriangleCut& K, TinyVector<3,size_t>);

  template <typename booleanTest>
  void __calculateIntersection(ObjectToTreat& O0,
			       const ObjectToTreat& O1,
			       const ObjectToTreat& O2,
			       const std::set<const Cell*>& toTreatHexahedra);

  template <typename booleanTest>
  void __operationBoolean(ObjectToTreat& O0,
			  const ObjectToTreat& O1,
			  const ObjectToTreat& O2);

  void __generateMesh(const Domain& omega, Structured3DMesh& SMesh,
		      const Object& object, const size_t& level,
		      std::stack<ReferenceCounting<ObjectToTreat> >& objectStack);

  ReferenceCounting<Vector<Triangle> >
  __marchingTetrahedra(Structured3DMesh& SMesh,
		       ObjectToTreat& O,
// 		       const Shape& S,
// 		       const size_t& ref,
		       size_t nobject);
    
  /// @todo FUNCTION TO REMOVE
  static void __getIntersectionReferences(const Intersection& I,
					  std::map<TinyVector<3>, Object*>& otherReferences);

  void plotini(size_t nobjectToTreat);

public:
  Internals()
  {
    ;
  }
};

class SurfaceMeshGenerator::Internals::ObjectToTreat
{
private:
  ReferenceCounting<Shape> __shape;

public :
  void setShape(const ReferenceCounting<Shape> s)
  {
    __shape = s;
  }

  const ReferenceCounting<Shape>& shape() const
  {
    assert(__shape != 0);
    return __shape;
  }

  ReferenceCounting<Shape>& shape()
  {
    assert(__shape != 0);
    return __shape;
  }

  bool inside(const Vertex& V) const
  {
    return (*__shape).inside(V);
  }

  ReferenceCounting<Vector<Triangle> > trianglelist;
  ReferenceCounting<Vector<Vertex*> > verticeslist;
  ReferenceCounting< MapCellTriangle > hexalist;
  
  const ObjectToTreat& operator=(const ObjectToTreat& O)
  {
    __shape = O.__shape;
    trianglelist = O.trianglelist;
    verticeslist = O.verticeslist;
    hexalist = O.hexalist;

    return *this;
  }

  //constructor
  ObjectToTreat()
  {
    ;
  }

  ObjectToTreat(const ObjectToTreat& O)
    : __shape(O.__shape),
      trianglelist(O.trianglelist),
      verticeslist(O.verticeslist),
      hexalist(O.hexalist)
  {
    ;
  }

  ~ObjectToTreat()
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
  TriangleCut()
  {
    ;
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
      : Triangle(v0,v1,v2)
  {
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
    for (size_t l=0; l<bp.nbPOVRef(); ++l) {
      vrRefList[bp.POVRef(l)]++;
    }
    break;
  }
  case (Boundary::structured3DMesh): {
    const BoundaryStructured3DMesh& bs
      = dynamic_cast<const BoundaryStructured3DMesh&>(B);
    for (size_t l=0; l<6; ++l) {
      faces[l] = faces[l] || bs.structMesh(l);
    }
    break;
  }
  case (Boundary::surfaceMesh): {
    //! Nothing to do.
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }
}

TinyVector<3, real_t>
SurfaceMeshGenerator::Internals::
__splitEdge(const Edge& e,
	    const Shape& S)
{
  int in = -1;		// number of the vertex inside
  int out = -1;		// same thing for outside

  for (int j=0; j<2; j++) {
    if (e(j).reference() != 1) {
      out = j;
    } else {
      in = j;
    }
  }

  assert((in != -1)&&(out != -1));

  TinyVector<3> vi = e(in);
  TinyVector<3> vo = e(out);
  TinyVector<3> vs = 0.5*(vi+vo);

  for (int l = 0; l<20; l++) { // 3% error after 5 iterations.
    if(S.inside(vs)) {
      vi = vs;
      vs = 0.5*(vo+vi);
    } else {
      vo = vs;
      vs = 0.5*(vo+vi);
    }
  }

  return vs;
}

template <typename booleanTest>
void SurfaceMeshGenerator::Internals::
__operationBoolean(ObjectToTreat& O0,
		   const ObjectToTreat& O1,
		   const ObjectToTreat& O2)
{
  std::set<const Cell*> hexaList1;
  std::set<const Cell*> hexaList2;

  for (MapCellTriangle::const_iterator i=(*O1.hexalist).begin(); i!= (*O1.hexalist).end(); ++i) {
    hexaList1.insert((*i).first);
  }
  for (MapCellTriangle::const_iterator i=(*O2.hexalist).begin(); i!= (*O2.hexalist).end(); ++i) {
    hexaList2.insert((*i).first);
  }

  std::set<const Cell*> toTreatHexahedra;

  std::set_intersection (hexaList1.begin(), hexaList1.end(),
			 hexaList2.begin(), hexaList2.end(),
			 inserter(toTreatHexahedra, toTreatHexahedra.begin()));

  ffout(4)<<"nb hexa to treat "<<toTreatHexahedra.size()<<"\n";
  
  __calculateIntersection<booleanTest>(O0,O1,O2, toTreatHexahedra);
}

template <typename booleanTest>
void SurfaceMeshGenerator::Internals::
__calculateIntersection(ObjectToTreat& O0,
			const ObjectToTreat& O1,
			const ObjectToTreat& O2,
			const std::set<const Cell*>& toTreatHexahedra)
{
  PIntersection listVertexIntersectionNew;
  std::vector<Triangle> triangleListIntersectionNew;

  __calculatePointsIntersection(O1, O2, toTreatHexahedra, listVertexIntersectionNew);

  //create mesh intersection for the object 0 and 1
  __createTrianglesIntersection<booleanTest>(0, O1, O2, toTreatHexahedra,
					     triangleListIntersectionNew, listVertexIntersectionNew);
  ffout(4)<<"nb triangles in intersection 0 "<<triangleListIntersectionNew.size()<<"\n"<<std::flush;
  __createTrianglesIntersection<booleanTest>(1, O2, O1, toTreatHexahedra,
					     triangleListIntersectionNew, listVertexIntersectionNew);
  ffout(4)<<"nb triangles in intersection 1 "<<triangleListIntersectionNew.size()<<"\n"<<std::flush;

  pairTriangleToIntersectionPoints.clear();
  
  //triangle from intersection of objects 0-1 in O0
  size_t sizeinter=triangleListIntersectionNew.size();
  
  O0.trianglelist = new Vector<Triangle> (sizeinter);
  O0.hexalist = new std::map<const Cell*, std::list<Triangle*> >;
  for(size_t size=0 ; size<sizeinter ; ++size) {
    (*O0.trianglelist)[size]=triangleListIntersectionNew[size];
    (*O0.hexalist)[&(*O0.trianglelist)[size].mother()].push_back(&(*O0.trianglelist)[size]);
  }
  triangleListIntersectionNew.clear();
  listVertexIntersectionNew.clear();
}

void SurfaceMeshGenerator::Internals::
__createCutEdges(const Scene& scene,
		 std::vector<ReferenceCounting< std::vector<const Edge*> > > & cutEdges,
		 ObjectReferences& otherReferences,
		 const std::vector<TetrahedronByEdges>::iterator& currentT)
{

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
	  if (e(0).reference() != e(1).reference()) {
	    (*cutEdges[num]).push_back(&e);
	  }
	}
      }
      num++;
    }
  }
}

void SurfaceMeshGenerator::Internals::__constructionVerticesList(const ObjectToTreat& O0) {

  const Vector<Triangle>& triangleList=(*O0.trianglelist);

  for(size_t size=0 ; size< triangleList.size() ; ++size) {
    const Triangle& T=triangleList[size];
    if (listOfVertexMesh.find(&T(0))==listOfVertexMesh.end()) {
      listOfVertexMesh[&T(0)] = new Vertex(T(0));;
    }
    if (listOfVertexMesh.find(&T(1))==listOfVertexMesh.end()) {
      listOfVertexMesh[&T(1)] = new Vertex(T(1));;
    }
    if (listOfVertexMesh.find(&T(2))==listOfVertexMesh.end()) {
      listOfVertexMesh[&T(2)] = new Vertex(T(2));;
    }
  }
}

void SurfaceMeshGenerator::Internals::__constructionFinalMesh(const ObjectToTreat& O0,
							      SurfaceMeshOfTriangles& s_mesh) {

  __constructionVerticesList(O0);

  size_t ntr=0;
  
  ntr+=listOfVertexMesh.size();
  
  s_mesh.setNumberOfVertices(ntr);
  ffout(4)<<"nb tot vertices "<<s_mesh.numberOfVertices()<<"\n"<<std::flush;
  
  //! copies vertices into the s_mesh.
  int i = 0;
  /* for(size_t v=0 ; v<ntr ; ++v) {
     s_mesh.vertex(i) = *listVertexFinal[v];
     listVertexFinal[v] = &s_mesh.vertex(i);
     i++;
     }*/

  std::set<const Vertex*> newVertices;
  std::set<const Vertex*> oldVertices;

  for(std::map<const Vertex*, const Vertex*>::iterator it=listOfVertexMesh.begin() ;
      it!=listOfVertexMesh.end() ; it++) {
    s_mesh.vertex(i) = *((*it).second);

    delete ((*it).second);
    ((*it).second) = &s_mesh.vertex(i);
    i++;
  }

  const Vector<Triangle>& triangleList=(*O0.trianglelist);
  i = 0;
  size_t ncell=0;
  //if(nobjectToTreat==0){
  ncell+=triangleList.size();
  //}
  //  ffout(4)<<"ncell "<<ncell<<" n0 "<<n0<<" n1 "<<n1<<"\n";
  
  s_mesh.setNumberOfCells(ncell);
  ffout(4)<<"nb tot cells "<<s_mesh.numberOfCells()<<" \n"<<std::flush;
  
  for(size_t size=0 ; size< triangleList.size() ; ++size) {
    const Triangle& T=triangleList[size];
    std::map<const Vertex*, const Vertex*>::iterator
      it0=listOfVertexMesh.find(&T(0));
    const Vertex& V0=*((*it0).second);
    std::map<const Vertex*, const Vertex*>::iterator
      it1=listOfVertexMesh.find(&T(1));
    const Vertex& V1=*((*it1).second);
    std::map<const Vertex*, const Vertex*>::iterator
      it2=listOfVertexMesh.find(&T(2));
    const Vertex& V2=*((*it2).second);
    s_mesh.cell(i) = Triangle(V0,V1,V2, T.reference());
#warning SHOULD USE BC NUMBER (ie OBJECT NUMBER IN SCENE INSTEAD)
    //    s_mesh.cell(i).reference() = 1;
    s_mesh.cell(i).setMother(&T.mother());
    listOfTriangleMeshFront[&s_mesh.cell(i)]=&T;
    i++;
    
  }
  // }
//listOfVertexMesh.clear();
}

void SurfaceMeshGenerator::Internals::__dataStructureConvertion(ObjectToTreat& O,
								EdgePairList& triangleListes,
								VerticesList& verticesListes,
								MotherCellList& cellListObject)
{
  //for (size_t numObj = 0; numObj<nb; ++numObj) {
  // Data structure convertion
  {
#warning keep this ?
    size_t n=0;
    O.verticeslist
      = new Vector<Vertex*>(verticesListes.size());
    Vector<Vertex*>& vertexListbis = (*O.verticeslist);
    for (SurfaceMeshGenerator::Internals::VerticesList::iterator
	   i = verticesListes.begin();
	 i != verticesListes.end(); ++i, ++n) {
      vertexListbis[n] = (*i).second;
    }
  }
  
  {
    size_t n=0;
    O.hexalist
      = new std::map<const Cell*, std::list<Triangle*> >;
    std::map<const Cell*, std::list<Triangle*> >& hexaToTrianglebis=(*O.hexalist);
    
    O.trianglelist
      = new Vector<Triangle> (triangleListes.size());
    Vector<Triangle>& triangleListbis = (*O.trianglelist);
    SurfaceMeshGenerator::Internals::MotherCellList::iterator
      itcell=cellListObject.begin();
    
    for (SurfaceMeshGenerator::Internals::EdgePairList::iterator
	   i = triangleListes.begin();
	 i != triangleListes.end(); ++i, ++n) {
      SurfaceMeshGenerator::Internals::VerticesList& V = verticesListes;
      Triangle T(* V[(*i)[0]],
		 * V[(*i)[1]],
		 * V[(*i)[2]], 1);
      
      T.setMother(*itcell);
      triangleListbis[n] = T;
      hexaToTrianglebis[*itcell].push_back(&triangleListbis[n]);
      ++itcell;
    }
  }
  
  verticesListes.clear();
  triangleListes.clear();
  //}
}

void SurfaceMeshGenerator::Internals::
__calculatePointsIntersection(const ObjectToTreat& O1,
			      const ObjectToTreat& O2,
			      const std::set<const Cell*>& toTreatHexahedra,
			      PIntersection& listVertexIntersectionNew)
{
    // calculate points intersection between object O1 and O2
  MapCellTriangle hexaToTriangle0=*(O1.hexalist);
  MapCellTriangle hexaToTriangle1=*(O2.hexalist);
    
  for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin();
      i!=toTreatHexahedra.end(); ++i) {
    MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
    MapCellTriangle::iterator it1=hexaToTriangle1.find(*i);
    if(it0!=hexaToTriangle0.end() and it1!=hexaToTriangle1.end()) {
      std::list<Triangle*> listTriangle0=(*it0).second;
      std::list<Triangle*> listTriangle1=(*it1).second;
      for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	  jt0!=listTriangle0.end() ; ++jt0) {
	for(std::list<Triangle*>::iterator jt1=listTriangle1.begin() ;
	    jt1!=listTriangle1.end() ; ++jt1) {
	  __createPointIntersection(jt0,jt1,listVertexIntersectionNew);
	}
      }
    } else {
      //ffout(4)<<"pas d'intersection dans l'hexa\n";
    }
  }
}

bool SurfaceMeshGenerator::Internals::__isDegenerate(const Triangle& T)
{
  return (&(T(0))==&(T(1)) or &(T(0))==&(T(2)) or &(T(1))==&(T(2)));
}

TinyVector<3,const Vertex*>
SurfaceMeshGenerator::Internals::__determinatePinterNotInList(const TriangleCut& K,
							      TinyVector<3,size_t> ncase)
{
  TinyVector<3,const Vertex*> triangle;
  triangle[0]=(K.pointsIntersection[ncase[0]][0]);
  if(K.pointsIntersection[ncase[1]][0]!=triangle[0]) {
    triangle[1]=(K.pointsIntersection[ncase[1]][0]);
  } else {
    triangle[1]=(K.pointsIntersection[ncase[1]][1]);
  }

  if(K.pointsIntersection[ncase[2]][0]!=triangle[0] and K.pointsIntersection[ncase[2]][0]!=triangle[1]) {
    triangle[2]=(K.pointsIntersection[ncase[2]][0]);
  } else {
    triangle[2]=(K.pointsIntersection[ncase[2]][1]);
  }

  return triangle;
}

void SurfaceMeshGenerator::Internals::__casePinterNotInList(const TriangleCut& K,
							    const Cell* cell,
							    std::vector<Triangle>& triangleListIntersectionNew)
{
    //build triangles if K is outside but the 3 egdes are cut 
  TinyVector<3,const Vertex*> triangle;
  TinyVector<3,size_t> ncase;
  if(K.pointsIntersection[0][0]==K.pointsIntersection[0][1]) {
    ncase[0]=0;
    ncase[1]=1;
    ncase[2]=2;
    triangle=__determinatePinterNotInList(K,ncase);
  } else {
    if(K.pointsIntersection[1][0]==K.pointsIntersection[1][1]) {
      ncase[0]=1;
      ncase[1]=0;
      ncase[2]=2;
      triangle=__determinatePinterNotInList(K,ncase);
    } else {
      if(K.pointsIntersection[2][0]==K.pointsIntersection[2][1]) {
	ncase[0]=2;
	ncase[1]=1;
	ncase[2]=0;
	triangle=__determinatePinterNotInList(K,ncase);
      } else {
	triangle[0]=K.pointsIntersection[0][0];
	triangle[1]=K.pointsIntersection[1][0];
	triangle[2]=K.pointsIntersection[2][0];
      }
    }
  }
//#warning Reference not set.
  Triangle T(*triangle[0], *triangle[1], *triangle[2],K.reference());
  __addTriangle(T, cell, triangleListIntersectionNew);
}

size_t SurfaceMeshGenerator::Internals::
__IsInTriangle(const TinyVector<2,size_t> & num,const TinyVector<3,TinyVector<3> > & triangleVector )
{
  real_t det,eps=-1e-7;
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
    } else {
      return 0;
    }
  } else {
    return 1;
  }
}

void SurfaceMeshGenerator::Internals::
__InTriangle(const Vertex& P,
	     TinyVector<3,const Vertex* > & V,
	     size_t& compt)
{
  compt=0;
  TinyVector<3,TinyVector<3,real_t> >  triangleVector;
  triangleVector[0]= -(*V[2]) + (*V[0]);
  triangleVector[1]= -(*V[2]) + (*V[1]);
  triangleVector[2]= P - (*V[2]);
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
  TinyVector<3> V01=(*V[1])-(*V[0]);
  TinyVector<3> V12=(*V[2])-(*V[1]);
  TinyVector<3> V02=(*V[2])-(*V[0]);

  TinyVector<3> coeffo;
  coeffo=V01^V02;
  real_t d2 = -(coeffo*(*V[0]));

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
		   IntersectionPoints& Pinter,
		   PIntersection& listVertexIntersectionNew)
{
    //calculate intersection between edge Vo0Vo1 and triangle V
    // if ncase<3 the edge is in the first object else the edge is in the second object
    // P = point intersection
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

  TinyVector<3> Vo01 = (*Vo1) - (*Vo0);
  TinyVector<3> V01 = (*V[1]) - (*V[0]);
  TinyVector<3> V12 = (*V[2]) - (*V[1]);
  TinyVector<3> V02 = (*V[2]) - (*V[0]);
    
  real_t norm1=Norm(Vo01);
  pscalar=coeff*Vo01;
  num=0;
  if(std::abs(pscalar)>1e-10) {
    k=-(coeff*(*Vo0)+d)/pscalar;
    P=(*Vo0)+k*Vo01;
	
    TinyVector<3> V0P=P-(*V[0]);
    TinyVector<3> V1P=P-(*V[1]);
    TinyVector<3> V2P=P-(*V[2]);

    real_t norm2=Norm(P-(*Vo0));
    real_t norm3=Norm(P-(*Vo1));
    real_t inV01=Norm(V01^V0P);
    real_t inV12=Norm(V12^V1P);
    real_t inV02=Norm(V02^V2P);

    if(/*norm2>epsilon and norm3>epsilon and*/ std::abs((norm2+norm3)-norm1) < epsilon ) {
      if(ncase<3) {
	__InTriangle(P,V,num);
	if(num==3) {
// 	  if(!(norm2>epsilon)) {
// 	    Pinter.addPoint(Vo0);
// 	  } else
// 	    if(!(norm3>epsilon)) {
// 	      Pinter.addPoint(Vo1);
// 	    } else
	      if(listVertexIntersectionNew.find(pV)==listVertexIntersectionNew.end()
		 and listVertexIntersectionNew.find(pV2)==listVertexIntersectionNew.end()) {
		listVertexIntersectionNew[pV][0]=new Vertex (P);
		listVertexIntersectionNew[pV][1]=new Vertex (P);
		Pinter.addPoint(listVertexIntersectionNew[pV][0]);
	      } else {
		if(listVertexIntersectionNew.find(pV)!=listVertexIntersectionNew.end()) {
		  if(Norm((*(*listVertexIntersectionNew.find(pV)).second[0])
			  -P)<1e-6) {
		    Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[0]);
		  } else
		    if(Norm((*(*listVertexIntersectionNew.find(pV)).second[1]) - P) < 1e-6) {
		      Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[1]);
		    } else {
		      listVertexIntersectionNew[pV][1]=new Vertex (P);
		      Pinter.addPoint(listVertexIntersectionNew[pV][1]);
		    }
		} else {
		  if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[0]) - P) < 1e-6) {
		    Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[0]);
		  } else
		    if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[1]) - P) < 1e-6) {
		      Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[1]);
		    } else {
		      listVertexIntersectionNew[pV2][1]=new Vertex (P);
		      Pinter.addPoint(listVertexIntersectionNew[pV2][1]);
		    }
		}
	      }
	  Pinter.cutTriangle1()[ncase]=Pinter.size();
	}
      } else {
	if(inV01 > epsilon and inV02 > epsilon and inV12 > epsilon ) {
	  __InTriangle(P,V,num);
	  if(num==3) {
	    //ffout(4)<<"ajout du point cas 2\n";
	    //ffout(4)<<P[0]<<" "<<P[1]<<" "<<P[2]<<" \n";
	    //listVertexIntersectionNew.push_back(new Vertex (P));
	    PIntersection PIn;
// 	    if(!(norm2>epsilon)) {
// 	      Pinter.addPoint(Vo0);
// 	    } else {
// 	      if(!(norm3>epsilon)) {
// 		Pinter.addPoint(Vo1);
// 	      } else 
		{
		if(listVertexIntersectionNew.find(pV)==listVertexIntersectionNew.end()
		   and listVertexIntersectionNew.find(pV2)==listVertexIntersectionNew.end()) {
		  listVertexIntersectionNew[pV][0]=new Vertex (P);
		  listVertexIntersectionNew[pV][1]=new Vertex (P);
		  Pinter.addPoint(listVertexIntersectionNew[pV][0]);
		} else {
		  if(listVertexIntersectionNew.find(pV)!=listVertexIntersectionNew.end()) {
		    if(Norm((*(*listVertexIntersectionNew.find(pV)).second[0])
			    -P)<1e-6) {
		      Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[0]);
		    } else {
		      if(Norm((*(*listVertexIntersectionNew.find(pV)).second[1])
			      -P)<1e-6) {
			Pinter.addPoint((*listVertexIntersectionNew.find(pV)).second[1]);
		      } else {
			listVertexIntersectionNew[pV][1]=new Vertex (P);
			Pinter.addPoint(listVertexIntersectionNew[pV][1]);
		      }
		    }
		  } else {
		    if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[0])
			    -P)<1e-6) {
		      Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[0]);
		    } else {
		      if(Norm((*(*listVertexIntersectionNew.find(pV2)).second[1])
			      -P)<1e-6) {
			Pinter.addPoint((*listVertexIntersectionNew.find(pV2)).second[1]);
		      } else {
			listVertexIntersectionNew[pV2][1]=new Vertex (P);
			Pinter.addPoint(listVertexIntersectionNew[pV2][1]);
		      }
		    }
		  }
		}
	      }
	      //	    }
	    // Pinter.addPoint(listVertexIntersectionNew[listVertexIntersectionNew.size()-1]);
	  }
	}
      }
    }
  }
}

void SurfaceMeshGenerator::Internals::
__CalculPoint(std::list<Triangle*>::iterator & currentTriangle,
	      std::list<Triangle*>::iterator & currentTriangle1,
	      IntersectionPoints& Pinter,
	      PIntersection& listVertexIntersectionNew)
{
    // calculate points intersection between triangle "currentTriangle" and "currentTriangle1"
    // this points are in "Pinter"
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

  __DeterminatePoint(0,(V012[0]),(V012[1]),Vo012,Pinter, listVertexIntersectionNew);
  __DeterminatePoint(1,(V012[0]),(V012[2]),Vo012,Pinter, listVertexIntersectionNew);
  __DeterminatePoint(2,(V012[1]),(V012[2]),Vo012,Pinter, listVertexIntersectionNew);
  
  __DeterminatePoint(3,(Vo012[0]),(Vo012[1]),V012,Pinter, listVertexIntersectionNew);
  __DeterminatePoint(3,(Vo012[0]),(Vo012[2]),V012,Pinter, listVertexIntersectionNew);
  __DeterminatePoint(3,(Vo012[1]),(Vo012[2]),V012,Pinter, listVertexIntersectionNew);
}

void SurfaceMeshGenerator::Internals::
__inout(const size_t& numobject,
	const int & edgeCut,
	const Vertex*& V0,
	const Vertex*& V1)
{// if the edge is not cut , put ref=2 for the 2 vertex
  size_t& refVertex0=(*edgesRefVertex[numobject])[V0];
  size_t& refVertex1=(*edgesRefVertex[numobject])[V1];

  if(refVertex0+refVertex1==4 and edgeCut==1) {
    ffout(4)<<"warning edge ref 2 cut \n";
    ffout(4)<<(*V0)[0]<<" "<<(*V0)[1]<<" "<<(*V0)[2]<<" \n";
    ffout(4)<<(*V1)[0]<<" "<<(*V1)[1]<<" "<<(*V1)[2]<<" \n";
    refVertex0=0;
    refVertex1=0;
  } else {
    // CECILE: ne serait-ce pas plutôt une assertion ?
    if(refVertex0+refVertex1==2 and edgeCut==0) {
      refVertex0=2;
      refVertex1=2;
    }
  }
}

void SurfaceMeshGenerator::Internals::
__createPointIntersection(std::list<Triangle*>::iterator currentTriangle1,
			  std::list<Triangle*>::iterator currentTriangle,
			  PIntersection& listVertexIntersectionNew)
{    
  //ffout(4)<< "createpointintersection "<<numobject<<" "<<objectNumber<<"\n";
  //ffout(4)<<"*************************\n";

  PairTriangleNew pTriangle;
  pTriangle.first=(*currentTriangle1);
  pTriangle.second=(*currentTriangle);

  IntersectionPoints Pinter;
    
  __CalculPoint(currentTriangle, currentTriangle1, Pinter, listVertexIntersectionNew);

  const TinyVector<3,size_t >& pintercut=Pinter.cutTriangle1();

  if(pintercut[0]+pintercut[1]+pintercut[2]!=0) {
    //ffout(4)<<"le tr est cut\n";
    assert(pairTriangleToIntersectionPoints.find(pTriangle)==pairTriangleToIntersectionPoints.end());
    pairTriangleToIntersectionPoints[pTriangle] = Pinter;
  } else {
    if(Pinter.size()!=0) {
      //ffout(4)<<"rajout2 \n";
      pairTriangleToIntersectionPoints[pTriangle] = Pinter;
    }
  }

  if(pairTriangleToIntersectionPoints.find(pTriangle)!= pairTriangleToIntersectionPoints.end()) {
    TinyVector<3,size_t >& cutTr2= pairTriangleToIntersectionPoints[pTriangle].cutTriangle2();

    for(size_t i=0 ; i<Pinter.size() ; ++i) {
      real_t epsilon=1e-10;
      const Triangle& To=(*(*currentTriangle));
      const Vertex& Vo0 = To(0);
      const Vertex& Vo1 = To(1);
      const Vertex& Vo2 = To(2);
      const Vertex& P=*(pairTriangleToIntersectionPoints[pTriangle][i]);
	    
      real_t Vo01=Norm(Vo1-Vo0);
      real_t Vo12=Norm(Vo2-Vo1);
      real_t Vo02=Norm(Vo2-Vo0);
      real_t norm0=Norm(P-Vo0);
      real_t norm1=Norm(P-Vo1);
      real_t norm2=Norm(P-Vo2);
      //for filter points
      //real_t eps=1e-10;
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
__determinateNumber(const int& place,
		    const TinyVector<3,TinyVector<2,const Vertex*> >& pointsint)
{//return the point intersection 
  if(place<=2) {
    return *pointsint[place][0];
  } else {
    return *pointsint[2][0];
  }
}

void SurfaceMeshGenerator::Internals::
__addTriangle(const Triangle& t,
	      const Cell* cell,
	      std::vector<Triangle>& triangleListIntersectionNew)
{
  Triangle T(t);
  T.setMother(cell);
  if(!__isDegenerate(T)) {
    triangleListIntersectionNew.push_back(T);
  } else {
    fferr(4) << "\t\tTriangle dégénéré :"
	     << &T(0) << ':' << &T(1) << ':' << &T(2) << '\n';
    triangleListIntersectionNew.push_back(T);
  }
}

void SurfaceMeshGenerator::Internals::
__determinateCase(const int& ncase,
		  const TriangleCut & K,
		  TinyVector<3,int>& edgesCut,
		  TinyVector<3,int>& vertexNum)
{
    //determinate which point is inside
  const TinyVector<3,TinyVector<2,int> >& edgesCut2=K.edgecut;
  switch(ncase) {    
  case 0: {
    edgesCut[0]=edgesCut2[0][0];
    edgesCut[1]=edgesCut2[1][0];
    edgesCut[2]=edgesCut2[2][0];
    vertexNum[0]=0;
    vertexNum[1]=1;
    vertexNum[2]=2;
    break;
  }
  case 1: {
    edgesCut[0]=edgesCut2[0][0];
    edgesCut[1]=edgesCut2[2][0];
    edgesCut[2]=edgesCut2[1][0];
    vertexNum[0]=0;
    vertexNum[1]=2;
    vertexNum[2]=1;
    break;
  }
  case 2: {
    edgesCut[0]=edgesCut2[1][0];
    edgesCut[1]=edgesCut2[2][0];
    edgesCut[2]=edgesCut2[0][0];
    vertexNum[0]=1;
    vertexNum[1]=2;
    vertexNum[2]=0;
    break;
  }
  }
}

void SurfaceMeshGenerator::Internals::
__createCase1(int ncase,
	      const TriangleCut& K,
	      const Cell* cell,
	      std::vector<Triangle>& triangleListIntersectionNew)
{
    //case 1 points is inside
    //ncase=number of the point which is inside
  const Vertex& V0=K(0);
  const Vertex& V1=K(1);
  const Vertex& V2=K(2);
    
  const TinyVector<3,TinyVector<2,const Vertex*> >& pointsIntersection=K.pointsIntersection;
  const std::map< const Vertex* ,const Vertex* >& pointsInterior=K.pointsin;
  const size_t& numberPointsInterior=pointsInterior.size();
  const Vertex& A=K(ncase);

  TinyVector<3,int> edgesCut;
  TinyVector<3,int> vertexNum;

  __determinateCase(ncase,K,edgesCut,vertexNum);

  switch (numberPointsInterior) {
  case 0: {
    if(edgesCut[0]==1) {
      const Vertex& B=__determinateNumber(vertexNum[0],pointsIntersection);
      if(edgesCut[1]==1) {
	const Vertex& C=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(A,B,C,K.reference()),cell,triangleListIntersectionNew);
      } else {
	ffout(4) <<"pbs 10\n"<<std::flush;
	ffout(4)<<V0<<"\n";
	ffout(4)<<V1<<"\n";
	ffout(4)<<V2<<"\n";
      }
    } else {
      if(edgesCut[1]==1) {
	ffout(4)<<"pbs 11\n"<<std::flush;
	ffout(4)<<V0<<"\n";
	ffout(4)<<V1<<"\n";
	ffout(4)<<V2<<"\n";
	ffout(4)<<ncase<<"\n";
	ffout(4)<<__determinateNumber(vertexNum[1],pointsIntersection)<<"\n";
      } else {
	ffout(4) <<"pbs 111\n";
      }
    }
    break;
  } 
  case 1: {
    std::map<const Vertex*,const Vertex*>::const_iterator it=pointsInterior.begin();
    const Vertex&  D=*((*it).second);
    if(edgesCut[0]==1) {
      const Vertex& B=__determinateNumber(vertexNum[0],pointsIntersection);
      if(edgesCut[1]==1) {
	const Vertex& C=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(A,B,D,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(A,D,C,K.reference()),cell,triangleListIntersectionNew);
      } else {
	ffout(4)<<"-------- warning trou in 0\n"<<std::flush;
	ffout(4)<<V0<<"\n";
	ffout(4)<<V1<<"\n";
	ffout(4)<<V2<<"\n";
//#warning Reference not set.
	__addTriangle(Triangle(A,B,D,K.reference()),cell,triangleListIntersectionNew);
      }
    } else {
      if(edgesCut[1]==1) {
	ffout(4)<<"-------- warning trou in\n"<<std::flush;
	const Vertex& B=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(A,B,D,K.reference()),cell,triangleListIntersectionNew);
      } else {
	ffout(4) <<"pbs 1\n"<<std::flush;
      }
    }
    break;
  }
  default: {
#warning is it true? case where only one edge is cut?
    ffout(4) << numberPointsInterior<<" be careful 1\n"<<std::flush;
      //case 1 point inside and more than 1 point in the triangle
    __createByEdges(K, cell, triangleListIntersectionNew);
  }
  }
}

void SurfaceMeshGenerator::Internals::
__createCase2(int ncase,
	      const TriangleCut& K,
	      const Cell* cell,
	      std::vector<Triangle>& triangleListIntersectionNew)
{
    // case 2 points inside
  TinyVector<2,int> edgesCut;
  TinyVector<2,int> vertexNum;
  const Vertex& V0=K(0);
  const Vertex& V1=K(1);
  const Vertex& V2=K(2);

  const TinyVector<3,TinyVector<2,const Vertex*> >& pointsIntersection=K.pointsIntersection;
  const std::map<const Vertex* ,const Vertex*>& pointsInterior=K.pointsin;
  const TinyVector<3,TinyVector<2,int> >&  edgesCut2=K.edgecut;
  const size_t& numberPointsInterior=pointsInterior.size();

  size_t ncase0=0,ncase1=1;
  switch (ncase) {
  case 0: {
    edgesCut[0]=edgesCut2[1][0];
    edgesCut[1]=edgesCut2[2][0];
    vertexNum[0]=1;
    vertexNum[1]=2;
    break;
  }
  case 1: {
    edgesCut[0]=edgesCut2[0][0];
    edgesCut[1]=edgesCut2[2][0];
    vertexNum[0]=0;
    vertexNum[1]=2;
    ncase0=0;
    ncase1=2;
    break;
  }
  case 2: {
    edgesCut[0]=edgesCut2[0][0];
    edgesCut[1]=edgesCut2[1][0];
    vertexNum[0]=0;
    vertexNum[1]=1;
    ncase0=1;
    ncase1=2;
  }
  }

  const Vertex& A=K(ncase0);
  const Vertex& B=K(ncase1);

  switch (numberPointsInterior) {
  case 0: {
    if(edgesCut[0]==1) {
      const Vertex& C=__determinateNumber(vertexNum[0],pointsIntersection);
      if(edgesCut[1]==1) {
	const Vertex& D=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(A,B,C,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(C,B,D,K.reference()),cell,triangleListIntersectionNew);
      } else {
	// ffout(4) <<"pbs 20\n";
//#warning Reference not set.
	__addTriangle(Triangle(A,B,C,K.reference()),cell,triangleListIntersectionNew);
      }
    } else {
      if(edgesCut[1]==1) {
	// ffout(4) <<"pbs 210\n";
	const Vertex& C=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(A,B,C,K.reference()),cell,triangleListIntersectionNew);
      } else {
	ffout(4) <<"pbs 21\n"<<std::flush;
	ffout(4)<<V0<<"\n";
	ffout(4)<<V1<<"\n";
	ffout(4)<<V2<<"\n";
      }
    }
    break;
  }
  case 1: {
    std::map<const Vertex*,const Vertex*>::const_iterator it=pointsInterior.begin();
    const Vertex& E=*((*it).second);

    if(edgesCut[0]==1) {
      const Vertex& C=__determinateNumber(vertexNum[0],pointsIntersection);
      if(edgesCut[1]==1) {
	const Vertex& D=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	  __addTriangle(Triangle(A,C,E,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(A,E,B,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(B,E,D,K.reference()),cell,triangleListIntersectionNew);
      } else {
	__addTriangle(Triangle(A,B,E,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(C,E,B,K.reference()),cell,triangleListIntersectionNew);
      }
    } else {
      if(edgesCut[1]==1) {
	const Vertex& D=__determinateNumber(vertexNum[1],pointsIntersection);
//#warning Reference not set.
	__addTriangle(Triangle(D,E,B,K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(A,B,E,K.reference()),cell,triangleListIntersectionNew);
      } else {
	__addTriangle(Triangle(A,B,E,K.reference()),cell,triangleListIntersectionNew);
      }
    }
    break;
  }
  default: {
    //POUR STEPH :  peut generer des tr plats
    ffout(4) << numberPointsInterior <<"be careful 2\n"<<std::flush;
    //     ffout(4)<<V0<<"\n";
    //   ffout(4)<<V1<<"\n";
    // ffout(4)<<V2<<"\n";
    TinyVector<10,const Vertex*> P,Ptemp;
    size_t i=0;
    for(std::map<const Vertex*,const Vertex*>::const_iterator it=pointsInterior.begin();
	it!=pointsInterior.end() ; ++it) {
      P[i+1]=(*it).second;
      ++i;
    }

    // CECILE: les deux 'if' qui suivent en sont-ils vraiment ou
    // veux-tu vérifier simplement que l'assertion est vérifiée ?
    // Dans ce cas, il serait bien préférable d'utiliser assert()

    if(edgesCut[0]==1) {
      const Vertex& C=__determinateNumber(vertexNum[0],pointsIntersection);
      __addTriangle(Triangle(A,B,C,K.reference()),cell,triangleListIntersectionNew);
      P[0]=&C;
      if(edgesCut[1]==1) {
	const Vertex& D=__determinateNumber(vertexNum[1],pointsIntersection);
	size_t size=numberPointsInterior+1;
	for(size_t boucle=0 ; boucle<numberPointsInterior-1 ; ++boucle) {
	  size_t num=1;
	  real_t norm=Norm((*P[0])-(*P[1]));
	  for(size_t i=2 ; i<size ; ++i) {
	    real_t normtemp=Norm((*P[0])-(*P[i]));
	    if(normtemp<=norm) {
	      norm=normtemp;
	      Ptemp[i-1]=P[num];
	      num=i;
	    } else {
	      Ptemp[i-1]=P[i];
	    }
	  }
//#warning Reference not set.
	  __addTriangle(Triangle(B,*P[0],*P[num],K.reference()),cell,triangleListIntersectionNew);
	  Ptemp[0]=P[num];
	  P=Ptemp;
	  --size;
	  // ffout(4)<<"size = "<<size<<"\n";
	}
//#warning Reference not set.
	__addTriangle(Triangle(B,*P[0],*P[1],K.reference()),cell,triangleListIntersectionNew);
	__addTriangle(Triangle(B,*P[1],D,K.reference()),cell,triangleListIntersectionNew);
	//__addTriangle(A,B,D,cell);
      } else {
	ffout(4)<<"une seule arete cut pbs\n";
      }
    } else {
      ffout(4)<<"une seule arete cut pbs2\n";
    }
  }
  }
}

void SurfaceMeshGenerator::Internals::
__createLocalListIntersection(const size_t& objectNumber,
			      const ObjectToTreat& O2,
			      const Triangle*& currentTriangle,
			      TriangleCut & K,
			      const Cell* cell)
{
    //build the vectors K.pointsIntersection, K.pointsin with points intersection include in K
    //put K.edgecut[i]=1 if the edge i is cut
    //build vertexInTriangles, triangleWithVertex (for build mesh by front)
  TinyVector<3,TinyVector<2,int> >& edgesCut=K.edgecut;
  TinyVector<3,TinyVector<2,const Vertex*> > & pointsIntersection=K.pointsIntersection;
  std::map<const Vertex* ,const Vertex*>& pointsInterior=K.pointsin;
  
  int numberPointsInterior=pointsInterior.size();
  const size_t& numobject=K.numobject;
  MapCellTriangle hexaToTriangle1=*(O2.hexalist);
	
  MapCellTriangle::iterator it1=hexaToTriangle1.find(cell);
  if(it1!=hexaToTriangle1.end()) {
    std::list<Triangle*> listTriangle1=(*it1).second;
    for(std::list<Triangle*>::iterator jt0=listTriangle1.begin() ;
	jt0!=listTriangle1.end() ; ++jt0) {
 
      PairTriangleNew pairTriangle;
      if(numobject<objectNumber) {
	pairTriangle.first=(currentTriangle);
	pairTriangle.second=(*jt0);
      } else {
	pairTriangle.second=(currentTriangle);
	pairTriangle.first=(*jt0);
      }
      size_t temp=0;
	    
      if(pairTriangleToIntersectionPoints.find(pairTriangle)!=pairTriangleToIntersectionPoints.end()) {
	TinyVector<3,size_t > cutTriangle;
	if(numobject<objectNumber) {
	  cutTriangle=(pairTriangleToIntersectionPoints[pairTriangle]).cutTriangle1();
	} else {
	  cutTriangle=(pairTriangleToIntersectionPoints[pairTriangle]).cutTriangle2();
	}
	//detection tr plat
	size_t isDegenerate=0;
	if(__isDegenerate(*(*jt0))) {
	  // ffout(4)<<"degenerate triangle\n";
	  isDegenerate=1;
	}
	if(pairTriangleToIntersectionPoints[pairTriangle].size()==2 and isDegenerate==0) {
	  const Vertex*& V0=pairTriangleToIntersectionPoints[pairTriangle][0];
	  const Vertex*& V1=pairTriangleToIntersectionPoints[pairTriangle][1];
	  if((V0==&(*(*jt0))(0) or V0==&(*(*jt0))(1) or V0==&(*(*jt0))(2))
	     and (V1==&(*(*jt0))(0) or V1==&(*(*jt0))(1) or V1==&(*(*jt0))(2))) {
	    //ffout(4)<<"inter confondu avec arete\n";
	    isDegenerate=1;
	  }
	}
	if(pairTriangleToIntersectionPoints[pairTriangle].size()>=2 and isDegenerate==0) {
	  for(size_t b=0; b<pairTriangleToIntersectionPoints[pairTriangle].size() ; ++b) {
	    const Vertex*& V=pairTriangleToIntersectionPoints[pairTriangle][b];
	    if(!(V==&(*(*jt0))(0) or V==&(*(*jt0))(1) or V==&(*(*jt0))(2)) or b==0) { 
	      if(vertexInTriangles.find(V)==vertexInTriangles.end()) {
		TinyVector<2,const Triangle*> triangles;
		triangles[0]=*jt0;
		triangles[1]=*jt0;
		vertexInTriangles[V]=triangles;
	      } else {
		(*vertexInTriangles.find(V)).second[1]=*jt0;
	      }
	      if(triangleWithVertex.find(*jt0)==triangleWithVertex.end()) {
		TinyVector<2,const Vertex*> vertexTriangle;
		vertexTriangle[0]=V;
		vertexTriangle[1]=V;
		triangleWithVertex[*jt0]=vertexTriangle;
	      } else {
		(*triangleWithVertex.find(*jt0)).second[1]=V;
	      }
	    }
	  }
	}

	for (size_t n=0; n < cutTriangle.size(); ++n) {
	  if(cutTriangle[n]!=0) {
	    temp+=1;
	    if(edgesCut[n][0]==0) {
	      edgesCut[n][0]=1;
	      pointsIntersection[n][0]=
		(pairTriangleToIntersectionPoints[pairTriangle][cutTriangle[n]-1]);
	    } else {
	      edgesCut[n][1]=1;
	      pointsIntersection[n][1]=
		(pairTriangleToIntersectionPoints[pairTriangle][cutTriangle[n]-1]);
	    }
	  }
	}

	if(temp<pairTriangleToIntersectionPoints[pairTriangle].size()) {
	  numberPointsInterior+=1;
	  size_t r=0;
	  size_t sum=cutTriangle[0]+cutTriangle[1]+cutTriangle[2];
	  if(sum>3) {
	    ffout(4)<<"sum "<<sum<<"\n"<<std::flush;
	  }

	  switch (sum) {
	  case 0: {
	    r=0;
	    for(size_t i=1 ; i<pairTriangleToIntersectionPoints[pairTriangle].size() ;++i)
	      pointsInterior[(pairTriangleToIntersectionPoints[pairTriangle][i])]=
		(pairTriangleToIntersectionPoints[pairTriangle][i]);
	    break;
	  }
	  case 2:
	  case 5: {
	    r=0;
	    break;
	  case 4:
	  case 1:
	    r=1;
	    break;
	  }
	  case 3: {
	    r=2;
	    break;
	  }
	  default: {
	    ffout(4) << "pbs sum = "<<sum<<" size "
		     << pairTriangleToIntersectionPoints[pairTriangle].size()<<" \n";
	    ffout(4) << K(0) << "\n";
	    ffout(4) << K(1) << "\n";
	    ffout(4) << K(2) << "\n";
	    ffout(4) << cutTriangle[0] << " " << cutTriangle[1] << " " << cutTriangle[2] << "\n";
	  }
	  }
	  if(pointsInterior.find(pairTriangleToIntersectionPoints[pairTriangle][r])
	     ==pointsInterior.end()) {
	    pointsInterior[(pairTriangleToIntersectionPoints[pairTriangle][r])]
	      =(pairTriangleToIntersectionPoints[pairTriangle][r]);
	  }
	}
      } else {
	// ffout(4) <<"pasintersecte\n";
      }
    }
  }
}

TinyVector<3,TinyVector<2,int> > SurfaceMeshGenerator::Internals::
__determinateEdgeCut(const size_t& numobject,
		     const ObjectToTreat& O1,
		     const ObjectToTreat& O2,
		     const Triangle*& currentTriangle,
		     const Cell* cell)
{
  // put edgecut=1 if the edge is cut  
  TinyVector<3,TinyVector<2,int> > edgesCut;
  edgesCut=0;
  size_t objectNumber=0;
  if(numobject==0)
      objectNumber=1;
  MapCellTriangle hexaToTriangle1=*(O2.hexalist);

  MapCellTriangle::iterator it1=hexaToTriangle1.find(cell);
    
  if(it1!=hexaToTriangle1.end()) {
    std::list<Triangle*> listTriangle1=(*it1).second;
    for(std::list<Triangle*>::iterator jt0=listTriangle1.begin() ;
	jt0!=listTriangle1.end() ; ++jt0) {

      PairTriangleNew pairTriangle;
      if(numobject<objectNumber) {
	pairTriangle.first=(currentTriangle);
	pairTriangle.second=(*jt0);
      } else {
	pairTriangle.second=(currentTriangle);
	pairTriangle.first=(*jt0);
      }
      if(pairTriangleToIntersectionPoints.find(pairTriangle)!=
	 pairTriangleToIntersectionPoints.end()) {
	TinyVector<3,size_t> cutTriangle;
	if(numobject<objectNumber) {
	  cutTriangle=(pairTriangleToIntersectionPoints[pairTriangle]).cutTriangle1();
	} else {
	  cutTriangle=(pairTriangleToIntersectionPoints[pairTriangle]).cutTriangle2();
	}

	for (size_t n=0; n<3; ++n) {
	  if(cutTriangle[n]!=0) {
	    edgesCut[n]=1;
	  }
	}
      }
      else {
	// ffout(4)<<"la paire de triangle n'existe pas!\n";
      }
    }
  }
  return edgesCut;
}

void SurfaceMeshGenerator::Internals::
__putRefByFront(const size_t numobject,
		const ObjectToTreat& O1,
		const ObjectToTreat& O2,
		const SurfaceMeshOfTriangles& surfmesh,
		const Connectivity<Triangle>& connect,
		const std::set<const Cell*>& toTreatHexahedra) {
  //to put the reference by front
  std::list<const Triangle*> front;

  size_t objectNumber=0;
  if(numobject==0)
    objectNumber=1;
  size_t nbcell=surfmesh.numberOfCells();
  //initialize the front
  size_t i=0;
  while(i<nbcell) {
    const Triangle* T=&(surfmesh.cell(i));
    const Cell* cell=&((*T).mother());
    if(toTreatHexahedra.find(cell)!=toTreatHexahedra.end()
       and (*edgesRefVertex[numobject])[&(*T)(0)]+
       (*edgesRefVertex[numobject])[&(*T)(1)]+
       (*edgesRefVertex[numobject])[&(*T)(2)]!=0) {
      front.push_front(T);
      const Triangle*& TT=(*listOfTriangleMeshFront.find(T)).second;
      // on traite le triangle du front
      __putEdgeRef(TT,numobject,O1,O2);
    }
    ++i;
  }
  
  size_t iter=0;
  ffout(0)<<"taille initial du front ="<<front.size()<<"\n";
  //put reference by front
  while(front.size()!=0 and iter<nbcell) {
    std::list<const Triangle*>::iterator er=front.begin() ;
    for(std::list<const Triangle*>::iterator jt0=front.begin() ;
	jt0!=front.end() ; ++jt0) {
      if(jt0!=front.begin())
	er=front.erase(er);
      er=jt0;
      const Triangle* T=*jt0;
      TinyVector<3,const Triangle*> V=connect(surfmesh.cellNumber(*T));
      
      for(size_t j=0 ; j<3 ; ++j) {
	//check the neighbours exist
	if(V[j]!=0){
	  const Triangle* triangle=V[j];
	  const Triangle*& TT=(*listOfTriangleMeshFront.find(triangle)).second;
	  const Vertex& V0 = (*T)(0);
	  const Vertex& V1 = (*T)(1);
	  const Vertex& V2 = (*T)(2);
	  TriangleCut Kneigh(V0,V1,V2,numobject,objectNumber);
	  const Cell* cell=&((*TT).mother());
	  Kneigh.edgecut =__determinateEdgeCut(numobject,O1,O2,TT,cell);
	  size_t& ref0=(*edgesRefVertex[numobject])[&(*triangle)(0)];
	  size_t& ref1=(*edgesRefVertex[numobject])[&(*triangle)(1)];
	  size_t& ref2=(*edgesRefVertex[numobject])[&(*triangle)(2)];
	  
	  if(!(ref0==2 and ref1==2 and ref2==2)) {
	    //ffout(0)<<"le voisin n'est pas de ref 2\n";
	    //ffout(0)<<"avt "<<ref0<<" "<<ref1<<" "<<ref2<<"\n";
	    TinyVector<2,int> edge0=Kneigh.edgecut[0];
	    TinyVector<2,int> edge1=Kneigh.edgecut[1];
	    TinyVector<2,int> edge2=Kneigh.edgecut[2];
	    if(ref0+ref1==2 and edge0[0]==0) {
	      ref0=2;
	      ref1=2;
	    }
	    if(ref0+ref2==2 and edge1[0]==0) {
	      ref0=2;
	      ref2=2;
	    }
	    if(ref2+ref1==2 and edge2[0]==0) {
	      ref2=2;
	      ref1=2;
	    }
	    if(ref0+ref1+ref2==6 or edge0[0]+edge1[0]+edge2[0]==1) {
	      //ffout(0)<<"on rajoute le triangle au front\n";
	      front.push_front(triangle);
	    }
	    //ffout(0)<<ref0<<" "<<ref1<<" "<<ref2<<"\n";
	  }
	}
      }
    }
    er=front.erase(er);
    ++iter;
    ffout(0)<<"taille du front = "<<front.size()<<" "<<iter<<" "<<nbcell<<"\n";
  }
  
}

void SurfaceMeshGenerator::Internals::
__putEdgeRef(const Triangle*& T,
	     const size_t numobject,
	     const ObjectToTreat& O1,
	     const ObjectToTreat& O2 )
{
    //put edgesRefVertex=2 if the vertex is in the domain
    //ffout(0)<<"j'initialise le front\n";

    TinyVector<3,TinyVector<2,int> > edgecut;
    const Cell* cell=&((*T).mother());
    edgecut =__determinateEdgeCut(numobject,O1,O2,T,cell);
    size_t& ref0=(*edgesRefVertex[numobject])[&(*T)(0)];
    size_t& ref1=(*edgesRefVertex[numobject])[&(*T)(1)];
    size_t& ref2=(*edgesRefVertex[numobject])[&(*T)(2)];
    if(!(ref0==2 and ref1==2 and ref2==2)) {
	TinyVector<2,int> edge0=edgecut[0];
	TinyVector<2,int> edge1=edgecut[1];
	TinyVector<2,int> edge2=edgecut[2];
	if(ref0+ref1==2 and edge0[0]==0) {
	    ref0=2;
	    ref1=2;
	}
	if(ref0+ref2==2 and edge1[0]==0) {
	    ref0=2;
	    ref2=2;
	}
	if(ref2+ref1==2 and edge2[0]==0) {
	    ref2=2;
	    ref1=2;
	}
    }
 }

void SurfaceMeshGenerator::Internals::
__createListTriangle(const TriangleCut& K,
		     const Cell* cell,
		     std::vector<Triangle>& triangleListIntersectionNew)
{
    //create triangles "include" in the triangle K
  const TinyVector<3,TinyVector<2,int> >&  edgesCut=K.edgecut;
  const TinyVector<3,size_t>& isIn=K.isInTriangle;
  const Vertex& V0=K(0);
  const Vertex& V1=K(1);
  const Vertex& V2=K(2);
   
  if(((edgesCut[0][0]+edgesCut[1][0]+edgesCut[2][0]==0 and isIn[0]+isIn[1]+isIn[2]==3) /*or isIn[0]+isIn[1]+isIn[2]==3*/)) {
//#warning Reference not set.
    __addTriangle(Triangle(V0,V1,V2,K.reference()),cell,triangleListIntersectionNew);
  } else {
    if(isIn[0]+isIn[1]+isIn[2]==1) {
      if(isIn[0]==1) {
	__createCase1(0,K,cell,triangleListIntersectionNew);
      }
      if(isIn[1]==1) {
	__createCase1(1,K,cell,triangleListIntersectionNew);
      }
      if(isIn[2]==1) {
	__createCase1(2,K,cell,triangleListIntersectionNew);
      }
    } else {
      if(isIn[0]+isIn[1]+isIn[2]==2) {
	if(isIn[0]+isIn[1]==2) {
	  __createCase2(0,K,cell,triangleListIntersectionNew);
	}
	if(isIn[0]+isIn[2]==2) {
	  __createCase2(1,K,cell,triangleListIntersectionNew);
	}
	if(isIn[1]+isIn[2]==2) {
	  __createCase2(2,K,cell,triangleListIntersectionNew);
	}
      }
    }
  }
}

void SurfaceMeshGenerator::Internals::
__createNotIn(const TriangleCut& K,const Cell* cell,
	      std::vector<Triangle>& triangleListIntersectionNew)
{
    //create triangles if only one edge is cut
    // more than 3 points intersection?
  size_t place0=0;
  if(K.edgecut[1][0]==1 and K.edgecut[1][1]==1) {
    place0=1;
  } else if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
    place0=2;
  }

  const Vertex* Pend=K.pointsIntersection[place0][1];
  #warning size TinyVector
  TinyVector<30,const Vertex*> P;
  TinyVector<30,const Triangle*> T;
  P[0]=K.pointsIntersection[place0][0];

  if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
    T[0]=(*vertexInTriangles.find(P[0])).second[0];
  } else {
    ffout(4)<<"pbs 0 existe pas\n";
  }

  size_t b=0;

  while(P[b]!=Pend and b<29) {
    if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
      TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
      if(VV[0]==P[b]) {
	if(Pend!=VV[1]) {
//#warning Reference not set.
	  __addTriangle(Triangle(*Pend,*P[b],*VV[1],K.reference()),cell,triangleListIntersectionNew);
	}
	P[b+1]=VV[1];
      } else {
	if(Pend!=VV[0]) {
//#warning Reference not set.
	  __addTriangle(Triangle(*Pend,*P[b],*VV[0],K.reference()),cell,triangleListIntersectionNew);
	}
	P[b+1]=VV[0];
      }
    } else {
      ffout(4)<<"pbs 1 existe pas\n";
      b=30;
    }
    TinyVector<2,const Triangle*> T2;
    if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
      T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
      T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
    }
    if(T2[0]==T[b]) {
      if(T2[1]==T[b]) {
	//point edge
      } else {
	T[b+1]=T2[1];
      }
    } else {
      T[b+1]=T2[0];
    }
    ++b;
  }
}

void SurfaceMeshGenerator::Internals::
__createNotIn2(const TriangleCut& K,const Cell* cell,
	       std::vector<Triangle>& triangleListIntersectionNew)
{// create triangles if 2 edges is cut
    // and more than 3 points intersection?
  size_t place0=0;
  if(K.edgecut[1][0]==1 and K.edgecut[1][1]==1) {
    place0=1;
  } else
    if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
      place0=2;
    }

  //ffout(4)<<"place = "<<place0<<"\n";
  const Vertex* Pend=K.pointsIntersection[place0][1];
  TinyVector<30,const Vertex*> P;
  TinyVector<30,const Triangle*> T;
  P[0]=K.pointsIntersection[place0][0];
  if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
    T[0]=(*vertexInTriangles.find(P[0])).second[0];
  } else {
    ffout(4)<<"pbs 0 existe pas\n";
  }

  size_t b=0;
  while(P[b]!=Pend and b<29) {
    //ffout(4)<<"------------------- b "<<b<<"\n";
    if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
      TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
      if(VV[0]==P[b]) {
	if(Pend!=VV[1]) {
//#warning Reference not set.
	  __addTriangle(Triangle(*Pend,*P[b],*VV[1],K.reference()),cell,triangleListIntersectionNew);
	  //  ffout(4)<<"1 "<<*Pend<<"\n";
	  //  ffout(4)<<*P[b]<<"\n";
	  //  ffout(4)<<*VV[1]<<"\n";
	}
	P[b+1]=VV[1];
      } else {
	if(Pend!=VV[0]) {
//#warning Reference not set.
	  __addTriangle(Triangle(*Pend,*P[b],*VV[0],K.reference()),cell,triangleListIntersectionNew);
	  //ffout(4)<<"2 "<<*Pend<<"\n";
	  //ffout(4)<<*P[b]<<"\n";
	  //ffout(4)<<*VV[0]<<"\n";
	}
	P[b+1]=VV[0];
      }
    } else {
      ffout(4)<<"pbs 1 existe pas\n";
      b=30;
    }

    TinyVector<2,const Triangle*> T2;
    if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
      T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
      T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
    } else {
      ffout(4)<<"points exisste pas \n";
      b=30;
    }
    if(K.edgecut[0][0]==1 and K.edgecut[0][1]==1) {
      if(P[b+1]==K.pointsIntersection[0][1] or P[b+1]==K.pointsIntersection[0][0]) {
	T2[0]=T[b];
	T2[1]=T[b];
      }
    } else
      if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
	if(P[b+1]==K.pointsIntersection[2][1] or P[b+1]==K.pointsIntersection[2][0]) {
	  T2[0]=T[b];
	  T2[1]=T[b];
	}
      }
    if(T2[0]==T[b]) {
      if(T2[1]==T[b]) {
	//point edge
	//ffout(4)<<"here\n";
	if(K.edgecut[0][0]==1 and K.edgecut[0][1]==1) {
	  //ffout(4)<<"here2\n";
	  if(P[b+1]==K.pointsIntersection[0][1]) {
//#warning Reference not set.
	    __addTriangle(Triangle(*Pend,*P[b+1],*K.pointsIntersection[0][0],
			    K.reference()),cell,triangleListIntersectionNew);
	    P[b+1]=K.pointsIntersection[0][0];			
	    if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
	      T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
	      T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	    }
	    T[b+1]=T2[0];
	  } else
	    if(P[b+1]==K.pointsIntersection[0][0]){
//#warning Reference not set.
	      __addTriangle(Triangle(*Pend,*P[b+1],*K.pointsIntersection[0][1],
			      K.reference()),cell,triangleListIntersectionNew);
	      P[b+1]=K.pointsIntersection[0][1];
	      if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
		T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
		T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	      }	else {
		ffout(4)<<"le tr e pas\n";
	      }
	      T[b+1]=T2[0];
	    } else
	      if(P[b+1]!=Pend) {
		ffout(4)<<"point pas sur edge trou???? \n";
		ffout(4)<<*P[b+1]<<"\n";
		ffout(4)<<*Pend<<"\n";
		P[b+1]=Pend;
	      }
	} else {
	  if(K.edgecut[2][0]==1 and K.edgecut[2][1]==1) {
	    //ffout(4)<<"here3\n";
	    if(P[b+1]==K.pointsIntersection[2][1]) {
//#warning Reference not set.
	      __addTriangle(Triangle(*Pend,*P[b+1],*K.pointsIntersection[2][0],
			      K.reference()),cell,triangleListIntersectionNew);
	      P[b+1]=K.pointsIntersection[2][0];
	      if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
		T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
		T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
	      }
	      T[b+1]=T2[0];
	    } else {
	      if(P[b+1]==K.pointsIntersection[2][0]){
//#warning Reference not set.
		__addTriangle(Triangle(*Pend,*P[b+1],*K.pointsIntersection[2][1],
			 K.reference()),cell,triangleListIntersectionNew);
		P[b+1]=K.pointsIntersection[2][1];
		if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
		  T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
		  T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
		}
		T[b+1]=T2[0];
	      }
	    }
	  } else {
	    ffout(4)<<"pas trouve l'egde et le point\n";
	  }
	}
      } else {
	T[b+1]=T2[1];
      }
    } else {
      T[b+1]=T2[0];
    }
    ++b;
  }
}

void SurfaceMeshGenerator::Internals::
__createByEdges(const TriangleCut& K,const Cell* cell,
		std::vector<Triangle>& triangleListIntersectionNew)
{
    //createtriangles if one point is in Triangle
    // and two or 3? edges are cuts
  size_t in0=0,place0=0,place1=1,place2=2;

  if(K.isInTriangle[1]==1) {
    in0=1;
    place1=2;
    place2=1;
  } else {
    if(K.isInTriangle[2]==1) {
      in0=2;
      place0=1;
      place1=2;
      place2=0;
    }
  }

  const Vertex* Pend=K.pointsIntersection[place1][0];
  #warning size of Tiny
  TinyVector<30,const Vertex*> P;
  TinyVector<30,const Triangle*> T;
  P[0]=K.pointsIntersection[place0][0];
  if(vertexInTriangles.find(P[0])!=vertexInTriangles.end()) {
    T[0]=(*vertexInTriangles.find(P[0])).second[0];
  } else {
    ffout(4)<<"pbs 0 existe pas\n";
  }

  size_t b=0;
  while(P[b]!=Pend and b<29) {
    if(triangleWithVertex.find(T[b])!=triangleWithVertex.end()) {
      TinyVector<2,const Vertex*> VV=(*triangleWithVertex.find(T[b])).second;
      if(VV[0]==P[b]) {
	if(VV[1]==P[b]) {
	  ffout(4)<<"b ="<<b<<" egal\n";
	  if(K.pointsIntersection[place2][0]==P[b]) {
	    P[b+1]=K.pointsIntersection[place2][1];
//#warning Reference not set.
	    __addTriangle(Triangle(K(in0),*P[b],*P[b+1],K.reference()),cell,triangleListIntersectionNew);
	  } else {
	    if(K.pointsIntersection[place2][1]==P[b]){
	      P[b+1]=K.pointsIntersection[place2][0];
//#warning Reference not set.
	      __addTriangle(Triangle(K(in0),*P[b],*P[b+1],K.reference()),cell,triangleListIntersectionNew);
	    } else {
	      ffout(4)<<"pbs pbs\n";
	      ffout(4)<<*P[b]<<"\n";
	      P[b+1]=K.pointsIntersection[place2][1];
	      //std::exit(0);
	    }
	  }
	} else {
//#warning Reference not set.
	  __addTriangle(Triangle(K(in0),*P[b],*VV[1],K.reference()),cell,triangleListIntersectionNew);
	  P[b+1]=VV[1];
	}
      } else {
//#warning Reference not set.
	__addTriangle(Triangle(K(in0),*P[b],*VV[0],K.reference()),cell,triangleListIntersectionNew);
	P[b+1]=VV[0];
      }
    } else {
      ffout(4)<<"pbs 1 existe pas\n";
      b=30;
    }
    TinyVector<2,const Triangle*> T2;

    if(vertexInTriangles.find(P[b+1])!=vertexInTriangles.end()) {
      T2[0]=(*vertexInTriangles.find(P[b+1])).second[0];
      T2[1]=(*vertexInTriangles.find(P[b+1])).second[1];
    } else {
      ffout(4)<<"pbs tr existe pas\n";
      b=30;
    }

    if(T2[0]==T[b] and T2[1]==T[b]) {
      // ffout(4)<<"here0\n";
      //point edge
      if(P[b+1]!=Pend) {
	if(K.pointsIntersection[place2][0]==P[b+1]) {
	  const Vertex* A=K.pointsIntersection[place2][1];
//#warning Reference not set.
	  __addTriangle(Triangle(K(in0),*P[b+1],*A,K.reference()),cell,triangleListIntersectionNew);
	  if(vertexInTriangles.find(A)!=vertexInTriangles.end()) {
	    T[b+1]=(*vertexInTriangles.find(A)).second[0];
	    P[b+1]=A;
	  }
	} else {
	  const Vertex* A=K.pointsIntersection[place2][0];
//#warning Reference not set.
	  __addTriangle(Triangle(K(in0),*P[b+1],*A,K.reference()),cell,triangleListIntersectionNew);
	  if(vertexInTriangles.find(A)!=vertexInTriangles.end()) {
	    T[b+1]=(*vertexInTriangles.find(A)).second[0];
	    P[b+1]=A;
	  }
	}
      }
    } else {
      if(T2[0]==T[b]) {
	T[b+1]=T2[1];
      } else {
	T[b+1]=T2[0];
      }
    }
    ++b;
  }
}

void SurfaceMeshGenerator::Internals::__3pointsintersection(const TriangleCut& K,const Cell* cell,
							    std::vector<Triangle>& triangleListIntersectionNew)
{
    TinyVector<3,const Vertex*> V;
    size_t num=0;
    for(std::map<const Vertex*,TinyVector<2,const Triangle*> >::iterator
	it=vertexInTriangles.begin() ; it!=vertexInTriangles.end() ; ++it , ++num) {
	V[num]=(*it).first;
    }
    if(V[0]!=V[1] and V[1]!=V[2] and V[2]!=V[0]) {
	__addTriangle(Triangle(*V[0],*V[1],*V[2],K.reference()),cell,triangleListIntersectionNew);
	ffout(4)<<"on comble le trou\n"<<std::flush;
    } else {
	ffout(4)<<"----- deux inter =\n";
	ffout(4)<<V[0]<<"\n";
	ffout(4)<<V[1]<<"\n";
	ffout(4)<<V[2]<<"\n";
    }
}
template <typename booleanTest>
void SurfaceMeshGenerator::Internals::
__createTrianglesIntersection(const size_t numobject,
			      const ObjectToTreat& O1,
			      const ObjectToTreat& O2,
			      const std::set<const Cell*>& toTreatHexahedra,
			      std::vector<Triangle>& triangleListIntersectionNew,
			      PIntersection& listVertexIntersectionNew)
{
    //build mesh of object O1 (which is intersected with O2)

    size_t nbcell=(*O1.trianglelist).size();
    SurfaceMeshOfTriangles surfmesh(nbcell);
    __constructionFinalMesh(O1,surfmesh);
    Connectivity<Triangle> connect(nbcell);
    ConnectivityBuilder<SurfaceMeshOfTriangles> C(surfmesh,connect);
  //ffout(4)<<"numero "<<numobject<<" "<<objectNumber<<"\n"<<std::flush;
  size_t objectNumber=0;
  if(numobject==0)
    objectNumber=1;
  MapCellTriangle hexaToTriangle0=*(O1.hexalist);

  std::set<const Cell*> hexaList1;
  std::set<const Cell*> hexaListIn;

  for (MapCellTriangle::const_iterator i=(*O1.hexalist).begin(); i!= (*O1.hexalist).end(); ++i) {
    hexaList1.insert((*i).first);
  }

  std::set_difference (hexaList1.begin(), hexaList1.end(),
		       toTreatHexahedra.begin(), toTreatHexahedra.end(),
		       inserter(hexaListIn, hexaListIn.begin()));
  
  
  for (std::set<const Cell*>::iterator icell = hexaListIn.begin(); icell != hexaListIn.end(); ++icell) {
    Cell& C = const_cast<Cell&>(*(*icell));
    for (size_t i=0; i<C.numberOfVertices(); ++i) {
      C(i).reference() = ((*O1.shape()).inside(C(i))?1:0)
	+ ((*O2.shape()).inside(C(i))?1:0);
    }

    size_t ref;
    if (booleanTest::compute(C)) {
      ref=2;
    } else {
      ref=0;
    }

    MapCellTriangle::iterator it0=hexaToTriangle0.find(*icell);
    
    if(it0!=hexaToTriangle0.end()) {
      std::list<Triangle*> listTriangle0=(*it0).second;

      for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	  jt0!=listTriangle0.end() ; ++jt0) {

	Triangle& T = (*(*jt0));
	for (size_t n=0; n<3; ++n) {
	  (*edgesRefVertex[numobject])[&T(n)]=ref;
	}

	if((*edgesRefVertex[numobject])[&T(0)]==2
	   and (*edgesRefVertex[numobject])[&T(1)]==2
	   and (*edgesRefVertex[numobject])[&T(2)]==2) {
	  __addTriangle(T, &T.mother(),triangleListIntersectionNew);
	    //put ref 2 for points of surfmesh
	    const Vertex* P0=(*listOfVertexMesh.find(&T(0))).second;
	    const Vertex* P1=(*listOfVertexMesh.find(&T(1))).second;
	    const Vertex* P2=(*listOfVertexMesh.find(&T(2))).second;
	    (*edgesRefVertex[numobject])[P0]=2;
	    (*edgesRefVertex[numobject])[P1]=2;
	    (*edgesRefVertex[numobject])[P2]=2;
	}
      }
    }
  }

  __putRefByFront(numobject,O1,O2,surfmesh,connect,toTreatHexahedra);
  
  size_t nbinters=listVertexIntersectionNew.size();
  ffout(4)<<"size listVertexIntersectionNew "<<nbinters<<"\n"<<std::flush;
  
  for(std::set<const Cell*>::iterator i=toTreatHexahedra.begin();
      i!=toTreatHexahedra.end() ; ++i) {
    MapCellTriangle::iterator it0=hexaToTriangle0.find(*i);
    
    if(it0!=hexaToTriangle0.end()) {
      std::list<Triangle*> listTriangle0=(*it0).second;
      for(std::list<Triangle*>::iterator jt0=listTriangle0.begin() ;
	  jt0!=listTriangle0.end() ; ++jt0) {
	const Triangle* T=(*jt0);
	const Vertex& V0 = (*T)(0);
	const Vertex& V1 = (*T)(1);
	const Vertex& V2 = (*T)(2);
	TriangleCut K(V0,V1,V2,numobject,objectNumber);
	K.reference()=(*T).reference();
	triangleWithVertex.clear();
	vertexInTriangles.clear();
	
	__createLocalListIntersection(objectNumber,O2,T,K,*i);
	
	const Vertex* P0=(*listOfVertexMesh.find(&K(0))).second;
	const Vertex* P1=(*listOfVertexMesh.find(&K(1))).second;
	const Vertex* P2=(*listOfVertexMesh.find(&K(2))).second;
	(*edgesRefVertex[numobject])[&K(0)]=(*edgesRefVertex[numobject])[P0];
	(*edgesRefVertex[numobject])[&K(1)]=(*edgesRefVertex[numobject])[P1];
	(*edgesRefVertex[numobject])[&K(2)]=(*edgesRefVertex[numobject])[P2];
	for(size_t k=0 ; k<3 ; ++k) {
	if((*edgesRefVertex[numobject])[&K(k)]==2) {
	    K.isInTriangle[k]=1;
	} else {
	    K.isInTriangle[k]=0;
	}
	}
	
	
///////////////////////creation des triangles//////////////////////////////
	size_t numberVertexInDomain=K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2];
	switch (numberVertexInDomain) {
       	case 0: {
	  if(K.edgecut[0]+K.edgecut[1]+K.edgecut[2]==3 and vertexInTriangles.size()<3) {
	    ffout(4)<<"tous les points d'inter ne sont pas dans la liste\n";
	    __casePinterNotInList(K,*i, triangleListIntersectionNew);
	    std::exit(1);
	  } else if(K.edgecut[0]+K.edgecut[1]+K.edgecut[2]!=0) {
	    if(vertexInTriangles.size()==3) {
	      //there are 3 points intersection so we create a triangle
		__3pointsintersection(K,*i,triangleListIntersectionNew);
	    } else {
		size_t numberEdgesCut=K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0];
	      if(vertexInTriangles.size()>3 and numberEdgesCut==1){
		//one edge cut but twice
		ffout(4)<<"createNotIn\n";
		//POUR STEPH : createNotIn peut generer des tr plats
		__createNotIn(K,*i, triangleListIntersectionNew);
	      } else {
		if(vertexInTriangles.size()>3 and numberEdgesCut==2) {
		  //two edge cut but twice
		  ffout(4)<<"createNotIn2\n";
		  __createNotIn2(K,*i, triangleListIntersectionNew);
		} else {
		  if(K.edgecut[0]!=0) {
		    if(K.pointsIntersection[0][0]==&V0
		       or K.pointsIntersection[0][0]==&V1
		       or K.pointsIntersection[0][0]==&V2 or vertexInTriangles.size()==1) {
		      // ffout(4)<<"**********normal\n";
		    } else {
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
			   ffout(4)<<"hhhhhhhh\n";
			    ffout(4)<<K(0)<<"\n";
			    ffout(4)<<K(1)<<"\n";
			    ffout(4)<<K(2)<<"\n";
			  __createNotIn2(K,*i,triangleListIntersectionNew);
			} else {
			  if(vertexInTriangles.size()>3 and
			     K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==1) {
			    ffout(4)<<"case\n";
			    __createNotIn(K,*i,triangleListIntersectionNew);
			  }
			}
		      } else {
			if(vertexInTriangles.size()>=3) {
			  ffout(4)<<"triangle cut but outside1\n";
			  ffout(4)<<V0<<"\n";
			  ffout(4)<<V1<<"\n";
			  ffout(4)<<V2<<"\n";
			  ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
			}
		      }
		    }
		  } else {
		    if(K.edgecut[1]!=0) {
		      if(K.pointsIntersection[1][0]==&V0
			 or K.pointsIntersection[1][0]==&V1
			 or K.pointsIntersection[1][0]==&V2 or vertexInTriangles.size()<3) {
			//  ffout(4)<<"**********normal\n";
		      } else {
			ffout(4)<<"triangle cut but outside2\n";
			ffout(4)<<V0<<"\n";
			ffout(4)<<V1<<"\n";
			ffout(4)<<V2<<"\n";
			ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
		      }
		    } else {
		      if(K.edgecut[2]!=0) {
			if(K.pointsIntersection[2][0]==&V0
			   or K.pointsIntersection[2][0]==&V1
			   or K.pointsIntersection[2][0]==&V2 or vertexInTriangles.size()<3) {
			  //ffout(4)<<"**********normal\n";
			} else {
			  ffout(4)<<"triangle cut but outside3\n";
			  ffout(4)<<V0<<"\n";
			  ffout(4)<<V1<<"\n";
			  ffout(4)<<V2<<"\n";
			  ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
			}
		      }
		    }
		  }
		}
	      }
	    } 
	  }   
	  break;  
	} 
	case 1: {
	  if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3) {
	    if(K.pointsIntersection[0][0]!=K.pointsIntersection[1][0]
	       and K.pointsIntersection[1][0]!=K.pointsIntersection[2][0]
     	        and K.pointsIntersection[2][0]!=K.pointsIntersection[0][0]) {
     	         ffout(4)<<"---------------- 3 edge cut \n";
     	        __createByEdges(K,*i,triangleListIntersectionNew);
	    } else {
		__createListTriangle(K,*i,triangleListIntersectionNew);
	    }
	  } else {
	      __createListTriangle(K,*i,triangleListIntersectionNew);
	  }
	  break;
	}
        case 2: {
	     __createListTriangle(K,*i,triangleListIntersectionNew);
	  break;
	}
        case 3: {
	    if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==0) {
	      __addTriangle(*T,*i,triangleListIntersectionNew);
	    } else {
		if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3) {
		    ffout(4)<<"cas a traiter-------------\n";
		} else {
		    ffout(4)<<K.edgecut[0][0]<<" "<<K.edgecut[1][0]<<" "<<K.edgecut[2][0]<<"\n";
		    ffout(4)<<"cas pas traite\n";
		}
	    }
	  break;
	}
	}
	

//////////////////////////////////////////////////////////////////////////
//	// K.isInTriangle[i] vaut 1 si le point est a garder pour construire le maillage 0 sinon.
//	// K.edgecut[i] vaut 1 si l'arete est coupee
//	if(K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==0
//	   and K.edgecut[0]+K.edgecut[1]+K.edgecut[2]==3 and vertexInTriangles.size()<3) {
//	    // K is outside but the 3 edges are cut "and there are less than 3 points in K"
//
//	  // On ne peut normalement pas se trouver ICI.
//	  ffout(4)<<"tous les points d'inter ne sont pas dans la liste\n";
//	  __casePinterNotInList(K,*i, triangleListIntersectionNew);
//	  std::exit(1);
//	}
//
//	if(K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==0
//	   and K.edgecut[0]+K.edgecut[1]+K.edgecut[2]!=0) {
//	    //K is outside 
//	  if(vertexInTriangles.size()==3) {
//	      //there are 3 points intersection
//	    TinyVector<3,const Vertex*> V;
//	    size_t num=0;
//	    for(std::map<const Vertex*,TinyVector<2,const Triangle*> >::iterator
//		  it=vertexInTriangles.begin() ; it!=vertexInTriangles.end() ; ++it , ++num) {
//	      V[num]=(*it).first;
//	    }
//	    if(V[0]!=V[1] and V[1]!=V[2] and V[2]!=V[0]) {
//#warning Reference not set.
//	      __addTriangle(Triangle(*V[0],*V[1],*V[2],(*T).reference()),*i,triangleListIntersectionNew);
//	      ffout(4)<<"on comble le trou\n"<<std::flush;
//	    } else {
//	      ffout(4)<<"----- deux inter =\n";
//	      ffout(4)<<V[0]<<"\n";
//	      ffout(4)<<V[1]<<"\n";
//	      ffout(4)<<V[2]<<"\n";
//	    }
//	  } else {
//	    if(vertexInTriangles.size()>3 and
//	       K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==1){
//	      //one edge cut but twice
//	      ffout(4)<<"createNotIn\n";
//	      //POUR STEPH : createNotIn peut generer des tr plats
//	      __createNotIn(K,*i, triangleListIntersectionNew);
//	    } else {
//	      if(vertexInTriangles.size()>3 and
//		 K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==2) {
//	      //two edge cut but twice
//	      ffout(4)<<"createNotIn2\n";
//	      __createNotIn2(K,*i, triangleListIntersectionNew);
//	      } else {
//		if(K.edgecut[0]!=0) {
//		  if(K.pointsIntersection[0][0]==&V0
//		     or K.pointsIntersection[0][0]==&V1
//		     or K.pointsIntersection[0][0]==&V2 or vertexInTriangles.size()==1) {
//		    // ffout(4)<<"**********normal\n";
//		  } else {
//		    if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3
//		       and K.edgecut[0][1]+K.edgecut[1][1]+K.edgecut[2][1]==3) {
//		      if(K.pointsIntersection[0][1]==K.pointsIntersection[0][0]) {
//			K.edgecut[0][0]=0;
//			K.edgecut[0][1]=0;
//		      }
//		      if(K.pointsIntersection[1][1]==K.pointsIntersection[1][0]) {
//			K.edgecut[1][0]=0;
//			K.edgecut[1][1]=0;
//		      }
//		      if(K.pointsIntersection[2][1]==K.pointsIntersection[2][0]) {
//			K.edgecut[2][0]=0;
//			K.edgecut[2][1]=0;
//		      }
//		      if(vertexInTriangles.size()>3 and
//			 K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==2){
//			ffout(4)<<"hhhhhhhh\n";
//			__createNotIn2(K,*i,triangleListIntersectionNew);
//		      } else {
//			if(vertexInTriangles.size()>3 and
//			   K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==1) {
//			  ffout(4)<<"case\n";
//			  __createNotIn(K,*i,triangleListIntersectionNew);
//			}
//		      }
//		    } else {
//		      if(vertexInTriangles.size()>=3) {
//			ffout(4)<<"triangle cut but outside1\n";
//			ffout(4)<<V0<<"\n";
//			ffout(4)<<V1<<"\n";
//			ffout(4)<<V2<<"\n";
//			ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
//		      }
//		    }
//		  }
//		} else {
//		  if(K.edgecut[1]!=0) {
//		    if(K.pointsIntersection[1][0]==&V0
//		       or K.pointsIntersection[1][0]==&V1
//		       or K.pointsIntersection[1][0]==&V2 or vertexInTriangles.size()<3) {
//		      //  ffout(4)<<"**********normal\n";
//		    } else {
//		      ffout(4)<<"triangle cut but outside2\n";
//		      ffout(4)<<V0<<"\n";
//		      ffout(4)<<V1<<"\n";
//		      ffout(4)<<V2<<"\n";
//		      ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
//		    }
//		  } else {
//		    if(K.edgecut[2]!=0) {
//		      if(K.pointsIntersection[2][0]==&V0
//			 or K.pointsIntersection[2][0]==&V1
//			 or K.pointsIntersection[2][0]==&V2 or vertexInTriangles.size()<3) {
//			//ffout(4)<<"**********normal\n";
//		      } else {
//			ffout(4)<<"triangle cut but outside3\n";
//			ffout(4)<<V0<<"\n";
//			ffout(4)<<V1<<"\n";
//			ffout(4)<<V2<<"\n";
//			ffout(4)<<"nb points inter "<<vertexInTriangles.size()<<"\n";
//		      }
//		    }
//		  }
//		}
//	      }
//	    }
//	  }
//	}
//	if(K.edgecut[0][0]+K.edgecut[1][0]+K.edgecut[2][0]==3
//	   and K.isInTriangle[0]+K.isInTriangle[1]+K.isInTriangle[2]==1) {
//	  if(K.pointsIntersection[0][0]!=K.pointsIntersection[1][0]
//	     and K.pointsIntersection[1][0]!=K.pointsIntersection[2][0]
//	     and K.pointsIntersection[2][0]!=K.pointsIntersection[0][0]) {
//	    ffout(4)<<"---------------- 3 edge cut \n";
//	    __createByEdges(K,*i,triangleListIntersectionNew);
//	  } else {
//	    __createListTriangle(K,*i,triangleListIntersectionNew);
//	  }
//	} else {
//	  if(nbinters!=0) {
//	    __createListTriangle(K,*i,triangleListIntersectionNew);
//	  } else {
//	    //ffout(4)<<"j ajoute le tr car pas d'intersection dans les 2 listes\n";
//#warning Reference not set.
//	    __addTriangle(Triangle(V0,V1,V2,(*T).reference()),*i,triangleListIntersectionNew);
//	  }
//	}
//      }
    }
  }
}
    (*edgesRefVertex[numobject]).clear();
    listOfVertexMesh.clear();
    listOfTriangleMeshFront.clear();
}

bool SurfaceMeshGenerator::Internals::
__createTriangleSurface(VerticesList& verticesListes,
			EdgePairList& localTriangleList,
			EdgesRef& edgesRef,
			const Shape& S ,
			std::vector<const Edge*>& cutEdges,
			const Cell& currentCell,
			MotherCellList& cellList)
{
  bool jobDone=true;
  switch (cutEdges.size()) {
  case 3: {
    //! Stores the Edges on which the vertex will be computed.
	    
    for (size_t i=0; i<cutEdges.size(); ++i) {
      TinyVector<3> V=__splitEdge(*cutEdges[i], S);
      verticesListes[*cutEdges[i]]
	=  new Vertex(V);
      edgesRef[*cutEdges[i]] = 1;
    }
    
    //! Addes a triangle to the list.
    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
    cellList.push_front(&currentCell);

    std::vector<TinyVector<3> > V(cutEdges.size());
    for(size_t i=0; i<cutEdges.size(); ++i) {
      const Edge& e = *cutEdges[i];
      if(e(0).reference() == 1) {
	V[i] = (e(0) - e(1));
      } else {
	V[i] = (e(1) - e(0));
      }
    }

    if ((V[0]^V[1])*V[2] < 0) {
      std::swap(cutEdges[1], cutEdges[2]);
    }

    //! Sets the triangle vertices (actually just store the edge where it lives).
    SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
      = localTriangleList.begin();

    for(size_t i=0; i<cutEdges.size(); ++i) {
      (*currentTriangle)[i] = (Edge::Pair)(*cutEdges[i]);
    }

    break;
  }

  case 4: {
    for (size_t i=0; i<4; ++i) {
      TinyVector<3> V=__splitEdge(*cutEdges[i], S);
      verticesListes[*cutEdges[i]]
	=  new Vertex(V);
      edgesRef[*cutEdges[i]] = 1;
    }
    
    //! Orders the Edges using a map !
    std::map<Edge::Pair, const Edge*> cutEdgesMap;
    for(size_t ie=0; ie<cutEdges.size(); ++ie) {
      cutEdgesMap[(Edge::Pair)*(cutEdges[ie])] = (cutEdges[ie]);
    }

    //! Addes a triangle to the list.
    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
    cellList.push_front(&currentCell);

    std::vector<TinyVector<3> > V(cutEdges.size());
    std::map<Edge::Pair, const Edge*>::iterator currentCutEdge=cutEdgesMap.begin();
    for (size_t i=0; i<V.size(); ++i) {
      const Edge& e = *(*currentCutEdge).second;
      if(e(0).reference() == 1) {
	V[i] = (e(0) - e(1));
      }	else {
	V[i] = (e(1) - e(0));
      }
      ++currentCutEdge;
    }

    bool swapEdge = ((V[0]^V[1])*V[2] > 0);

    //! Sets the triangle vertices (actually just store the edge where it lives).
    SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
      = localTriangleList.begin();

    currentCutEdge = cutEdgesMap.begin();
    if (!swapEdge) {
      for(size_t i=0; i<3; ++i) {
	(*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
	++currentCutEdge;
      }
    } else {
      for(int i=2; i>=0; --i) {
	(*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
	++currentCutEdge;
      }
    }

    //! Addes a triangle to the list.
    localTriangleList.push_front(TinyVector<3,Edge::Pair>());
    cellList.push_front(&currentCell);

    currentTriangle = localTriangleList.begin();

    //! Sets the triangle vertices (actually just store the edge where it lives).
    currentCutEdge = cutEdgesMap.begin();
    if (!swapEdge) {
      for(int i=2; i>=0; --i) {
	++currentCutEdge;
	(*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
      }
    } else {
      for(size_t i=0; i<3; ++i) {
	++currentCutEdge;
	(*currentTriangle)[i] = (Edge::Pair)(currentCutEdge->first);
      }
    }
    break;
  }
  case 1:
  case 2: {
    //jobDone = false;
    break;
  }
  }

  return jobDone;
}

void SurfaceMeshGenerator::Internals::
__createSurface(Structured3DMesh& SMesh,
		const Shape& S,
		EdgePairList& triangleListes,
		EdgePairList& localTriangleListesEdges,
		VerticesList& verticesListes,
		EdgesRef& edgesRef,
		MotherCellList& cellListObject)
{
  EdgePairList localTriangleList;

  for (size_t i = 0; i<SMesh.nbEdges(); i++) {
    Edge& e = SMesh.edge(i);
#warning THIS TEST IS NOT ENOUGH! THINK TO THE BORDER!
    if(e(0).reference() != e(1).reference()) {
      verticesListes[e] = new Vertex(__splitEdge(e, S));
      edgesRef[e] = 1;
    }
  }
    
  if (verticesListes.size()==0) {

    fferr(2) << __FILE__ << ':' << __LINE__ << ": "
	     << "meshing object " << S << " a problem occured ...\n"
	     << "Check that:\n"
	     << "- the object is not to small compare to the background mesh\n"
	     << "- the object intersectes the background mesh\n\n";
    std::exit(1);
  }

  for (size_t icell=0; icell<SMesh.shape().nx()-1; ++icell) {
    for (size_t jcell=0; jcell<SMesh.shape().ny()-1; ++jcell) {
      for (size_t kcell=0; kcell<SMesh.shape().nz()-1; ++kcell) {
	bool intersected = false;

	MotherCellList cellList;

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
	  if (verticesListes.count(e) > 0) {
	    intersected = true;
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
		if (e(0).reference() != e(1).reference()) {
		  e.reference() = 1;
		  edgesRef[e] = 1;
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
	      if (edgesRef.find(e) != edgesRef.end()) {
		cutEdges.push_back(&e);
	      }
	    }
	    
	    bool jobDone2=__createTriangleSurface(verticesListes,
						  localTriangleList,
						  edgesRef,
						  S, cutEdges,
						  currentCell,
						  cellList);
	    if(!(jobDone2)) {
		jobDone=jobDone2;
	    }
	  }
	    
	  if(jobDone) {
	    SurfaceMeshGenerator::Internals::MotherCellList::iterator itcell
	      =cellList.begin();
	    for (SurfaceMeshGenerator::Internals::EdgePairList::iterator t
		   = localTriangleList.begin();
		 t != localTriangleList.end(); ++t) {
	      triangleListes.push_front(*t);
	      cellListObject.push_front(*itcell);
	      ++itcell;
	    }
	  } else {
	      ffout(4)<<"------jobDone false\n";
	    SurfaceMeshGenerator::Internals::MotherCellList::iterator itcell
	      =cellList.begin();
	    for (EdgePairList::iterator t = localTriangleList.begin();
		 t != localTriangleList.end(); ++t) {
	      triangleListes.push_front(*t);
	      cellListObject.push_front(*itcell);
	      ++itcell;
	    }
	  }
	  localTriangleList.clear();
	}
      }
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

  const Scene& scene =Omega.scene();

#warning SHOULD EXTRACT sub-meshes from here.
  for(POVRayReferences::iterator povRef = povRefList.begin();
      povRef!= povRefList.end(); ++povRef) {
    for (size_t i=0; i<scene.nbObjects(); ++i) {
      const Object& O = scene.object(i);
      if (O.reference() == povRef->first) {

	SurfaceMeshOfTriangles* surfMesh
	  = new SurfaceMeshOfTriangles;

	this->generateSurfacicMesh(Omega,
				   *surfMesh,
				   dynamic_cast<Structured3DMesh&>(M));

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
	  if(bs.structMesh(k)) {
	    bcMeshAssociation.addPDEBoundaryConditionAndMesh(i,&BC,&SMesh.surfaceMeshOfQuadrangles(k));
	  }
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
	fferr(0) << '\n' << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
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
	fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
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
	fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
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
	       size_t n0,size_t n1);

void plothexa(size_t ncase,std::set<const Cell*>& cuttedHexahedra);

void SurfaceMeshGenerator::Internals::
__generateMesh(const Domain& omega,
	       Structured3DMesh& SMesh,
	       const Object& object, const size_t& level,
	       std::stack<ReferenceCounting<ObjectToTreat> >& objectStack)
{
  switch ((*object.shape()).type()) {
  case Shape::union_: {
    const Union& U = static_cast<const Union&>(*(object.shape()));

    size_t j=0;
    for (Union::const_iterator i = U.begin();
	 i != U.end(); ++i,++j) {
      __generateMesh(omega, SMesh,(*(*i)), level+1, objectStack);
      if (j>0) {
	// get first object of the intersection
	ReferenceCounting<ObjectToTreat> O1 = objectStack.top();
	objectStack.pop();

	// get second object of the intersection
	ReferenceCounting<ObjectToTreat> O2 = objectStack.top();
	objectStack.pop();

	ReferenceCounting<ObjectToTreat> O0 = new ObjectToTreat();
	__operationBoolean<UnionTest>(*O0,*O1, *O2);

	// Set shape function
	if (j == 1) { // create an union shape
	  Union* u = new Union();
	  u->push_back(new Object((*O1).shape()));
	  u->push_back(new Object((*O2).shape()));
	  (*O0).setShape(u);
	} else { //use the union shape contained in O2
	  Union& u = dynamic_cast<Union&>(*(*O2).shape());
	  u.push_back(new Object((*O1).shape()));
	  (*O0).setShape((*O2).shape());
	}

	objectStack.push(O0);
      }
    }
    break;
  }
  case Shape::intersection: {
    const Intersection& I = static_cast<const Intersection&>(*(object.shape()));

    size_t j=0;
    for(Intersection::const_iterator i = I.begin();
	i != I.end(); ++i,++j) {
      __generateMesh(omega, SMesh,(*(*i)), level+1, objectStack);
      if (j>0) {
	// get first object of the intersection
	ReferenceCounting<ObjectToTreat> O1 = objectStack.top();
	objectStack.pop();

	// get second object of the intersection
	ReferenceCounting<ObjectToTreat> O2 = objectStack.top();
	objectStack.pop();

	ReferenceCounting<ObjectToTreat> O0 = new ObjectToTreat();
	__operationBoolean<IntersectionTest>(*O0,*O1, *O2);

	if (j == 1) { // create an intersection shape
	  Intersection* newI = new Intersection();
	  newI->push_back(new Object((*O1).shape()));
	  newI->push_back(new Object((*O2).shape()));
	  (*O0).setShape(newI);
	} else { //use the intersection shape contained in O2
	  Intersection& newI = dynamic_cast<Intersection&>(*(*O2).shape());
	  newI.push_back(new Object((*O1).shape()));
	  (*O0).setShape((*O2).shape());
	}
	objectStack.push(O0);
      }
    }
    break;
  }
  case Shape::difference: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
    break;
  }
  case Shape::not_: {
    const Object& notObject = *(static_cast<const Not&>(*object.shape()).object());
    __generateMesh(omega, SMesh, notObject,
		   level+1, objectStack);

    ObjectToTreat& o = (*objectStack.top());
    ReferenceCounting<Shape> s = o.shape();
    o.setShape(new Not(new Object(s)));

    break;
  }
  default: {
    ReferenceCounting<ObjectToTreat> o = new ObjectToTreat();
    (*o).setShape(object.shape());
    __marchingTetrahedra(SMesh, *o, 0);

    objectStack.push(o);
    ffout(4) << "Marching cube sur " << objectStack.top() << '\n';
  }
  }

  ObjectToTreat& o = (*objectStack.top());
  if(object.hasReference()) {
    const size_t ref = omega.reference(object.reference());
    for (size_t i=0; i<(*o.trianglelist).size(); ++i) {
      Triangle& t = (*o.trianglelist)[i];
      t.reference()=ref;
    }
  }
}

ReferenceCounting<Vector<Triangle> >
SurfaceMeshGenerator::Internals::
__marchingTetrahedra(Structured3DMesh& SMesh,
		     ObjectToTreat& O,
		     size_t nobject)
{
  EdgePairList triangleListes;
  EdgePairList localTriangleListesEdges;
  VerticesList verticesListes;
  EdgesRef edgesRef;
  MotherCellList cellListObject;

  SMesh.createReferences(*(O.shape()));

  __createSurface(SMesh, *(O.shape()), triangleListes, localTriangleListesEdges,
		  verticesListes, edgesRef, cellListObject);

  __dataStructureConvertion(O, triangleListes, verticesListes, cellListObject);
  return 0;
}

/*! Generates a surfacic mesh using only characteristic function of an object
  and the Structured 3D Mesh.

  \warning Implementation could be improved and function size reduced.
*/
void SurfaceMeshGenerator::
generateSurfacicMesh(const Domain& omega,
		     SurfaceMeshOfTriangles& s_mesh,
		     Structured3DMesh& SMesh)
{
  typedef std::map<TinyVector<3>, Object*> ObjectReferences;

  const Object& object = omega.object();
  const Scene& scene = omega.scene();

  (*__internals).edgesRefVertex.resize(scene.nbObjects());

  for(size_t no=0 ; no<scene.nbObjects() ; ++no) {
    (*__internals).edgesRefVertex[no] = new std::map<const Vertex*,size_t> ;
  }

  std::stack<ReferenceCounting<SurfaceMeshGenerator::Internals::ObjectToTreat> > objectStack;
  (*__internals).__generateMesh(omega, SMesh,object, 0, objectStack);

  SurfaceMeshGenerator::Internals::ObjectToTreat& o = (*objectStack.top());
  std::set<int> refset;
  for (size_t i=0; i<(*o.trianglelist).size(); ++i) {
    const Triangle& t = (*o.trianglelist)[i];
    refset.insert(t.reference());
  }

  ffout(0) << "Sets " << refset.size() << " References\n";

  //construction of s_mesh
  (*__internals).__constructionFinalMesh((*objectStack.top()),
					 s_mesh);

  int n0=0, n1=0;

#warning REMOVE THIS CALL
  std::set<const Cell*> toTreatHexahedra;
  plotmedit(scene.nbObjects(), s_mesh, toTreatHexahedra, n0, n1);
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
       i != cuttedHexahedra.end(); ++i) {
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
	       size_t n0,size_t n1)
{
  // **********************************************************************

  std::ofstream sortie("intersection.mesh");
     
  sortie<<"MeshVersionFormatted 1"<<" \n";
  sortie<<" \n";
  sortie<<"Dimension"<<" \n";
  sortie<<"3"<<" \n";
  sortie<<" \n";
  sortie<<"Vertices"<<" \n";
  sortie<<8*toTreatHexahedra.size()/*+3*s_mesh.numberOfCells()*/+s_mesh.numberOfVertices()<<" \n";
  for (std::set<const Cell*>::iterator i = toTreatHexahedra.begin();
       i != toTreatHexahedra.end(); ++i) {
    const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
    for (size_t j=0; j<8; ++j) {
      sortie<<H(j)[0]<<" "<<H(j)[1]<<" "<<H(j)[2]<<" 0"<<" \n";
    }
  }
  for(size_t i=0;i<s_mesh.numberOfVertices();++i) {
    sortie<<s_mesh.vertex(i)[0]<<" "<<s_mesh.vertex(i)[1]<<" "<<s_mesh.vertex(i)[2]<<" 0"<<" \n";
  }

  sortie<<" \n";
  sortie<<"Triangles"<<"\n";
  sortie<<s_mesh.numberOfCells()<<"\n";
  ffout(4)<<"fin ecriture vertex\n";
  for (size_t i=0; i<s_mesh.numberOfCells(); ++i) {
    const Triangle& T = s_mesh.cell(i);
    // ffout(4)<<s_mesh.vertexNumber(T(0))<<" "<<s_mesh.vertexNumber(T(1))<<" "<<s_mesh.//vertexNumber(T(2))<<"\n";
    sortie<<s_mesh.vertexNumber(T(0))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(1))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(2))+8*toTreatHexahedra.size()+1;
    
    // sortie<<3*i+1+8*toTreatHexahedra.size()<<" "<<3*i+2+8*toTreatHexahedra.size()<<" //"<<3*i+3+8*toTreatHexahedra.size();//<<" "<<1<<"\n";
//     if(i<n0)
//       sortie<<" 1"<<"\n";
//     else if(i<n1)
//       sortie<<" 2"<<"\n";
//     else
//       sortie<<" 4"<<"\n";
    sortie << " " << T.reference() << '\n';
  }
  ffout(4)<<"fin ecriture triangles\n";
  sortie<<" \n";
  sortie<<"Hexahedra"<<"\n";
  sortie<<toTreatHexahedra.size()<<" \n";

  for(size_t i=0;i<toTreatHexahedra.size();i++)
    sortie<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
  sortie<<"End"<<" \n";
  ffout(4)<<"fin ecriture intersection.mesh\n";
}
