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
			     ReferenceCounting<std::vector<Edge> > > >
  HexaTetraAssociation;

  typedef std::map<Edge::Pair, Vertex*> VerticesList;


  
  //! list of cut edges and intersection vertex.
  std::map<Edge::Pair, size_t> edgesRef;

std::vector<ReferenceCounting<EdgePairList> > triangleListes;

  EdgePairList localTriangleList;

  //! This list is used to provide an orientation to the Surfacic Elements.
  std::list<TinyVector<3> > InsideVertexList;

  //! list of cut edges and intersection vertex.
 //VerticesList verticesList;
std::vector<ReferenceCounting<VerticesList> > verticesListes;

  HexaTetraAssociation hexaTetraAssociation;

  MotherCellList cellList;

  TinyVector<3> __splitEdge(const Edge& e,
			    const Reference::Representation& ref,
			    const Shape& S);

  void __createTriangles(const Shape& S,
			 const Reference::Representation& ref,const int objectNumber);

  void __setBoundaryType(const Boundary& B,
			 POVRayReferences& vrRefList,
			 TinyVector<6,bool>& faces);

public:
  Internals()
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

  for (int l = 0; l<5; l++) { // 3% error after 5 iterations.
    if(S.inside(vs)) {
      vi = vs;
      vs = (vo+vi)/2;
    } else {
      vo = vs;
      vs = (vo+vi)/2;
    }
  }

  return vs;
}

