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

#include <DiscontinuousGalerkinMethod.hpp>

#include <DoubleHashedMatrix.hpp>
#include <SparseMatrix.hpp>

#include <ConjugateGradient.hpp>
#include <DiagPrecond.hpp>
#include <IdentityPrecond.hpp>
#include <Scene.hpp>
#include <PDE.hpp>
#include <PDESystem.hpp>
#include <PDESolution.hpp>
#include <PDEProblem.hpp>
#include <Structured3DMesh.hpp>
#include <MeshOfHexahedra.hpp>
#include <FEMDiscretization.hpp>
#include <FiniteElementTraits.hpp>
#include <BoundaryConditionDiscretizationFEM.hpp>
#include <map>
#include <list>
#include <string>
#include <KrylovSolver.hpp>
#include <MatrixManagement.hpp>
#include <SparseMatrix.hpp>
#include <Timer.hpp>


template <typename CellType>
struct Cellface{
 
  size_t numberOfVertices;

  Cellface();

  size_t size()const{return numberOfVertices;};
  size_t operator()(const size_t& facenum,const size_t& vertexnum)const{

    return face.at(facenum).at(vertexnum);
  }

  std::vector < std::vector<size_t> > face;
};

template <typename CellType>
Cellface<CellType>::Cellface(){
  face.resize(CellType::NumberOfFaces);
  for(size_t i=0;i<CellType::NumberOfFaces;i++)
    face[i].resize(CellType::BorderType::NumberOfVertices);
  if(CellType::NumberOfFaces==4){
    numberOfVertices=3;
    face[0][0] = 1;
    face[0][1] = 2;
    face[0][2] = 3;
    face[1][0] = 3;
    face[1][1] = 2;
    face[1][2] = 0;
    face[2][0] = 0;
    face[2][1] = 1;
    face[2][2] = 3;
    face[3][0] = 2;
    face[3][1] = 1;
    face[3][2] = 0;
  
  }else{
    numberOfVertices=4;
    face[0][0] = 4;
    face[0][1] = 7;
    face[0][2] = 3;
    face[0][3] = 0;
 
    face[1][0] = 1;
    face[1][1] = 2;
    face[1][2] = 6;
    face[1][3] = 5;
 
    face[2][0] = 4;
    face[2][1] = 5;
    face[2][2] = 1;
    face[2][3] = 0;
 
    face[3][0] = 3;
    face[3][1] = 2;
    face[3][2] = 6;
    face[3][3] = 7;
 
    face[4][0] = 0;
    face[4][1] = 1;
    face[4][2] = 2;
    face[4][3] = 3;
 
    face[5][0] = 7;
    face[5][1] = 6;
    face[5][2] = 5;
    face[5][3] = 4;
  }

}

DiscontinuousGalerkinMethod::
DiscontinuousGalerkinMethod()
  :__A(0),
   __b(0),
   __problem(new PDESystem),
   __degreeOfFreedomSet(DegreeOfFreedomDGMSet::Correspondance(1,8,5))
{
  std::ifstream fin("tetra.mesh");

  MeshReader mr(fin);
  __mesh=mr.mesh();

  DegreeOfFreedomDGMSet::Correspondance
    Cr(1,
       (*__mesh).numberOfVertices(),
       (*__mesh).numberOfCells()
       );


  Cr.setUniform((*__mesh).type()==Mesh::tetrahedraMesh?4:8);
  DegreeOfFreedomDGMSet Do(Cr);


  DGPDESolution Sol(Do);
  Discretize(0);
  Compute(Sol);


  std::string lap("laplacian");
  Save(lap,Sol); 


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

  switch(mesh().type()){

  case Mesh::tetrahedraMesh:{
    __discretize<MeshOfTetrahedra>();
    break;
  }

  case Mesh::hexahedraMesh:{
     TinyVector<3, real_t> a(0,0,0);
     TinyVector<3, real_t> b(1,1,1);
     Structured3DMeshShape S(10, 10, 10, a, b);
    __mesh=new Structured3DMesh(S);
    __discretize<Structured3DMesh>();
    break;
  }

  default:{
    fferr(0) << "type: " << mesh().type() << '\n';
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    fferr(0) << "this mesh type is not supported by DGM \n";
    std::exit(1);

  }

  }

}


void
DiscontinuousGalerkinMethod::
Compute (Solution& U)
{
  DGPDESolution& u = static_cast<DGPDESolution&>(U);

  ffout(2) << "Solving the linear system\n";

  SparseMatrix& A=static_cast<SparseMatrix&>(*__A);
  Vector<real_t>& b=static_cast<Vector<real_t>& >(u.values());
  b=static_cast<Vector<real_t>& >(*__b);

  DGKrylovSolver K(A, b);
  K.solve(b, problem());

}

