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
#include <BoundaryConditionDiscretizationFEM.hpp>
#include <map>
#include <list>
#include <string>
#include <KrylovSolver.hpp>
#include <MatrixManagement.hpp>
#include <SparseMatrix.hpp>
#include <Timer.hpp>


real_t somme(const real_t x,const real_t y,const real_t z){
  return (1-(x-0.5)*(x-0.5) -(y-0.5)*(y-0.5) -(z-0.5)*(z-0.5));
}
real_t produit(const real_t x,const real_t y,const real_t z){

  return (x * y * z);
}

DiscontinuousGalerkinMethod::
DiscontinuousGalerkinMethod()
  :__degreeOfFreedomSet(DegreeOfFreedomDGMSet::Correspondance(1,8,5)),
   __problem(new PDESystem),
   __A(0),__b(0)
{
  std::ifstream fin("tetra.mesh");
   MeshReader mr(fin);
 __mesh=mr.mesh();

 const MeshOfTetrahedra& Tetra = dynamic_cast<const MeshOfTetrahedra&>(*__mesh);
  
size_t numberOfVariables,numberOfVertices,numberOfCells;
numberOfVariables=1;
numberOfVertices=Tetra.numberOfVertices();
numberOfCells=Tetra.numberOfCells();
DegreeOfFreedomDGMSet::Correspondance
Cr(numberOfVariables,numberOfVertices,numberOfCells);
Cr.setUniform();
DegreeOfFreedomDGMSet Do(Cr);


 ffout(0) << "Discretizing the PDE Problem ... \n"<<Do.numberOfCells()<<" \n";

 ffout(0) << "Discretizing the PDE Problem ... \n"<<Do.size()<<" \n";


////////////////////////////////////////////////////////////////////////
// test DegreeOfFreedomDGMSet
/////////////////////////////////////////////////////////////////////////

   /*
size_t numberOfVariables,numberOfVertices,numberOfCells;
numberOfVariables=1;
numberOfVertices=Tetras.numberOfVertices();
numberOfCells=Tetras.numberOfCells();
DegreeOfFreedomDGMSet::Correspondance
Cr(numberOfVariables,numberOfVertices,numberOfCells);
Cr.setUniform();

DegreeOfFreedomDGMSet DOF(Cr); 

ffout(0)<<" DOF.size()"<<DOF.size()<<"\n";
ffout(0)<<" DOF(0,3,2)"<<DOF(0,3,2)<<"\n";
ffout(0)<<" DOF(0,3,4)"<<DOF(0,3,4)<<"\n";
ffout(0)<<" DOF(0,2,3)"<<DOF(0,2,3)<<"\n";
ffout(0)<<"numberOfVariables "<<DOF.numberOfVariables()<<"\n";
ffout(0)<<"numberOfVertices "<<DOF.numberOfVertices()<<"\n";
ffout(0)<<"numberOfCells "<<DOF.numberOfCells()<<"\n";

   */

////////////////////////////////////////////////////////////
// test DGPDESolution
///////////////////////////////////////////////////////////
  /*
 DGPDESolution U(DOF);

 std::vector<ReferenceCounting<DGMUserFunction> >func(1);

 DGMUserFunction ff(__mesh,produit);


  ReferenceCounting<DGMUserFunction> F(&ff) ;

 
ffout(0)<<" F(0,0) "<<(*F)(0,0)<<"\n";
ffout(0)<<" F(0,1) "<<(*F)(0,1)<<"\n";
ffout(0)<<" F(0,2) "<<(*F)(0,2)<<"\n";
ffout(0)<<" F(0,3) "<<(*F)(0,3)<<"\n";

func[0]=F;
U.setUserFunction(func);

 Vector<real_t> sol(static_cast<Vector<real_t>&>(U.values()));

   ffout(0)<<" pour tous les sommets "<<sol<<"\n";
*/


// std::vector<ReferenceCounting<DGMUserFunction> >gunc(1);

// DGMUserFunction ff2(__mesh,0.0);
// ReferenceCounting<DGMUserFunction> Gg(&ff2) ;
//  gunc[0]=Gg; 

// U.getUserFunction(func);

// ffout(0)<<"fontion produit des composantes\n";
//ffout(0)<<(*func[0])(3,0)<<"\n";


///////////////////////////////////////////////////////
// test DGMUserFunction
// problems avec la liberation de pointeur 
// probablement a cause du cast sur le maillage
////////////////////////////////////////////////////////



//    FEMUserFunction G(__mesh,produit);
//    size_t l0=Tetras.vertexNumber(Tetras.cell(0)(0));
//    size_t l1=Tetras.vertexNumber(Tetras.cell(0)(1));
//    size_t l2=Tetras.vertexNumber(Tetras.cell(0)(2));
//    size_t l3=Tetras.vertexNumber(Tetras.cell(0)(3));
  
//    ffout(0)<<" G[0] "<<G[l0]<<"\n";
// ffout(0)<<" G[1] "<<G[l1]<<"\n";
// ffout(0)<<" G[2] "<<G[l2]<<"\n";
// ffout(0)<<" G[3] "<<G[l3]<<"\n";

//  FEMUserFunction G1(__mesh,somme);

//    ffout(0)<<" G1[0] "<<G1[l0]<<"\n";
// ffout(0)<<" G1[1] "<<G1[l1]<<"\n";
// ffout(0)<<" G1[2] "<<G1[l2]<<"\n";
// ffout(0)<<" G1[3] "<<G1[l3]<<"\n";

 

//   DGMUserFunction H(__mesh,somme);

// ffout(0)<<" H(0,0) "<<H(0,0)<<"\n";
// ffout(0)<<" H(0,1) "<<H(0,1)<<"\n";
// ffout(0)<<" H(0,2) "<<H(0,2)<<"\n";
// ffout(0)<<" H(0,3) "<<H(0,3)<<"\n";



/////////////////////////////////////////////////////
// test de DGKrylovSolver
////////////////////////////////////////////////////
/*
 DoubleHashedMatrix M(3,3);
  M(0,0)=2; M(0,1)=1;M(2,2)=1;
  M(1,0)=1;M(1,1)=2;

  SparseMatrix M2(M);

  Vector<double> b(3),x(3);
  b[0]=3;b[1]=3;b[2]=1;x[0]=x[1]=0;x[2]=0;

  DGKrylovSolver KS(M2,b);
PDESystem P;
 KS.solve(x,P);
 ffout(0)<<"solution:\n"<<x<<"\n";
*/

////////////////////////////////////////////////////////////
// essai de recuperation d'un problem
///////////////////////////////////////////////////////////

   /*

PDESystem Pdesy;

BoundaryConditionSet bc;

//Boundary

BoundarySurfaceMesh bsm(&const_cast<SurfaceMeshOfTriangles&>(Tetras.surfaceMesh()));

//PDECondition

 ReferenceCounting<UserFunction> uf=new UserFunction(produit);
Dirichlet gd(uf ,0);

//BoundaryCondition

 BoundaryCondition bbc(&gd,&bsm);

bc.addBoundaryCondition(&bbc);

//PDE

 VectorialPDEOperator vpde(1);
 vpde[0].add((new DivMuGrad(uf)));


 PDE pde(vpde,produit);

 Pdesy.add(new PDEProblem(&pde,&bc));

   */

 // ffout(0)<<"numberOfEquations "<<Pdesy.numberOfEquations()<<"\n";
 // ffout(0)<<"numberOfUnknown "<<Pdesy.numberOfUnknown()<<"\n";


 ///////////////////////////////////////////////////
 // essai de migration dans la classe PDEsystem
 ////////////////////////////////////////////////////

 //  ffout(0)<<"condition  "<<Pdesy.boundaryConditionSet(0)[0].condition()<<"\n";
 //  ffout(0)<<"boundary  "<<Pdesy.boundaryConditionSet(0)[0].boundary()<<"\n";



 
/////////////////////////////////////////////////////
// essai resolution du Laplacien
/////////////////////////////////////////////////////

     DGPDESolution Sol(Do);
     Discretize(0);
     Compute(Sol);



   //verification de la bonne definition des DL
   //et la fonction save

 //  

//   std::vector<ReferenceCounting<DGMUserFunction> >func(1);
 

//   DGMUserFunction ff(reinterpret_cast<Mesh*>
// (&const_cast<MeshOfTetrahedra&>(Tetra)),somme);

//  ReferenceCounting<DGMUserFunction> F(&ff);
// func[0]=F;
// Sol.setUserFunction(func);

// fin verification 

  std::string lap("laplacian");
  Save(lap,Sol); 


////////////////////////////////////////////////////////////////////////////////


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


ffout(0) << "Discretizing the PDE Problem ... \n"<<__degreeOfFreedomSet.size()<<" \n";
   

assert((*__mesh).type()==Mesh::tetrahedraMesh);

const MeshOfTetrahedra& Tetras 
= dynamic_cast<const MeshOfTetrahedra&>(*__mesh);

size_t numberOfVariables,numberOfVertices,numberOfCells;
numberOfVariables=1;
numberOfVertices=Tetras.numberOfVertices();
numberOfCells=Tetras.numberOfCells();
DegreeOfFreedomDGMSet::Correspondance
Cr(numberOfVariables,numberOfVertices,numberOfCells);
Cr.setUniform();
DegreeOfFreedomDGMSet Do(Cr);


   
MemoryManager MM;

bool performAssembling =MM.ReserveMatrix(__A,
					   1,
					   Do.size());


 MM.ReserveVector(__b,
		   1,
		  Do.size());

  ffout(0) << "Discretizing the PDE Problem ... \n";


///////////////////////////////////////////////////////////////
//                                                           //  
//              ASSEMBLING THE MATRIX FOR LAPLACIAN          // 
//                                                           //   
///////////////////////////////////////////////////////////////



DoubleHashedMatrix& A=static_cast<DoubleHashedMatrix&>(*__A);
Vector<real_t>& b=static_cast<Vector<real_t>& >(*__b);



const Connectivity<MeshOfTetrahedra>& C = Tetras.connectivity();
size_t variableNum=0;

for (MeshOfTetrahedra::const_iterator cItor(Tetras); not(cItor.end());++cItor){


const Tetrahedron& K=*cItor;

size_t num=cItor.number();
const Connectivity<MeshOfTetrahedra>::CellToCellsType& Neighbours=C.cells(K);

ConformTransformationP1Tetrahedron T(K);
ConformTransformationP1TetrahedronJacobian J(T);

//  size_t size=__degreeOfFreedomSet.numberOfDF(variableNum,num);

size_t size=Do.numberOfDF(variableNum,num);

 Vector<size_t> IndexI(size);

 for(size_t i=0;i<size;i++) IndexI[i]=Do(variableNum,i,num);

 P1FiniteElement P1FEM;
 P1FiniteElement::ElementaryMatrix Mk=0;
 P1FiniteElement::ElementaryVector Fk,f;
 P1FEM.integrateDWjDWi(Mk,0,0,J);
 P1FEM.integrateDWjDWi(Mk,1,1,J);
 P1FEM.integrateDWjDWi(Mk,2,2,J);
 
 // ffout(0)<<" mat elementaire "<<num<<"\n"<<Mk<<"\n";

 f=1;


 P1FEM.integrateWj(Fk,J,f);

 //ffout(0)<<" vect elementaire "<<Fk<<"\n";

 for(size_t i=0;i<size;i++){
  for(size_t j=0;j<size;j++) A(IndexI[i],IndexI[j])+=Mk(i,j);

 b[IndexI[i]]+=Fk[i];

 }



/*
--------------------------------------------------------------
                             LES VOISINS
--------------------------------------------------------------
*/ 


 real_t sigma=10000.;
 real_t NIPG=1.;

   size_t __face[4][3];
   __face[0][0] = 1;
   __face[0][1] = 2;
   __face[0][2] = 3;
   __face[1][0] = 3;
   __face[1][1] = 2;
   __face[1][2] = 0;
   __face[2][0] = 0;
   __face[2][1] = 1;
   __face[2][2] = 3;
   __face[3][0] = 2;
   __face[3][1] = 1;
   __face[3][2] = 0;


 for (unsigned l = 0; l<Tetrahedron::NumberOfNeighbours; ++l){

 Triangle t(K(__face[l][0]),K(__face[l][1]),K(__face[l][2]));

ConformTransformationP1Triangle Tb(t);


//ConformTransformationP1TriangleJacobian Jb(Tb);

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

  real_t wi=P1FEM.W(i,Xhat);

 real_t dwidn=0;
 for(size_t ind=0;ind<3;ind++)
dwidn +=
nl[ind]*(
        P1FEM.dxW(i,Xhat)*J.invJacobian(0,ind)
       +P1FEM.dyW(i,Xhat)*J.invJacobian(1,ind)
       +P1FEM.dzW(i,Xhat)*J.invJacobian(2,ind)
         );





 //============== INSIDE BOUNDARY PART  ==============//

  for(size_t j=0;j<size;j++){
    real_t wj=P1FEM.W(j,Xhat);
 real_t dwjdn=0;
 for(size_t ind=0;ind<3;ind++)
dwjdn +=
nl[ind]*(
        P1FEM.dxW(j,Xhat)*J.invJacobian(0,ind)
       +P1FEM.dyW(j,Xhat)*J.invJacobian(1,ind)
       +P1FEM.dzW(j,Xhat)*J.invJacobian(2,ind)
         );

 A(IndexI[i],IndexI[j])+=
   weight*(
	   -wi*dwjdn 
	   +NIPG*dwidn*wj 
	   +wi*wj*sigma/t.volume()

	   );
}


//======== NEIGHBOURING  BOUNDARY CONTRIBUTION ==============// 

  if(Neighbours[l]!=0){

const Tetrahedron& Kext=*(Neighbours[l]);

ConformTransformationP1Tetrahedron Text(Kext);
ConformTransformationP1TetrahedronJacobian Jext(Text);
Vector<size_t> IndexJ(size);

 size_t numj=Tetras.cellNumber(Kext);

#warning TODO TREAT VARING DEGREE OF FREEDOM SIZE

 for(size_t ji=0;ji<size;ji++)
 IndexJ[ji]=Do(variableNum,ji,numj);



TinyVector< 3, real_t > XXhat;
Text.invertT (v,XXhat);

 for(size_t j=0;j<size;j++){
    real_t wj=P1FEM.W(j,XXhat);
 real_t dwjdn=0;
 for(size_t ind=0;ind<3;ind++)
dwjdn +=
nl[ind]*(
        P1FEM.dxW(j,XXhat)*Jext.invJacobian(0,ind)
       +P1FEM.dyW(j,XXhat)*Jext.invJacobian(1,ind)
       +P1FEM.dzW(j,XXhat)*Jext.invJacobian(2,ind)
         );

 A(IndexI[i],IndexJ[j])+=
   weight*(
	   -wi*dwjdn 
	   -NIPG*dwidn*wj 
	   - wi*wj*sigma/t.volume()

	   );
}

  }// end neighbouring ...



}// end i

}// end qudrturepoint




}//end l (all the neighbourgh)


}// end loops over tetra




 SparseMatrix* aa = new SparseMatrix(static_cast<DoubleHashedMatrix&>(*__A));