void SurfaceMeshGenerator::Internals::
__createTriangles(const Shape& S,
		  const Reference::Representation& ref,const int objectNumber)
{
    
  for(SurfaceMeshGenerator::Internals::HexaTetraAssociation::iterator i
	= hexaTetraAssociation.begin();
      i != hexaTetraAssociation.end(); ++i) {
    
    const CartesianHexahedron& currentCell
      = static_cast<const CartesianHexahedron&>(*(*i).first);
    std::vector<TetrahedronByEdges>& T = *(((*i).second).first);

    for (std::vector<TetrahedronByEdges>::iterator currentT = T.begin();
	 currentT < T.end(); ++currentT) {
      std::vector<const Edge*> cutEdges;

      for(size_t ie=0; ie<6; ++ie) {
	const Edge& e = currentT->edge(ie);
	if ((e(0).Ref().isSet(ref)) xor (e(1).Ref().isSet(ref))) {
	  cutEdges.push_back(&e);
	}
      }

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
	localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	cellList.push_front(&currentCell);

	//! Sets the triangle vertices (actually just store the edge where it lives).
	EdgePairList::iterator currentTriangle = localTriangleList.begin();
	for(size_t i=0; i<cutEdges.size(); ++i)
	  (*currentTriangle)[i] = (Edge::Pair)(*cutEdges[i]);

	//! Stores the Edges on which the vertex will be computed.
	for (size_t i=0; i<cutEdges.size(); ++i)
	//verticesList[*cutEdges[i]] =  new Vertex(Internals::__splitEdge(*cutEdges[i], ref, S));
	    (*verticesListes[objectNumber])[*cutEdges[i]] =  new Vertex(Internals::__splitEdge(*cutEdges[i], ref, S));

	break;
      }
      case 4: {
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
	EdgePairList::iterator currentTriangle = localTriangleList.begin();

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

	for (size_t i=0; i<4; ++i) {
	  //verticesList[*cutEdges[i]] =  new Vertex(__splitEdge(*cutEdges[i], ref, S));
	    (*verticesListes[objectNumber])[*cutEdges[i]] =  new Vertex(__splitEdge(*cutEdges[i], ref, S));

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
	ffout(3) << "?!\n";
	break;
      }
      }
    }

    for (EdgePairList::iterator t = localTriangleList.begin();
	 t != localTriangleList.end(); ++t) {
	(*triangleListes[objectNumber]).push_front(*t);
    }
    localTriangleList.clear();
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

void plotmedit(const SurfaceMeshOfTriangles& s_mesh,
	  std::set<const Cell*>& toTreatHexahedra,size_t nobj);
void Bary(const Vertex& P,TinyVector<3>& P0,TinyVector<3>& V12,TinyVector<3>& V02,size_t& ncompt);
void inout(size_t iter,const size_t nn,TinyVector<3,int>  ttn,size_t& re0,size_t& re1,size_t& re2,size_t& ii0,size_t& ii1,size_t& ii2);

  /*! Generates a surfacic mesh using only characteristic function of an object
    and the Structured 3D Mesh.

    \warning Implementation could be improved and function size reduced.
  */
void
SurfaceMeshGenerator::
generateSurfacicMesh(const Object& O,
		     const Domain& Omega,
		     SurfaceMeshOfTriangles& s_mesh,
		     Structured3DMesh& SMesh,
		     const Reference::Representation& ref,
		     const std::set<Reference::Representation>& referencesList)
{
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
    for(Intersection::const_iterator i = I.begin();
	i != I.end(); ++i) {
      otherReferences[(*(*i)).reference()] = *i;
    }
    break;
  }
  default: {    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }

  otherReferences.erase(O.reference());
  size_t nobject = scene.nbObjects();

   (*__internals).verticesListes.resize(nobject);
  (*__internals).triangleListes.resize(nobject);


  for(size_t no=0 ; no<nobject ; ++no)
  {
      (*__internals).triangleListes[no]= new SurfaceMeshGenerator::Internals::EdgePairList;
      (*__internals).verticesListes[no]= new SurfaceMeshGenerator::Internals::VerticesList;


}

  for (size_t i = 0; i<SMesh.nbEdges(); i++) {
    Edge& e = SMesh.edge(i);
#warning THIS TEST IS NOT ENOUGH! THINK TO THE BORDER!
    if((e(0).Ref().insideDomain() xor e(1).Ref().insideDomain()) 
       and ((e(0).Ref().isSet(ref)) xor (e(1).Ref().isSet(ref))))
      {
	(*(*__internals).verticesListes[0])[e] = new Vertex((*__internals).__splitEdge(e, ref, S));
	//(*__internals).verticesList[e] = new Vertex((*__internals).__splitEdge(e, ref, S));
	(*__internals).edgesRef[e] = 1;
      }
  }

  /// at least one edge of the hexa has reference 1 
  std::set<const Cell*> cuttedHexahedra;

  /// a triangulation has been generated inside the hexahedron
  std::set<const Cell*> meshedHexahedra;

//  if ((*__internals).verticesList.size()==0) {
if ((*(*__internals).verticesListes[0]).size()==0) {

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
//	  if ((*__internals).verticesList.count(e) > 0) {
	    if ((*(*__internals).verticesListes[0]).count(e) > 0) {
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
		    and (e(0).Ref().insideDomain() xor e(1).Ref().insideDomain())) {
		  e.Ref() = 1;
		  (*__internals).edgesRef[e] = 1;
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
	      if ((*__internals).edgesRef.find(e) != (*__internals).edgesRef.end())
		cutEdges.push_back(&e);
	    }

	    switch (cutEdges.size()) {
	    case 3: {
	      //! Addes a triangle to the list.
	      (*__internals).localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	      (*__internals).cellList.push_front(&currentCell);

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
		= (*__internals).localTriangleList.begin();

	      for(size_t i=0; i<cutEdges.size(); ++i)
		(*currentTriangle)[i] = (Edge::Pair)(*cutEdges[i]);

	      //! Stores the Edges on which the vertex will be computed.
	      for (size_t i=0; i<cutEdges.size(); ++i) {
		//(*__internals).verticesList[*cutEdges[i]]
		  (*(*__internals).verticesListes[0])[*cutEdges[i]]
		  =  new Vertex((*__internals).__splitEdge(*cutEdges[i], ref, S));
		  (*__internals).edgesRef[*cutEdges[i]] = 1;
	      }
	      break;
	    }
	    case 4: {
	      //! Orders the Edges using a map !
	      std::map<Edge::Pair, const Edge*> cutEdgesMap;
	      for(size_t ie=0; ie<cutEdges.size(); ++ie)
		cutEdgesMap[(Edge::Pair)*(cutEdges[ie])] = (cutEdges[ie]);

	      //! Addes a triangle to the list.
	      (*__internals).localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	      (*__internals).cellList.push_front(&currentCell);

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
		= (*__internals).localTriangleList.begin();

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

	      for (size_t i=0; i<4; ++i) {
		//(*__internals).verticesList[*cutEdges[i]]
		  (*(*__internals).verticesListes[0])[*cutEdges[i]]
		  =  new Vertex((*__internals).__splitEdge(*cutEdges[i], ref, S));
		  	(*__internals).edgesRef[*cutEdges[i]] = 1;
	      }

	      //! Addes a triangle to the list.
	      (*__internals).localTriangleList.push_front(TinyVector<3,Edge::Pair>());
	      (*__internals).cellList.push_front(&currentCell);

	      currentTriangle = (*__internals).localTriangleList.begin();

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
	  }

	  if(jobDone) {
	    meshedHexahedra.insert(&currentCell);
	    for (SurfaceMeshGenerator::Internals::EdgePairList::iterator t
		   = (*__internals).localTriangleList.begin();
		 t != (*__internals).localTriangleList.end(); ++t) {
		(*(*__internals).triangleListes[0]).push_front(*t);

	    }
	    (*__internals).hexaTetraAssociation[&currentCell]
		= std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
		ReferenceCounting<std::vector<Edge> > >
		(pT,pAddedEdges);
	    
	  } else {
	    (*__internals).hexaTetraAssociation[&currentCell]
	      = std::pair<ReferenceCounting<std::vector<TetrahedronByEdges> >,
                          ReferenceCounting<std::vector<Edge> > >
	      (pT,pAddedEdges);
	    
	  }

	  (*__internals).localTriangleList.clear();
	}
      }

//(*(*__internals).triangleListes[0]).clear();
//(*(*__internals).verticesListes[0]).clear();

////  (*__internals).verticesList.clear();


//(*__internals).__createTriangles(S,ref,0);

//size_t nobj= (*(*__internals).triangleListes[0]).size();
//std::cout<<"nb tr objet1 "<<nobj<<" \n";

//int num=0;
 //  for(ObjectReferences::iterator i = otherReferences.begin();
  //     i != otherReferences.end(); ++i) {
   //    num++;
    // for(size_t n = 0; n<scene.nbObjects(); ++n) {
     //  Reference::Representation otherRef;
      // otherRef.resize(scene.nbObjects());

 //      if (scene.object(n).reference() == ((*i).first)) {
 //	otherRef[n] = true;
 //	(*__internals).__createTriangles(*(scene.object(n).shape()),
 //					 otherRef,num);
   //    }
    // }
  // }
//size_t nobjother=(*(*__internals).triangleListes[1]).size();
//std::cout<<"nb tr objet2 "<<nobjother<<" \n";

/*  // *******************************************************************************
//std::map<Edge::Pair, Vertex*>  listofVertex;
//std::map<Edge::Pair,int> triangleedge;
std::vector< TinyVector<3,int> > tt;
std::vector< std::vector<Vertex> > vv;
   vv.resize((*(*__internals).triangleListes[0]).size());
   tt.resize((*(*__internals).triangleListes[0]).size());
   for(size_t kk=0 ;kk<nobj;kk++)
       vv[kk].resize(3);
   int nn=0;
   
  for(SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle1
      = (*(*__internals).triangleListes[0]).begin();
      currentTriangle1 != (*(*__internals).triangleListes[0]).end();
      ++currentTriangle1)
  {
      const Edge::Pair e0=(*currentTriangle1)[0];
      const Edge::Pair e1=(*currentTriangle1)[1];
      const Edge::Pair e2=(*currentTriangle1)[2];
      const Vertex& V0 = *((*(*__internals).verticesListes[0])[e0]);
      const Vertex& V1 = *((*(*__internals).verticesListes[0])[e1]);
      const Vertex& V2 = *((*(*__internals).verticesListes[0])[e2]);

      //equation of the plan
      TinyVector<3>  V01,V12,V02;
      V01=V1.Vector3()-V0.Vector3();
      V12=V2.Vector3()-V1.Vector3();
      V02=V2.Vector3()-V0.Vector3();
    //  const TinyVector<3> coeff=V01^V02;
    //  const real_t d=-(coeff[0]*V0[0]+coeff[1]*V0[1]+coeff[2]*V0[2]);   
//      std::cout<<"--------------------------------------------------------------\n";

      tt[nn][0]=0;
      tt[nn][1]=0;
      tt[nn][2]=0;
      for(SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
	  = (*(*__internals).triangleListes[1]).begin();
	  currentTriangle != (*(*__internals).triangleListes[1]).end();
	  ++currentTriangle)
      {
          //std::cout<<"*************************\n";
	  const Vertex& Vo0 = *((*(*__internals).verticesListes[1])[(*currentTriangle)[0]]);
	  const Vertex& Vo1 = *((*(*__internals).verticesListes[1])[(*currentTriangle)[1]]);
	  const Vertex& Vo2 = *((*(*__internals).verticesListes[1])[(*currentTriangle)[2]]);

	  //equation of plan
	  TinyVector<3>  Vo01,Vo12,Vo02;
	  Vo01=Vo1.Vector3()-Vo0.Vector3();
	  Vo12=Vo2.Vector3()-Vo1.Vector3();
	  Vo02=Vo2.Vector3()-Vo0.Vector3();
	  
	  TinyVector<3> coeffo;
	  coeffo=Vo01^Vo02;
	  real_t d2=-(coeffo[0]*Vo0[0]+coeffo[1]*Vo0[1]+coeffo[2]*Vo0[2]);
//std::cout<<"verif "<<coeffo[0]*Vo0.Vector3()[0]+coeffo[1]*Vo0.Vector3()[1]+coeffo[2]*Vo0.Vector3()[2]+d2<<"\n";
//std::cout<<"verif "<<coeffo[0]*Vo1.Vector3()[0]+coeffo[1]*Vo1.Vector3()[1]+coeffo[2]*Vo1.Vector3()[2]+d2<<"\n";
//std::cout<<"verif "<<coeffo[0]*Vo2.Vector3()[0]+coeffo[1]*Vo2.Vector3()[1]+coeffo[2]*Vo2.Vector3()[2]+d2<<"\n";
	  real_t pscalar,k;
	  size_t num;
	  {
	      Vertex P;
	      real_t norm1=Norm(V01);
	      pscalar=coeffo*V01;
	      num=0;
	      if(pscalar>1e-13 or pscalar<-1e-13)
	      {
		  k=-(coeffo[0]*V0[0]+coeffo[1]*V0[1]+coeffo[2]*V0[2]+d2)/pscalar;
		  P=V0+k*V01;
		  TinyVector<3> P0=P.Vector3()-Vo2.Vector3(),P1=Vo12*(-1.),P2=Vo02*(-1.);
		  real_t norm2=Norm(P.Vector3()-V0.Vector3());
		  real_t norm3=Norm(P.Vector3()-V1.Vector3());
		  if(norm2<=norm1 and norm3<=norm1)
		  {
		      Bary(P,P0,P1,P2,num);
		      if(num==3)
		      {
//std::cout<<"droite1 "<<P.Vector3()[0]<<" "<<P.Vector3()[1]<<" "<<P.Vector3()[2]<<"  \n";
			  tt[nn][0]=1;
			  vv[nn][0]=P;
//std::cout<<"P "<<nn<<" "<< vv[0][0].Vector3()[0]<<" "<<(vv[0][0]).Vector3()[1]<<" "<<(vv[0][0]).Vector3()[2]<<"\n";
//std::cout<<"verif "<<coeffo[0]*P.Vector3()[0]+coeffo[1]*P.Vector3()[1]+coeffo[2]*P.Vector3()[2]+d2<<"\n";
//std::cout<<"verif "<<coeff[0]*P.Vector3()[0]+coeff[1]*P.Vector3()[1]+coeff[2]*P.Vector3()[2]+d<<"\n";
		      }
		  }
	      }
	  }
	  {
	      Vertex P;
	      pscalar=coeffo*V02;
	      real_t norm1=Norm(V02);
	      if(pscalar>1e-13 or pscalar<-1e-13)
	      {
		  k=-(coeffo[0]*V0[0]+coeffo[1]*V0[1]+coeffo[2]*V0[2]+d2)/pscalar;
		  P=V0+k*V02;
		  TinyVector<3> P0=P.Vector3()-Vo2.Vector3(),P1=Vo12*(-1.),P2=Vo02*(-1.);
		  real_t norm2=Norm(P.Vector3()-V0.Vector3());
		  real_t norm3=Norm(P.Vector3()-V2.Vector3());
		  //std::cout<<"norm "<<norm3<<" "<<norm2<<" "<<norm1<<"\n";
		  if(norm2<=norm1 and norm3<=norm1)
		  {
		      Bary(P,P0,P1,P2,num);
		      if(num==3)
		      {
//std::cout<<"droite2 "<<P.Vector3()[0]<<" "<<P.Vector3()[1]<<" "<<P.Vector3()[2]<<"  \n";
			  tt[nn][1]=1;
			  (vv[nn])[1]=P;
		      }
		  }
	      }
	  }
	  {
	      Vertex P;
	      pscalar=coeffo*V12;
	      real_t norm1=Norm(V12);
	      if(pscalar>1e-13 or pscalar<-1e-13)
	      {
		  k=-(coeffo[0]*V1[0]+coeffo[1]*V1[1]+coeffo[2]*V1[2]+d2)/pscalar;
		  P=V1+k*V12;
		  TinyVector<3> P0=P.Vector3()-Vo2.Vector3(),P1=Vo12*(-1.),P2=Vo02*(-1.);
		  real_t norm2=Norm(P.Vector3()-V1.Vector3());
		  real_t norm3=Norm(P.Vector3()-V2.Vector3());
		  
		  if(norm2<=norm1 and norm3<=norm1)
		  {
		      Bary(P,P0,P1,P2,num);
		      if(num==3)
		      {
			  tt[nn][2]=1;
			  (vv[nn])[2]=P;

		      }

		  }
	      }	
	  }
      }
      nn++;
  }
  //std::cout<<"Papres "<<nn<<" "<<nobj<<" "<<(vv[0][0]).Vector3()[0]<<" "<<(vv[0][0]).Vector3()[1]<<" "<<(vv[0][0]).Vector3()[2]<<"\n";

  // create triangles

std::vector<Vertex> vertexplot;
{    nn=0;
    size_t ii0,ii1,ii2;
    for(SurfaceMeshGenerator::Internals::EdgePairList::const_iterator currentTriangle
	= (*(*__internals).triangleListes[0]).begin();
	currentTriangle != (*(*__internals).triangleListes[0]).end();
	++currentTriangle)
    {
	const Edge& e0=(*currentTriangle)[0];
	const Edge& e1=(*currentTriangle)[1];
	const Edge& e2=(*currentTriangle)[2];
//	std::cout<<"ref "<<nn<<" "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
//std::cout<<"tt "<<tt[nn][0]<<" "<<tt[nn][1]<<" "<<tt[nn][2]<<"\n";


	       inout(1,nn,tt[nn],(*__internals).edgesRef[e0],(*__internals).edgesRef[e1],(*__internals).edgesRef[e2],ii0,ii1,ii2);


//std::cout<<"ii "<<ii0<<" "<<ii1<<" "<<ii2<<"\n";
//	       std::cout<<"apres ref "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
	       nn++;
    }
    nn=0;
	for(SurfaceMeshGenerator::Internals::EdgePairList::const_iterator currentTriangle
     = (*(*__internals).triangleListes[0]).begin();
     currentTriangle != (*(*__internals).triangleListes[0]).end();
     ++currentTriangle)
	{
	    const Edge& e0=(*currentTriangle)[0];
	    const Edge& e1=(*currentTriangle)[1];
	    const Edge& e2=(*currentTriangle)[2];


	    inout(2,nn,tt[nn],(*__internals).edgesRef[e0],(*__internals).edgesRef[e1],(*__internals).edgesRef[e2],ii0,ii1,ii2);


	    nn++;
	}
	nn=0;
	for(SurfaceMeshGenerator::Internals::EdgePairList::const_iterator currentTriangle
     = (*(*__internals).triangleListes[0]).begin();
     currentTriangle != (*(*__internals).triangleListes[0]).end();
     ++currentTriangle)
	{
	    const Edge& e0=(*currentTriangle)[0];
	    const Edge& e1=(*currentTriangle)[1];
	    const Edge& e2=(*currentTriangle)[2];

	    inout(2,nn,tt[nn],(*__internals).edgesRef[e0],(*__internals).edgesRef[e1],(*__internals).edgesRef[e2],ii0,ii1,ii2);

//std::cout<<ii0<<" "<<ii1<<" "<<ii2<<"\n";
	    
	    nn++;
	}
	
    nn=0;
    for(SurfaceMeshGenerator::Internals::EdgePairList::const_iterator currentTriangle
	= (*(*__internals).triangleListes[0]).begin();
	currentTriangle != (*(*__internals).triangleListes[0]).end();
	++currentTriangle)
    {
	//if the triangle is intersected
//std::cout<<"**************************************************"<<"\n";
	 const Edge& e0=(*currentTriangle)[0];
         const Edge& e1=(*currentTriangle)[1];
       const Edge& e2=(*currentTriangle)[2];
//std::cout<<"  avt i123 "<<nn<<" "<<ii0<<" "<<ii1<<" "<<ii2<<" \n";
       if(tt[nn][0]+tt[nn][1]+tt[nn][2]!=0)
       {
//std::cout<<"-------------------------------------------------"<<"\n";
//std::cout<<"tt "<<nn<<" "<<tt[nn][0]<<" "<<tt[nn][1]<<" "<<tt[nn][2]<<"\n";
       }

//std::cout<<"ref "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
//std::cout<<"inter "<<nn<<" "<<(vv[0][0]).Vector3()[0]<<" "<<(vv[0][0]).Vector3()[1]<<" "<<(vv[0][0]).Vector3()[2]<<" \n";
	 // if(triangleedge[(*currentTriangle)[0]]+triangleedge[(*currentTriangle)[1]]+ triangleedge[(*currentTriangle)[2]]==2)
//std::cout<<"avt "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";

  //     if(nn==1254 or nn==1248 or nn==1252 or nn==1255 or nn==1249 )
       {
//std::cout<<"-------------------------------------------------"<<"\n";

//std::cout<<"avt "<<nn<<" "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
       }
       inout(3,nn,tt[nn],(*__internals).edgesRef[e0],(*__internals).edgesRef[e1],(*__internals).edgesRef[e2],ii0,ii1,ii2);

    //   if(nn==1254 or nn==1248 or nn==1252 or nn==1255 or nn==1249 )
       {
//std::cout<<"apres "<<nn<<" "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
//std::cout<<"ii "<<ii0<<" "<<ii1<<" "<<ii2<<"\n";
       }
//std::cout<<"apres "<<(*__internals).edgesRef[e0]<<" "<<(*__internals).edgesRef[e1]<<" "<<(*__internals).edgesRef[e2]<<"\n";
//std::cout<<" i123 "<<nn<<" "<<ii0<<" "<<ii1<<" "<<ii2<<" \n";

//std::cout<<e0.Ref()<<" "<<e1.Ref()<<" "<<e2.Ref()<<"\n";
	if(tt[nn][0]+tt[nn][1]+tt[nn][2]==2)
	{
//std::cout<<"-------------------------------------------------"<<"\n";
	    Vertex& V0 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[0]]);
	    Vertex& V1 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[1]]);
	    Vertex& V2 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[2]]);
//std::cout<<"VO "<<V0.Vector3()[0]<<"  "<<V0.Vector3()[1]<<" "<<V0.Vector3()[2]<<"\n";
//std::cout<<"V1 "<<V1.Vector3()[0]<<"  "<<V1.Vector3()[1]<<" "<<V1.Vector3()[2]<<"\n";
//std::cout<<"V2 "<<V2.Vector3()[0]<<"  "<<V2.Vector3()[1]<<" "<<V2.Vector3()[2]<<"\n";
//std::cout<<" "<<"\n";
//     **************** DELETE************************************************
	       bool& i1=V0.Ref().insideDomain();
	       bool& i2=V1.Ref().insideDomain();
	       bool& i3=V2.Ref().insideDomain();
	       if(ii0==1)
		   i1=true;
	       else
		   i1=false;
	       if(ii1==1)
		   i2=true;
	       else
		   i2=false;
	       if(ii2==1)
		   i3=true;
	       else
		   i3=false;

//std::cout<<"inside? "<<i1<<" "<<i2<<" "<<i3<<"\n";
//     ****************************************************************

	      //if(triangleedge[(*currentTriangle)[0]]+triangleedge[(*currentTriangle)[1]]==2)
	      if(tt[nn][0]+tt[nn][1]==2)
	      {
		  if(V0.Ref().insideDomain())
		  {
		      Vertex A=V0;
		     // Vertex B=(listofVertex[(*currentTriangle)[0]]);
		      //Vertex C=(listofVertex[(*currentTriangle)[1]]);
		      Vertex B=(vv[nn][0]);
		      Vertex C=(vv[nn][1]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(C);
//std::cout<<"A "<<A.Vector3()[0]<<"  "<<A.Vector3()[1]<<" "<<A.Vector3()[2]<<"\n";
//std::cout<<"B "<<B.Vector3()[0]<<"  "<<B.Vector3()[1]<<" "<<B.Vector3()[2]<<"\n";
//std::cout<<"C "<<C.Vector3()[0]<<"  "<<C.Vector3()[1]<<" "<<C.Vector3()[2]<<"\n";
		  }
		  else if(V1.Ref().insideDomain() and V2.Ref().insideDomain())
		  {
		      Vertex A=V1;
		      Vertex B=V2;
		     // Vertex C=(listofVertex[(*currentTriangle)[0]]);
		      //Vertex D=(listofVertex[(*currentTriangle)[1]]);
		      Vertex C=(vv[nn][0]);
		      Vertex D=(vv[nn][1]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(C);
		      vertexplot.push_back(D);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(D);
		  }
		  else
		  {
std::cout<<"erreur1\n";
		  }
	      }
	     // else if(triangleedge[(*currentTriangle)[0]]+triangleedge[(*currentTriangle)[2]]==2)
	      else if(tt[nn][0]+tt[nn][2]==2)
	      {
		  if(V1.Ref().insideDomain())
		  {
		      Vertex A=V1;
		     // Vertex B=(listofVertex[(*currentTriangle)[0]]);
		     // Vertex C=(listofVertex[(*currentTriangle)[2]]);
		      Vertex B=(vv[nn][0]);
		      Vertex C=(vv[nn][2]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(C);
//std::cout<<"A "<<A.Vector3()[0]<<"  "<<A.Vector3()[1]<<" "<<A.Vector3()[2]<<"\n";
//std::cout<<"B "<<B.Vector3()[0]<<"  "<<B.Vector3()[1]<<" "<<B.Vector3()[2]<<"\n";
//std::cout<<"C "<<C.Vector3()[0]<<"  "<<C.Vector3()[1]<<" "<<C.Vector3()[2]<<"\n";
		  }
		  else if(V0.Ref().insideDomain() and V2.Ref().insideDomain())
		  {
		      Vertex A=V0;
		      Vertex B=V2;
		   //   Vertex C=(listofVertex[(*currentTriangle)[0]]);
		    //  Vertex D=(listofVertex[(*currentTriangle)[2]]);
		      Vertex C=(vv[nn][0]);
		      Vertex D=(vv[nn][2]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(C);
		      vertexplot.push_back(D);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(D);

		  }
		  else
		  {
std::cout<<"erreur2\n";
		  }
	      }
	      else
	      {
		  if(V2.Ref().insideDomain())
		  {
		      Vertex A=V2;
		   //   Vertex B=(listofVertex[(*currentTriangle)[1]]);
		     // Vertex C=(listofVertex[(*currentTriangle)[2]]);
		      Vertex B=(vv[nn][1]);
		      Vertex C=(vv[nn][2]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(C);
//std::cout<<"A "<<A.Vector3()[0]<<"  "<<A.Vector3()[1]<<" "<<A.Vector3()[2]<<"\n";
//std::cout<<"B "<<B.Vector3()[0]<<"  "<<B.Vector3()[1]<<" "<<B.Vector3()[2]<<"\n";
//std::cout<<"C "<<C.Vector3()[0]<<"  "<<C.Vector3()[1]<<" "<<C.Vector3()[2]<<"\n";
		  }
		  else if(V1.Ref().insideDomain() and V0.Ref().insideDomain())
		  {
		      Vertex A=V0;
		      Vertex B=V1;
		  //    Vertex C=(listofVertex[(*currentTriangle)[1]]);
		    //  Vertex D=(listofVertex[(*currentTriangle)[2]]);
		      Vertex C=(vv[nn][1]);
		      Vertex D=(vv[nn][2]);
		      vertexplot.push_back(A);
		      vertexplot.push_back(C);
		      vertexplot.push_back(D);
		      vertexplot.push_back(A);
		      vertexplot.push_back(B);
		      vertexplot.push_back(D);
		  }
		  else
		  {
std::cout<<"erreur3\n";
		  }
	      }
	}
	if(tt[nn][0]+tt[nn][1]+tt[nn][2]==3)
	{
	    Vertex& V0 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[0]]);
	    Vertex& V1 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[1]]);
	    Vertex& V2 = *((*(*__internals).verticesListes[0])[(*currentTriangle)[2]]);
	    bool& i1=V0.Ref().insideDomain();
	    bool& i2=V1.Ref().insideDomain();
	    bool& i3=V2.Ref().insideDomain();
	    if(ii0==1)
		i1=true;
	    else
		i1=false;
	    if(ii1==1)
		i2=true;
	    else
		i2=false;
	    if(ii2==1)
		i3=true;
	    else
		i3=false;
//std::cout<<"be careful triangle \n";
//std::cout<<"inside? "<<V0.Ref().insideDomain()<<" "<<V1.Ref().insideDomain()<<" "<<V2.Ref().insideDomain()<<"\n";
	    if(V0.Ref().insideDomain())
	    {
std::cout<<"be careful triangle 0\n";
		Vertex A=V0;
		Vertex B=(vv[nn][0]);
		Vertex C=(vv[nn][1]);
		Vertex D=(vv[nn][2]);
		vertexplot.push_back(A);
		vertexplot.push_back(B);
		vertexplot.push_back(D);
		vertexplot.push_back(A);
		vertexplot.push_back(C);
		vertexplot.push_back(D);
//std::cout<<"A "<<A.Vector3()[0]<<"  "<<A.Vector3()[1]<<" "<<A.Vector3()[2]<<"\n";
//std::cout<<"B "<<B.Vector3()[0]<<"  "<<B.Vector3()[1]<<" "<<B.Vector3()[2]<<"\n";
//std::cout<<"C "<<C.Vector3()[0]<<"  "<<C.Vector3()[1]<<" "<<C.Vector3()[2]<<"\n";
//std::cout<<"D "<<D.Vector3()[0]<<"  "<<D.Vector3()[1]<<" "<<D.Vector3()[2]<<"\n";

	    }
	    else if(V1.Ref().insideDomain())
	    {
std::cout<<"be careful triangle 1 \n";
		Vertex A=V1;
		Vertex B=(vv[nn][0]);
		Vertex C=(vv[nn][1]);
		Vertex D=(vv[nn][2]);
		vertexplot.push_back(A);
		vertexplot.push_back(C);
		vertexplot.push_back(D);
		vertexplot.push_back(A);
		vertexplot.push_back(C);
		vertexplot.push_back(B);
		
	    }
	    else if(V2.Ref().insideDomain())
	    {
std::cout<<"be careful triangle 2 \n";
		Vertex A=V2;
		Vertex B=(vv[nn][0]);
		Vertex C=(vv[nn][1]);
		Vertex D=(vv[nn][2]);
		vertexplot.push_back(A);
		vertexplot.push_back(C);
		vertexplot.push_back(D);
		vertexplot.push_back(A);
		vertexplot.push_back(B);
		vertexplot.push_back(D);
//std::cout<<"A "<<A.Vector3()[0]<<"  "<<A.Vector3()[1]<<" "<<A.Vector3()[2]<<"\n";
//std::cout<<"B "<<B.Vector3()[0]<<"  "<<B.Vector3()[1]<<" "<<B.Vector3()[2]<<"\n";
//std::cout<<"C "<<C.Vector3()[0]<<"  "<<C.Vector3()[1]<<" "<<C.Vector3()[2]<<"\n";
//std::cout<<"D "<<D.Vector3()[0]<<"  "<<D.Vector3()[1]<<" "<<D.Vector3()[2]<<"\n";
		
		
	    }
	}
       nn++;
    }
    
}
*/
size_t ntr=0;
for(size_t n = 0; n<scene.nbObjects(); ++n)
ntr+=(*(*__internals).verticesListes[n]).size();

s_mesh.setNumberOfVertices(ntr);

// //  s_mesh.setNumberOfVertices((*__internals).verticesList.size());

//std::cout<<"nb tot "<<s_mesh.numberOfVertices()<<"\n";

  //! copies vertices into the s_mesh.
  int i = 0;
//    for(SurfaceMeshGenerator::Internals::VerticesList::iterator splitVertex
//	=  (*__internals).verticesList.begin();
//	splitVertex != (*__internals).verticesList.end(); ++splitVertex) {
//
//  s_mesh.vertex(i) = (*(*splitVertex).second);
//delete (*splitVertex).second;
// (*splitVertex).second = &s_mesh.vertex(i);
// i++;
//}
for(size_t n = 0; n<scene.nbObjects(); ++n)
{
    for(SurfaceMeshGenerator::Internals::VerticesList::iterator splitVertex
	=  (*(*__internals).verticesListes[n]).begin();
	splitVertex != (*(*__internals).verticesListes[n]).end(); ++splitVertex)
    {
	s_mesh.vertex(i) = (*(*splitVertex).second);
	delete (*splitVertex).second;
	(*splitVertex).second = &s_mesh.vertex(i);
	i++;
    }
}



//   std::set<const Cell*> toTreatHexahedra;
//   std::set_difference (cuttedHexahedra.begin(), cuttedHexahedra.end(),
// 		       meshedHexahedra.begin(), meshedHexahedra.end(),
// 		       inserter(toTreatHexahedra, toTreatHexahedra.begin()));
  
  i = 0;
  size_t ncell=0;

  for(size_t n = 0; n<scene.nbObjects(); ++n)
          ncell+=(*(*__internals).triangleListes[n]).size();

     s_mesh.setNumberOfCells(ncell);
//std::cout<<"nb tot "<<s_mesh.numberOfCells()<<" \n";


SurfaceMeshGenerator::Internals::MotherCellList::iterator motherCell
= (*__internals).cellList.begin();


for(size_t n = 0; n<scene.nbObjects(); ++n)
{

    for(SurfaceMeshGenerator::Internals::EdgePairList::iterator currentTriangle
	= (*(*__internals).triangleListes[n]).begin();
	currentTriangle != (*(*__internals).triangleListes[n]).end();
	++currentTriangle)
    {
	//Vertex& V0 = *((*__internals).verticesList[(*currentTriangle)[0]]);
	//Vertex& V1 = *((*__internals).verticesList[(*currentTriangle)[1]]);
	//Vertex& V2 = *((*__internals).verticesList[(*currentTriangle)[2]]);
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

  //   plot2(s_mesh, toTreatHexahedra, SMesh);
   //  plotmedit(s_mesh, toTreatHexahedra,nobj);

/*{
std::ofstream sortie("plot.mesh");

    sortie<<"MeshVersionFormatted 1"<<" \n";
    sortie<<" \n";
    sortie<<"Dimension"<<" \n";
    sortie<<"3"<<" \n";
    sortie<<" \n";
    sortie<<"Vertices"<<" \n";
    sortie<<vertexplot.size()<<"\n";
    for(size_t i=0;i<vertexplot.size();++i)
    {
	sortie<<(*(&vertexplot[i])).Vector3()[0]<<" "<<(*(&vertexplot[i])).Vector3()[1]<<" "<<(*(&vertexplot[i])).Vector3()[2]<<" 0"<<" \n";
    }

    sortie<<" \n";
    sortie<<"Triangles"<<"\n";
    sortie<<vertexplot.size()/3<<"\n";

    for (size_t i=0; i<vertexplot.size()/3; ++i)
    {
	sortie<<3*i+1<<" "<<3*i+2<<" "<<3*i+3<<" "<<1<<"\n";
    }
    sortie<<" \n";
    sortie<<"End"<<"\n";
}*/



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


void inout(size_t iter,const size_t nn,TinyVector<3,int> ttn,size_t& re0,size_t& re1,size_t& re2,size_t& ii0,size_t& ii1,size_t& ii2)
{

       if(re0==1 and re1==1)
       {
	   if(ttn[0]!=0 and iter>1)
std::cout<<"-- cas indetermine\n";
       }
       else if((re0+re1==1))
       {
	   if(ttn[0]==0)
	   {
//std::cout<<"-- 1 0\n";
	       re0=0;
	       re1=0;
	   }
	   else
	   {
//std::cout<<"-- 1 in 0 out on sait traite\n";
	       ii0=re0;
	       ii1=re1;
	   }
       }
       else if((re0==2 and re1==0) or
	       (re0==0 and re1==2))
       {
	   if(ttn[0]==0)
	   {
	       if(ttn[0]+ttn[1]+ttn[2]==0)
	       {
		   re0=2;
		   re1=2;
	       }
	       else
	       {
std::cout<<"-- 0 2 pas coupe\n";
std::cout<<ttn[0]<<" "<<ttn[1]<<" "<<ttn[2]<<"\n";
std::cout<<re0<<" "<<re1<<"\n";
	       }
	 /*      if(re0==2 and (ttn[1]==1 or ttn[2]==1))
	       {
		   re0=-nn;
		   ii0=-nn;
	       }
	       else
	       {
		   re1=-nn;
		   ii1=-nn;
	       }*/
	     //  re0=0;
	       //re1=0;
	   }
	   else
	   {
//std::cout<<"-- 0 2 on sait traite\n";
	       ii0=re0;
	       ii1=re1;
	   }
       }
       else if((re0+re1==3))
       {
	   if(ttn[0]==0)
	   {
//std::cout<<"-- 1 2 pas coupe\n";
	       re0=2;
	       re1=2;
	   }
	   else
	   {
//std::cout<<"-- 1 2 on sait traite\n";
	       if(re0==1)
	       {
		   ii0=0;
		   ii1=1;
		   re0=0;
	       }
	       else
	       {
		   ii0=1;
		   ii1=0;
		   re1=0;
	       }
	   }
       }
  //     else
//std::cout<<"--0 out 0 out rien a faire\n";

       if(re0==1 and re2==1)
       {
	   if(ttn[1]!=0 and iter>1)
std::cout<<"--* cas indetermine\n";
       }
       else if((re0==1 and re2==0) or
	       (re0==0 and re2==1))
       {
	   if(ttn[1]==0)
	   {
//std::cout<<"--* 1 O non inter\n";
	       re0=0;
	       re2=0;
	   }
	   else
	   {
//std::cout<<"--* 1 in 0 out on sait traite\n";
	       ii0=re0;
	       ii2=re2;
	   }
       }
       else if((re0==2 and re2==0) or
	       (re0==0 and re2==2))
       {
	   if(ttn[1]==0)
	   {
	       if(ttn[0]+ttn[1]+ttn[2]==0)
	       {
		   re0=2;
		   re2=2;
	       }
	       else
	       {
		   
std::cout<<"--* 0 2 pas coupe\n";
std::cout<<ttn[0]<<" "<<ttn[1]<<" "<<ttn[2]<<"\n";
std::cout<<re0<<" "<<re2<<"\n";
	       }
	    /*   if(re0==2 and (ttn[0]==1 or ttn[2]==1))
	       {
		   re0=-nn;
		   ii0=-nn;
	       }
	       else
	       {
		   re2=-nn;
		   ii2=-nn;
	       }*/

	 //      re0=0;
	   //    re2=0;
	   }
	   else
	   {
//std::cout<<"--* 0 2 on sait traite\n";
	       ii0=re0;
	       ii2=re2;
	   }
       }
       else if((re0+re2==3))
       {
	   if(ttn[1]==0)
	   {
//std::cout<<"--* 1 2 pas coupe\n";
	       re0=2;
	       re2=2;
	   }
	   else
	   {
//std::cout<<"--* 1 2 on sait traite\n";
	       if(re0==1)
	       {
		   ii0=0;
		   ii2=1;
		   re0=0;
	       }
	       else
	       {
		   ii0=1;
		   ii2=0;
		   re2=0;
	       }
	   }
       }       
//       else
//std::cout<<"--* 0 out 0 out rien a faire\n";

       if(re2==1 and re1==1)
       {
	   if(ttn[2]!=0 and iter>1)
std::cout<<"--+ cas indetermine\n";
       }
       else if((re2+re1==1))
       {
	   if(ttn[2]==0)
	   {
//std::cout<<"--+ 1 0 non inter\n";
	       re2=0;
	       re1=0;
	   }
	   else
	   {
//std::cout<<"--+ 1 in 0 out on sait traite\n";
	       ii1=re1;
	       ii2=re2;
	   }
       }
       else if((re2==2 and re1==0) or
	       (re2==0 and re1==2))
       {
	   if(ttn[2]==0)
	   {
	       if(ttn[0]+ttn[1]+ttn[2]==0)
	       {
		   re1=2;
		   re2=2;
	       }
	       else
	       {
		   
std::cout<<"--+ 0 2 pas coupe\n";
std::cout<<ttn[0]<<" "<<ttn[1]<<" "<<ttn[2]<<"\n";
std::cout<<re1<<" "<<re2<<"\n";
	       }
	    /*   if(re1==2 and (ttn[1]==1 or ttn[0]==1))
	       {
		   re1=-nn;
		   ii1=-nn;
	       }
	       else
	       {
		   re2=-nn;
		   ii2=-nn;
	       }*/
	       //re1=0;
	       //re2=0;
	   }
	   else
	   {
//std::cout<<"--+ 0 2 on sait traite\n";
	       ii1=re1;
	       ii2=re2;
	   }
       }
       else if((re2+re1==3))
       {
	   if(ttn[2]==0)
	   {
//std::cout<<"--+ 1 2 pas coupe\n";
	       re2=2;
	       re1=2;
	   }
	   else
	   {
//std::cout<<"--+ 1 2 on sait traite\n";
	       if(re1==1)
	       {
		   ii1=0;
		   ii2=1;
		   re1=0;
	       }
	       else
	       {
		   ii1=1;
		   ii2=0;
		   re2=0;
	       }
	   }
       }
//       else
//std::cout<<"--+ 0 out 0 out rien a faire\n";

    if(iter>1 and (((re2==1 and re1==1 and re0==1) or re0+re1+re2==6)
		   and ttn[0]+ttn[1]+ttn[2]==0))
    {
	re0=2;
	re1=2;
	re2=2;
	ii0=1;
	ii1=1;
	ii2=1;
    }
    if(iter>2 and re0+re1+re2==0 and ttn[0]+ttn[1]+ttn[2]!=0)
    {
std::cout<<"pbs de precision?? tr out cut\n";
	ii0=0;
	ii1=0;
	ii2=0;
    }
    if(iter==1)
    {
	if(ttn[0]+ttn[1]+ttn[2]==0 and ((re0==0 and re1==1 and re2==1) or (re0==1 and re1==0 and re2==1)
				 or (re0==1 and re1==1 and re2==0) or (re0==0 and re1==0 and re2==1)
				 or (re0==0 and re1==1 and re2==0) or (re0==1 and re1==0 and re2==0)))
	{
	    re0=0;
	    re1=0;
	    re2=0;
	}
    }

    if(ii0==2)
	ii0=1;
    if(ii1==2)
	ii1=1;
    if(ii2==2)
	ii2=1;

}

void Bary(const Vertex& P,TinyVector<3>& P0,TinyVector<3>& V12,TinyVector<3>& V02,size_t& compt)
{
    //std::cout<<" tr vert "<<V02[0]<<" "<<V02[1]<<" "<<V02[2]<<"\n";
    //std::cout<<" tr vert "<<V12[0]<<" "<<V12[1]<<" "<<V12[2]<<"\n";
    //std::cout<<" P0 "<<P0[0]<<" "<<P0[1]<<" "<<P0[2]<<"\n";
    //std::cout<<" P "<<P[0]<<" "<<P[1]<<" "<<P[2]<<"\n";



    compt=0;
    real_t det,eps=-1e-10;
    det=V02[0]*V12[1]-V02[1]*V12[0];
    if(det<eps or det>-eps)
    {
	//std::cout<<"det "<<det<<"\n";
	TinyMatrix<2,2> mat;
	mat(0,0)=V02[0];
	mat(1,0)=V02[1];
	mat(0,1)=V12[0];
	mat(1,1)=V12[1];
	TinyVector<2> bary,secondmb;
	secondmb[0]=P0[0];
	secondmb[1]=P0[1];
	bary=mat.invert()*secondmb;
	//std::cout<<mat.invert()(0,0)<<" "<<mat.invert()(1,0)<<" "<<mat.invert()(0,1)<<" "<<mat.invert()(1,1)<<"\n";
 //std::cout<<secondmb[0]<<" "<<secondmb[1]<<"\n";
 //std::cout<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<"\n";
 //std::cout<<bary[0]>=eps<<" "<<bary[1]>=eps<<" "<<(1.-bary[0]-bary[1])>=eps<<"\n";
	real_t temp=(1.-bary[0]-bary[1]);
	if(bary[0]>=eps && bary[1]>=eps && temp>=eps)
	{
	    compt+=1;
	  //  std::cout<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<" "<<compt<<"\n";
     //std::cout<<verif[0]<<" "<<verif[1]<<" \n";
     //std::cout<<P0[0]<<" "<<P0[2]<<" \n";
	}
    }
    else
	compt+=1;
    {
	det=V02[0]*V12[2]-V02[2]*V12[0];
	if(det<eps or det>-eps)
	{
	    TinyMatrix<2,2> mat;
	    mat(0,0)=V02[0];
	    mat(1,0)=V02[2];
	    mat(1,1)=V12[2];
	    mat(0,1)=V12[0];
	    TinyVector<2> bary,secondmb;
	    secondmb[0]=P0[0];
	    secondmb[1]=P0[2];
	    bary=mat.invert()*secondmb;
	    //std::cout<<"------------------\n";
     //std::cout<<mat.invert()(0,0)<<" "<<mat.invert()(1,0)<<" "<<mat.invert()(0,1)<<" "<<mat.invert()(1,1)<<"\n";
     //std::cout<<"2 "<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<"\n";

	    TinyVector<2> verif=mat*bary;
	    if(bary[0]>=eps && bary[1]>=eps && (1-bary[0]-bary[1])>=eps)
	    {
		compt+=1;
		//std::cout<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<"\n";
  //std::cout<<verif[0]<<" "<<verif[1]<<" \n";
  //std::cout<<P0[0]<<" "<<P0[2]<<" \n";


	    }
	}
	else
	    compt+=1;
    }
    {
	det=V02[1]*V12[2]-V02[2]*V12[1];
	if(det<eps or det>-eps)
	{
	    TinyMatrix<2,2> mat;
	    mat(0,0)=V02[1];
	    mat(1,0)=V02[2];
	    mat(1,1)=V12[2];
	    mat(0,1)=V12[1];
	    TinyVector<2> bary,secondmb;
	    secondmb[0]=P0[1];
	    secondmb[1]=P0[2];
	    bary=mat.invert()*secondmb;
	    //std::cout<<"------------------\n";
  //std::cou	t<<mat.invert()(0,0)<<" "<<mat.invert()(1,0)<<" "<<mat.invert()(0,1)<<" "<<mat.invert()(1,1)<<"\n";
  //std::cout<<"3 "<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<"\n";

	    TinyVector<2> verif=mat*bary;

	    if(bary[0]>=eps && bary[1]>=eps && (1-bary[0]-bary[1])>=eps)
	    {
		compt+=1;
		//std::cout<<bary[0]<<" "<<bary[1]<<" "<<1.-bary[0]-bary[1]<<" "<<compt<<"\n";
      //std::cout<<verif[0]<<" "<<verif[1]<<" \n";
      //std::cout<<P0[0]<<" "<<P0[1]<<" \n";

	    }
	}
	else
	    compt+=1;
    }
    
    //    if(compt==3)
    //  {
    //std::cout<<P.Vector3()[0]<<" "<<P.Vector3()[1]<<" "<<P.Vector3()[2]<<" 3 point intersection \n";
    //}
}



void plotmedit(const SurfaceMeshOfTriangles& s_mesh,std::set<const Cell*>& toTreatHexahedra,size_t nobj)
{

    // **********************************************************************
     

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
//       for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
//       {
//	   const Triangle& T = s_mesh.cell(i);
//	   sortie<<T(0)[0]<<" "<<T(0)[1]<<" "<<T(0)[2]<<" 0"<<" \n";
//	   sortie<<T(1)[0]<<" "<<T(1)[1]<<" "<<T(1)[2]<<" 0"<<" \n";
//	   sortie<<T(2)[0]<<" "<<T(2)[1]<<" "<<T(2)[2]<<" 0"<<" \n";
//
//       }
      sortie<<" \n";
      sortie<<"Triangles"<<"\n";
      sortie<<s_mesh.numberOfCells()<<"\n";

      for (size_t i=0; i<s_mesh.numberOfCells(); ++i)
      {
	  const Triangle& T = s_mesh.cell(i);
	  sortie<<s_mesh.vertexNumber(T(0))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(1))+8*toTreatHexahedra.size()+1<<" "<<s_mesh.vertexNumber(T(2))+8*toTreatHexahedra.size()+1;
//	  sortie<<3*i+1+8*toTreatHexahedra.size()<<" "<<3*i+2+8*toTreatHexahedra.size()<<" //"<<3*i+3+8*toTreatHexahedra.size()<<" "<<1<<"\n";
	  if(i<(nobj))
	      sortie<<" 1"<<"\n";
	  else
	      sortie<<" 2"<<"\n";
      }
      sortie<<" \n";
      sortie<<"Hexahedra"<<"\n";
    sortie<<toTreatHexahedra.size()<<" \n";

    /*  for (std::set<const Cell*>::iterator i = toTreatHexahedra.begin();
    i != toTreatHexahedra.end(); ++i)
{
	const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
	for(size_t j=0; j<8; ++j)
	    sortie<<SMesh.vertexNumber(H(j))<<" \n";
}*/
for(size_t i=0;i<toTreatHexahedra.size();i++)
sortie<<8*i+1<<" "<<8*i+2<<" "<<8*i+3<<" "<<8*i+4<<" "<<8*i+5<<" "<<8*i+6<<" "<<8*i+7<<" "<<8*i+8<<" 3"<<"\n";
    sortie<<"End"<<" \n";

  }

/* #include <vtkPolyDataMapper.h>
 #include <vtkRenderWindow.h>
 #include <vtkRenderWindowInteractor.h>
 #include <vtkTriangle.h>
 #include <vtkHexahedron.h>
 #include <vtkTetra.h>
 #include <vtkUnstructuredGrid.h>
 #include <vtkDataSetMapper.h>
 #include <vtkDataSetToPolyDataFilter.h>
 #include <vtkDoubleArray.h>



 void plot2(const SurfaceMeshOfTriangles& s,
 	   std::set<const Cell*>& hlist,
 	   Structured3DMesh& m)
 {
   vtkRenderer *ren1= vtkRenderer::New();

   vtkActor *anActor1 = vtkActor::New();
   vtkActor *anActor2 = vtkActor::New();

   {
   vtkPoints* vertices = vtkPoints::New();

   vertices->SetNumberOfPoints(m.numberOfVertices());

   for (size_t i=0; i<m.numberOfVertices(); ++i) {
     const Vertex& X = m.vertex(i);
     vertices->InsertPoint(i,X[0],X[1],X[2]);
   }

   vtkHexahedron* hexahedron = vtkHexahedron::New();

   vtkUnstructuredGrid* anHexahedraGrid = vtkUnstructuredGrid::New();
   anHexahedraGrid->Allocate(m.numberOfCells(),1);

   for (std::set<const Cell*>::iterator i = hlist.begin();
        i != hlist.end(); ++i) {
     const CartesianHexahedron& H = static_cast<const CartesianHexahedron&>(*(*i));
     for (size_t j=0; j<8; ++j)
       hexahedron->GetPointIds()->SetId(j,m.vertexNumber(H(j)));

     anHexahedraGrid->InsertNextCell(hexahedron->GetCellType(),
 				    hexahedron->GetPointIds());
   }

   anHexahedraGrid->SetPoints(vertices);

   vtkDoubleArray* values = vtkDoubleArray::New();
   values->Resize(m.numberOfVertices());
   for (size_t i=0; i<m.numberOfVertices(); ++i) {
     values->InsertNextValue(1);
   }

   anHexahedraGrid->GetPointData()->SetScalars(values);

   // We create an instance of vtkPolyDataMapper to map the polygonal data 
   // into graphics primitives. We connect the output of the cone souece 
   // to the input of this mapper 

   vtkDataSetMapper* mapper = vtkDataSetMapper::New();
   mapper->SetInput(anHexahedraGrid);

   // create an actor to represent the cone. The actor coordinates rendering of
   // the graphics primitives for a mapper. We set this actor's mapper to be
   // coneMapper which we created above.
   //

   vtkProperty* prop = vtkProperty::New();
   prop->SetRepresentationToWireframe();

   anActor1->SetMapper( mapper );
   anActor1->SetProperty(prop);

   }


   {
  vtkPoints* vertices = vtkPoints::New();

   vertices->SetNumberOfPoints(s.numberOfVertices());

   for (size_t i=0; i<s.numberOfVertices(); ++i) {
     const Vertex& X = s.vertex(i);
     vertices->InsertPoint(i,X[0],X[1],X[2]);
   }

   vtkTriangle* triangle = vtkTriangle::New();

   vtkUnstructuredGrid* aTriangleGrid = vtkUnstructuredGrid::New();
   aTriangleGrid->Allocate(s.numberOfCells(),1);

   for (size_t i=0; i<s.numberOfCells(); ++i) {
     const Triangle& T = s.cell(i);
     triangle->GetPointIds()->SetId(0,s.vertexNumber(T(0)));
     triangle->GetPointIds()->SetId(1,s.vertexNumber(T(1)));
     triangle->GetPointIds()->SetId(2,s.vertexNumber(T(2)));

     aTriangleGrid->InsertNextCell(triangle->GetCellType(),
 				  triangle->GetPointIds());
   }

   aTriangleGrid->SetPoints(vertices);

   vtkDoubleArray* values = vtkDoubleArray::New();
   values->Resize(s.numberOfVertices());
   for (size_t i=0; i<s.numberOfVertices(); ++i) {
     values->InsertNextValue(0);
   }

   aTriangleGrid->GetPointData()->SetScalars(values);

   // We create an instance of vtkPolyDataMapper to map the polygonal data 
   // into graphics primitives. We connect the output of the cone souece 
   // to the input of this mapper 

   vtkDataSetMapper* mapper = vtkDataSetMapper::New();
   mapper->SetInput(aTriangleGrid);


   // create an actor to represent the cone. The actor coordinates rendering of
   // the graphics primitives for a mapper. We set this actor's mapper to be
   // coneMapper which we created above.
   //
   anActor2->SetMapper( mapper );

   }

   // Create the Renderer and assign actors to it. A renderer is like a
   // viewport. It is part or all of a window on the screen and it is
   // responsible for drawing the actors it has.  We also set the background
   // color here
   //
   //  ren1->AddActor( anActor1 );
   ren1->AddActor( anActor2 );
   ren1->SetBackground( 0.1, 0.2, 0.4 );

   //
   // Finally we create the render window which will show up on the screen
   // We put our renderer into the render window using AddRenderer. We also
   // set the size to be 300 pixels by 300
   //
   vtkRenderWindow *renWin = vtkRenderWindow::New();
   renWin->AddRenderer( ren1 );
   renWin->SetSize( 300, 300 );

   vtkRenderWindowInteractor* iren = vtkRenderWindowInteractor::New();
   iren->SetRenderWindow(renWin);

   // now we loop over 360 degreeees and render the cone each time
   //
   // render the image
   renWin->Render();
   iren->Start();
   //
   // Free up any objects we created
   //
 //   cone->Delete();
 //   coneMapper->Delete();
 //   coneActor->Delete();
 //   ren1->Delete();
 }*/