void 
DiscontinuousGalerkinMethod::
Save(std::string & s,Solution& U)
{
  switch(mesh().type()) {
  case Mesh::tetrahedraMesh: {
    __save<MeshOfTetrahedra>(s,U);
    break;
  }
  case Mesh::hexahedraMesh: {
    __save<MeshOfHexahedra>(s,U);
    break;
  }
  case Mesh::cartesianHexahedraMesh: {
    __save<Structured3DMesh>(s,U);
    break;
  }
  default:{
    fferr(0) << "type: " << mesh().type() << '\n';
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    fferr(0) << "this mesh type is not supported by DGM \n";
    std::exit(1);

  }
  }
}


template<typename MeshType>
void 
DiscontinuousGalerkinMethod::
__save(std::string & s,Solution& U)
{
 
  std::string smesh=s + std::string(".mesh");
  std::string bmesh=s + std::string(".bb");
  std::ofstream outmesh(smesh.c_str());
  std::ofstream outbb(bmesh.c_str());
  std::ofstream outelement("Element");  

  size_t NumberOfDLinEachElement=
    MeshType::CellType::NumberOfVertices;

  const MeshType& TH=
    static_cast<const MeshType&>(*__mesh);

  DegreeOfFreedomDGMSet::Correspondance
    Cr(
       1,
       TH.numberOfVertices(),
       TH.numberOfCells()
       );

  Cr.setUniform(NumberOfDLinEachElement);

  DegreeOfFreedomDGMSet Do(Cr);



  outbb<<" 3 1 "
       <<NumberOfDLinEachElement*TH.numberOfCells()
       <<' '<<2<<"\n\n";
  outmesh<< "MeshVersionFormatted 1" <<"\n";
  outmesh<< "Dimension" <<"\n";
  outmesh<< 3 <<"\n";
  outmesh<< "Vertices "
	 <<NumberOfDLinEachElement*TH.numberOfCells()<<"\n";
  outelement<<(NumberOfDLinEachElement==4?
	       "Tetrahedra " :"Hexahedra")<<"\n";
  outelement<<TH.numberOfCells()<<"\n";



  DGPDESolution& u = static_cast<DGPDESolution&>(U);

  Vector<real_t>& Sol=static_cast<Vector<real_t>& >(u.values());



  size_t lab=0;


  for(typename MeshType::const_iterator cItor(TH); not(cItor.end());++cItor)
    {
 
      typename  MeshType::CellType const & K=*cItor;

      size_t num=cItor.number();

      for(size_t l=0;l<K.numberOfVertices();l++){
	const Vertex& v=K(l);
	outmesh<<v.x()<<"\t"<<v.y()<<"\t"<<v.z()<<"\t"<<lab++<<"\n";
	outelement<<Do(0,l,num)+1<<"\t";
	outbb<<Sol[Do(0,l,num)]<<"\n";
      }
      outelement<<0<<"\n";

    }

  outmesh.close();outbb.close();outelement.close();

  char syst[150];
  snprintf(syst,150,"cat Element>>%s",smesh.c_str());
  system(syst);
  system("rm Element");



}




