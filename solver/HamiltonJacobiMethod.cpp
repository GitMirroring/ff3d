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

#include <Structured3DMesh.hpp>
#include <MeshOfTetrahedra.hpp>
#include <HamiltonJacobiMethod.hpp>

#include <fstream>


void H(const Structured3DMesh& x,const Vector <TinyVector<3, real_t> >& p,Vector<real_t> & Hxp)
{
  for (size_t i=0; i<x.numberOfVertices(); ++i) 
    {
      Hxp[i]=std::sqrt(std::pow(p[i][0],2)+std::pow(p[i][1],2)+std::pow(p[i][2],2))-1.;
    }
};

template <>  
void HamiltonJacobiMethod::__discretize<Structured3DMesh> ()
{

};

template <>  
void HamiltonJacobiMethod::__discretize<MeshOfHexahedra> ()
{
  
};

template <>  
void HamiltonJacobiMethod::__discretize<MeshOfTetrahedra> ()
{
  
};



/*
template <typename MeshType>
void HamiltonJacobiMethod::__discretize ()
{

};

template <typename MeshType>
void HamiltonJacobiMethod::__discretize ()
{

};
*/

void HamiltonJacobiMethod::Discretize (ConstReferenceCounting<Problem> Pb)
{
  __problem = Pb;


  switch (mesh().type()) {
  case Mesh::cartesianHexahedraMesh: {
    this->__discretize<Structured3DMesh>();
    break;
  }
  case Mesh::hexahedraMesh: {
    this->__discretize<MeshOfHexahedra>();
    break;
  }
  case Mesh::tetrahedraMesh: {
    this->__discretize<MeshOfTetrahedra>();
    break;
  }
  default: {
    fferr(0) << "type: " << mesh().type() << '\n';
    fferr(0) << "alors:" << Mesh::tetrahedraMesh << '\n';
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    fferr(0) << "this mesh type is not supported by standard HJ\n";
    std::exit(1);
  }
  }
}



template <typename MeshType>
void compute(const MeshType& m, Vector<real_t>& u)
{
  fferr(0) << __FILE__ << ":" << __LINE__ << ": not implemented!\n";
  std::exit(1);
}