__A = aa;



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
assert((*__mesh).type()==Mesh::tetrahedraMesh);

const MeshOfTetrahedra& Tetras 
= dynamic_cast<const MeshOfTetrahedra&>(*__mesh);

DGPDESolution& u = static_cast<DGPDESolution&>(U);

 Vector<real_t>& Sol=static_cast<Vector<real_t>& >(u.values());


 std::string smesh=s + std::string(".mesh");
 std::string bmesh=s + std::string(".bb");

  std::ofstream outmesh(smesh.c_str());
  std::ofstream outbb(bmesh.c_str());
  std::ofstream outtetra("tetra");

outbb<<" 3 1 "<<4* Tetras.numberOfCells()<<' '<<2<<"\n\n";
outmesh<< "MeshVersionFormatted 1" <<"\n";
outmesh<< "Dimension" <<"\n";
outmesh<< 3 <<"\n";
outmesh<< "Vertices " << 4* Tetras.numberOfCells() <<"\n";

outtetra<< "Tetrahedra " <<Tetras.numberOfCells()<<"\n";


size_t numberOfVariables,numberOfVertices,numberOfCells;
numberOfVariables=1;
numberOfVertices=Tetras.numberOfVertices();
numberOfCells=Tetras.numberOfCells();
DegreeOfFreedomDGMSet::Correspondance
Cr(numberOfVariables,numberOfVertices,numberOfCells);
Cr.setUniform();
DegreeOfFreedomDGMSet Do(Cr);

 size_t lab=0;

for (MeshOfTetrahedra::const_iterator cItor(Tetras);
 not(cItor.end());++cItor)
{
 
const Tetrahedron& K=*cItor;

size_t num=cItor.number();

 for(size_t l=0;l<K.numberOfVertices();l++){
 const Vertex& v=K(l);
 outmesh<<v.x()<<"\t"<<v.y()<<"\t"<<v.z()<<"\t"<<lab++<<"\n";
 outtetra<<Do(0,l,num)+1<<"\t";
 outbb<<Sol[Do(0,l,num)]<<"\n";
}
outtetra<<0<<"\n";

}

 outmesh.close();outbb.close();outtetra.close();

char syst[150];
  snprintf(syst,150,"cat tetra>>%s",smesh.c_str());
  system(syst);
  system("rm tetra");

}