template<typename MeshType>
void 
DiscontinuousGalerkinMethod::
__discretize(){

  typedef typename MeshType::CellType CellType;
  typedef typename MeshType::CellType::BorderType BorderType;
  typedef typename FiniteElementTraits<CellType>::Transformation CellTransformation;
  typedef typename FiniteElementTraits<CellType>::JacobianTransformation CellJacobianTransformation;
  typedef typename FiniteElementTraits<BorderType>::Transformation BorderTransformation;
  typedef typename Connectivity<MeshType>::CellToCellsType CellToCellsConnectivity ;
  typedef typename FiniteElementTraits<CellType>::Type DGFiniteElement;

  ffout(0) << "Discretizing the PDE Problem ... \n"<<" \n";
   
  size_t NumberOfDLinEachElement=
    MeshType::CellType::NumberOfVertices;

  const MeshType& TH=
    static_cast<const MeshType&>(*__mesh);

  DegreeOfFreedomDGMSet::Correspondance
    Cr(1,
       TH.numberOfVertices(),
       TH.numberOfCells()
       );


  Cr.setUniform(NumberOfDLinEachElement);

  DegreeOfFreedomDGMSet Do(Cr);


  ffout(0) << "Reserving the memory ... \n";

  MemoryManager MM;

  bool performAssembling =MM.ReserveMatrix(__A,
					   1,
					   Do.size());


  MM.ReserveVector(__b,
		   1,
		   Do.size());


  DoubleHashedMatrix& A=static_cast<DoubleHashedMatrix&>(*__A);
  Vector<real_t>& b=static_cast<Vector<real_t>& >(*__b);

  const Connectivity<MeshType>& C = TH.connectivity();
  size_t variableNum=0;


  for(typename MeshType::const_iterator cItor(TH); not(cItor.end());++cItor)
    {

      const CellType & K=*cItor;

      size_t num=cItor.number();

      const CellToCellsConnectivity& Neighbours=C.cells(K);

      CellTransformation T(K);
      CellJacobianTransformation J(T);


      size_t size=Do.numberOfDF(variableNum,num);

      Vector<size_t> IndexI(size);

      for(size_t i=0;i<size;i++) IndexI[i]=Do(variableNum,i,num);

      DGFiniteElement DGFEM;


      typename DGFiniteElement::ElementaryMatrix Mk=0;
      typename DGFiniteElement::ElementaryVector Fk,f;


      DGFEM.integrateDWjDWi(Mk,0,0,J);
      DGFEM.integrateDWjDWi(Mk,1,1,J);
      DGFEM.integrateDWjDWi(Mk,2,2,J);
 

      f=1;


      DGFEM.integrateWj(Fk,J,f);

      for(size_t i=0;i<size;i++){
	for(size_t j=0;j<size;j++) A(IndexI[i],IndexI[j])+=Mk(i,j);

	b[IndexI[i]]+=Fk[i];

      }

      /*
	--------------------------------------------------------------
	NEIGHBOURS CONTRIBUTION
	--------------------------------------------------------------
      */ 

      real_t sigma=10000.;
      real_t NIPG=-1.;


      for (unsigned l = 0; l<MeshType::CellType::NumberOfNeighbours; ++l){



	BorderType t;


	Cellface<CellType> face;

	if(t.type()==Cell::triangle3d){
	  Triangle t0(K(face(l,0)),K(face(l,1)),K(face(l,2)));
	  t=reinterpret_cast<BorderType&>(t0);
	}
	else if(t.type()==Cell::quadrangle3d){
	  Quadrangle q0(K(face(l,0)),K(face(l,1)),K(face(l,2)),K(face(l,3)));
	  t=reinterpret_cast<BorderType&>(q0);
	}


	BorderTransformation Tb(t);

	TinyVector< 3 > nl=t.Normal(); 

	Vector<size_t> IndexJ(size);

	if(Neighbours[l]!=0){
	  nl/=2.;
	}


	for (unsigned q = 0; q<Tb.numberOfQuadratureVertices(); ++q){

	  real_t weight = Tb.quadratureWeight(q);   
	  TinyVector< 3, real_t > v = Tb.quadratureVertex (q); 
	  TinyVector< 3, real_t > Xhat;
	  T.invertT (v,Xhat);

	  for(size_t i=0;i<size;i++){

	    real_t wi=DGFEM.W(i,Xhat);

	    real_t dwidn=0;
	    for(size_t ind=0;ind<3;ind++)
	      dwidn +=
		nl[ind]*(
			 DGFEM.dxW(i,Xhat)*J.invJacobian(0,ind)
			 +DGFEM.dyW(i,Xhat)*J.invJacobian(1,ind)
			 +DGFEM.dzW(i,Xhat)*J.invJacobian(2,ind)
			 );

	    for(size_t j=0;j<size;j++){
	      real_t wj=DGFEM.W(j,Xhat);
	      real_t dwjdn=0;
	      for(size_t ind=0;ind<3;ind++)
		dwjdn +=
		  nl[ind]*(
			   DGFEM.dxW(j,Xhat)*J.invJacobian(0,ind)
			   +DGFEM.dyW(j,Xhat)*J.invJacobian(1,ind)
			   +DGFEM.dzW(j,Xhat)*J.invJacobian(2,ind)
			   );

	      A(IndexI[i],IndexI[j])+=
		weight*(
			-wi*dwjdn 
			+NIPG*dwidn*wj 
			+wi*wj*sigma/t.volume()

			);
	    }



	    if(Neighbours[l]!=0){

	      const CellType &Kext=*(Neighbours[l]);

	      CellTransformation Text(Kext);
	      CellJacobianTransformation Jext(Text);

	      Vector<size_t> IndexJ(size);

	      size_t numj=TH.cellNumber(Kext);

#warning TODO TREAT VARING DEGREE OF FREEDOM SIZE

	      for(size_t ji=0;ji<size;ji++)
		IndexJ[ji]=Do(variableNum,ji,numj);

	      TinyVector< 3, real_t > XXhat;
	      Text.invertT (v,XXhat);

	      for(size_t j=0;j<size;j++){
		real_t wj=DGFEM.W(j,XXhat);
		real_t dwjdn=0;
		for(size_t ind=0;ind<3;ind++)
		  dwjdn +=
		    nl[ind]*(
			     DGFEM.dxW(j,XXhat)*Jext.invJacobian(0,ind)
			     +DGFEM.dyW(j,XXhat)*Jext.invJacobian(1,ind)
			     +DGFEM.dzW(j,XXhat)*Jext.invJacobian(2,ind)
			     );

		A(IndexI[i],IndexJ[j])+=
		  weight*(
			  -wi*dwjdn 
			  -NIPG*dwidn*wj 
			  - wi*wj*sigma/t.volume()

			  );
	      }

	    }
	  }
	}
      }
    }

  SparseMatrix* aa = new SparseMatrix(static_cast<DoubleHashedMatrix&>(*__A));
  __A = aa;

}