template <>
void compute(const Structured3DMesh& mesh,
	     Vector<real_t>& u)
{
  const size_t& nx = mesh.shape().nx();
  const size_t& ny = mesh.shape().ny();
  const size_t& nz = mesh.shape().nz();

  const real_t& hx = mesh.shape().hx();
  const real_t& hy = mesh.shape().hy();
  const real_t& hz = mesh.shape().hz();

  const real_t& i2hx =1./hx/2;
  const real_t& i2hy =1./hy/2;
  const real_t& i2hz =1./hz/2;

  Vector<real_t> up(mesh.numberOfVertices());
  Vector<real_t> Hxp(mesh.numberOfVertices());
   
  //  TinyVector<3, Vector<real_t> > p(mesh.numberOfVertices());
  Vector< TinyVector<3,real_t> > p(mesh.numberOfVertices());
  TinyVector<3> alpha(mesh.numberOfVertices());
  
  Vector<bool> okijk(mesh.numberOfVertices());
  
  okijk=true;

  size_t nptcvg(nx*ny*nz);
  //  std::cerr <<  " Init " << "\n" ;
    
  u = 0;
  up= 0;
  p = TinyVector<3,real_t>(0,0,0);
  const real_t tolr=1e-3;
  const size_t itermax=500;

  for (size_t iter=0; iter<itermax; ++iter) 
    {      
      if (nptcvg==0) break;
      
      //      std::cerr <<  " Calcul Grad " << "\n" ;
      for (size_t i=1; i<nx-1; ++i) {
	for (size_t j=1; j<ny-1; ++j) {
	  for (size_t k=1; k<nz-1; ++k) 
	    {
	      size_t numberijk = mesh.vertexNumber(mesh.vertex(i,j,k));

	      size_t numberipjk = mesh.vertexNumber(mesh.vertex(i+1,j,k));
	      size_t numberimjk = mesh.vertexNumber(mesh.vertex(i-1,j,k));
	      
	      p[numberijk][0]=i2hx*(u[numberipjk]-u[numberimjk]);

	      size_t numberijpk = mesh.vertexNumber(mesh.vertex(i,j+1,k));
	      size_t numberijmk = mesh.vertexNumber(mesh.vertex(i,j-1,k));
	      p[numberijk][1]=i2hy*(u[numberijpk]-u[numberijmk]);

	      size_t numberijkp = mesh.vertexNumber(mesh.vertex(i,j,k+1));
	      size_t numberijkm = mesh.vertexNumber(mesh.vertex(i,j,k-1));
	      p[numberijk][2]=i2hz*(u[numberijkp]-u[numberijkm]);

	    }
	}
      }
      
      //      std::cerr << " Avant H " << "\n";

      H(mesh,p,Hxp);

      //      std::cerr << " Apres H " << "\n";
  
      for (size_t i=1; i<nx-1; ++i) {
	for (size_t j=1; j<ny-1; ++j) {
	  for (size_t k=1; k<nz-1; ++k) 
	    {	
	      size_t numberijk = mesh.vertexNumber(mesh.vertex(i,j,k));
	      
	      if (okijk[numberijk])
		{
		  size_t numberipjk = mesh.vertexNumber(mesh.vertex(i+1,j,k));
		  size_t numberimjk = mesh.vertexNumber(mesh.vertex(i-1,j,k));
		  
		  real_t uip=u[numberipjk];
		  real_t uim=u[numberimjk];
		  
		  size_t numberijpk = mesh.vertexNumber(mesh.vertex(i,j+1,k));
		  size_t numberijmk = mesh.vertexNumber(mesh.vertex(i,j-1,k));
		  
		  real_t ujp=u[numberijpk];
		  real_t ujm=u[numberijmk];
		  
		  size_t numberijkp = mesh.vertexNumber(mesh.vertex(i,j,k+1));
		  size_t numberijkm = mesh.vertexNumber(mesh.vertex(i,j,k-1));
		  
		  real_t ukp=u[numberijkp];
		  real_t ukm=u[numberijkm];
		  
		  real_t alfa1=1.;
		  real_t alfa2=1.;
		  real_t alfa3=1.;
		  /*
		    real_t ux1=(uip-uim)/hx/2.;
		    real_t ux2=(ujp-ujm)/hy/2.;
		    real_t ux3=(ukp-ukm)/hz/2.;
		  */
		  real_t coefden=(alfa1/hx+alfa2/hy+alfa3/hz);
		  
		  //		  real_t H=sqrt(ux1*ux1+ux2*ux2+ux3*ux3)-1.;
		  
		  up[numberijk]=-Hxp[numberijk]+.5*(alfa1*(uip+uim)/hx+alfa2*(ujp+ujm)/hy+alfa3*(ukp+ukm)/hz);
		  up[numberijk]/=coefden;
		  
		  real_t er1=std::abs(up[numberijk]-u[numberijk]);
		  
		  real_t erl=er1/(std::abs(u[numberijk])+1e-20);
		  if (erl<tolr)
		    {
		      okijk[numberijk]=false;		      
		      nptcvg--;
		    } 	
		}
	    }
	}
      }
      
      u=up;
    }
}

HamiltonJacobiMethod::
HamiltonJacobiMethod()
{
  ffout(0) << "running Hamilton Jacobi\n";

  TinyVector<3, real_t> a(0,0,0);
  TinyVector<3, real_t> b(1,1,1);

  const size_t nx = 30;
  const size_t ny = 30;
  const size_t nz = 30;

  Structured3DMeshShape shape(nx, ny, nz, a, b);
  Structured3DMesh mesh(shape,
			new VerticesCorrespondance(shape.numberOfVertices()));

  Vector<real_t> u(mesh.numberOfVertices());

  compute(mesh, u);

  std::ofstream solVisu("SOL_3D_HJ.mtv");
  for (size_t i=0; i<mesh.numberOfVertices(); ++i) 
    solVisu << u[i] << '\n';

  std::ofstream solDX("SOL_3D_HJ.general");
  
  solDX << " file=SOL_3D_HJ.mtv" << "\n";//<< os.name() << "\n";
  solDX << " grid = " << nx << " x " << ny << " x " << nz << "\n";
  solDX << " format = ascii" << "\n";
  solDX << " interleaving = record" << "\n";
  solDX << " majority = column " << "\n";
  //  solDX << " header = lines 6 " << "\n";
  solDX << " field = field0 " << "\n";
  solDX << " structure = scalar " << "\n";
  solDX << " type = float " << "\n";
  solDX << " dependency = positions " << "\n";
  solDX << " positions = regular, regular, regular "<< mesh.shape().a(0) << "," << mesh.shape().b(0) << "," <<  mesh.shape().a(1) << "," << mesh.shape().b(1) << "," <<  mesh.shape().a(2) << "," << mesh.shape().b(2) <<  "\n";
 
  solDX << "\n";
  solDX << "end" << "\n";    


}
