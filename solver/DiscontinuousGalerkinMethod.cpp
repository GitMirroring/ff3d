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
#include <DGMDiscretization.hpp>
#include <FiniteElementTraits.hpp>
#include <BoundaryConditionDiscretizationFEM.hpp>
#include <map>
#include <list>
#include <string>
#include <KrylovSolver.hpp>
#include <MatrixManagement.hpp>
#include <SparseMatrix.hpp>
#include <Timer.hpp>


real_t f(const real_t x,const real_t y,const real_t z){return 1.;}
real_t mu(const real_t x,const real_t y,const real_t z){return 1.;}
real_t mass(const real_t x,const real_t y,const real_t z){return 1.;}


DiscontinuousGalerkinMethod::
DiscontinuousGalerkinMethod(ReferenceCounting<Mesh> M,
			    const UserFunction& f,
			    const UserFunction& mu,
			    const UserFunction& u)
  :__A(0),
   __b(0),
   __mesh(M),
   __f(f),
   __mu(mu),
   __u(u),
   __problem(new PDESystem)
{
  std::string meshfile;
  std::cin>>meshfile;
  std::string fout("laplacianOnTetramesh");
  MeshReader mr(meshfile);
  __mesh = mr.mesh();
  if (mesh().type()==Mesh::cartesianHexahedraMesh
      or mesh().type()==Mesh::hexahedraMesh) {
    TinyVector<3, real_t> a(0,0,0);
    TinyVector<3, real_t> b(1,1,1);
    Structured3DMeshShape S(10, 10, 10, a, b);
    __mesh
      = new Structured3DMesh(S,
			     new VerticesCorrespondance(S.numberOfVertices()));
    fout = std::string("laplacianOnHexamesh");
  }

  DegreeOfFreedomDGMSet::Correspondance
    Cr(1,
       (*__mesh).numberOfVertices(),
       (*__mesh).numberOfCells()
       );
  Cr.setUniform((*__mesh).type()==Mesh::tetrahedraMesh?4:8);
  
  DegreeOfFreedomDGMSet Do(Cr);

  DGPDESolution Sol(Do);
   this->Discretize(0);
   this->Compute(Sol);


   std::string lap(fout.c_str());
   this->Save(lap,Sol); 
  
  
}

DiscontinuousGalerkinMethod::
~DiscontinuousGalerkinMethod()
{
  ;
}

//-------------------------------------------------------------------


void
DiscontinuousGalerkinMethod::
Discretize (ConstReferenceCounting<Problem> problem)
{

  switch(mesh().type()){

  case Mesh::tetrahedraMesh:{
     this->__discretize<MeshOfTetrahedra>();
        break;
  }

  case Mesh::hexahedraMesh:{
     this->__discretize<Structured3DMesh>();
    break;
  }

  case Mesh::cartesianHexahedraMesh:{
    this->__discretize<Structured3DMesh>();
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

//-------------------------------------------------------------------


void
DiscontinuousGalerkinMethod::
Compute (Solution& U)
{

  ParameterCenter::instance().set("bicg::epsilon", 1E-15);
  ParameterCenter::instance().set("bicg::maxiter", 2000);

  DGPDESolution& u = static_cast<DGPDESolution&>(U);


  ffout(2) << "Solving the linear system\n";

  SparseMatrix& A=static_cast<SparseMatrix&>(*__A);
  Vector<real_t>& b=static_cast<Vector<real_t>& >(u.values());
  b=static_cast<Vector<real_t>& >(*__b);
  
  DGKrylovSolver K(A, b);
  K.solve(b, problem());
}

//-------------------------------------------------------------------



void 
DiscontinuousGalerkinMethod::
Save(std::string & s,Solution& U)
{
  switch(mesh().type()) {
  case Mesh::tetrahedraMesh: {
    this->__save<MeshOfTetrahedra>(s,U);
    break;
  }
  case Mesh::hexahedraMesh: {
    this->__save<MeshOfHexahedra>(s,U);
    break;
  }
  case Mesh::cartesianHexahedraMesh: {
    this->__save<Structured3DMesh>(s,U);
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


//-------------------------------------------------------------------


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
//-------------------------------------------------------------------


template<typename MeshType>
void 
DiscontinuousGalerkinMethod::
__discretize(){


DivMuGrad divmugrad(new  UserFunction(mu));
MassOperator massop(new  UserFunction(mass));


  ffout(0) << "Reserving the memory ... \n";

  const MeshType& TH=
    static_cast<const MeshType&>(*__mesh);

  DegreeOfFreedomDGMSet::Correspondance
    Cr(1,
       TH.numberOfVertices(),
       TH.numberOfCells()
       );

const size_t NumberOfDLinEachElement=
    MeshType::CellType::NumberOfVertices;


  Cr.setUniform(NumberOfDLinEachElement);

  DegreeOfFreedomDGMSet Do(Cr);

  const Connectivity<MeshType>& C = TH.connectivity();
 
  MemoryManager MM;

  bool performAssembling =MM.ReserveMatrix(__A,
					   1,
					   Do.size());


  MM.ReserveVector(__b,
		   1,
		   Do.size());


 ffout(0) << "Discretizing the PDE Problem ... \n"<<" \n";

 ReferenceCounting<DGMDiscretization<MeshType> > DGM
    = new DGMDiscretization<MeshType>(problem(),
				      dynamic_cast<MeshType&>(mesh()),
				      *__A,*__b, Do,C);

 (*DGM).getDivMuGrad(divmugrad);
 (*DGM).getMassOperator(massop);
 (*DGM).getRHS(f);

 (*DGM).assembleMatrix();
 (*DGM).assembleSecondMember();

  SparseMatrix* aa = new SparseMatrix(static_cast<DoubleHashedMatrix&>(*__A));
  __A = aa;

}
