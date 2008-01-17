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

#include <SpectralFEMPreconditioner.hpp>

#include <Structured3DMesh.hpp>
#include <SpectralMesh.hpp>

#include <DiscretizationType.hpp>
#include <DegreeOfFreedomSetBuilder.hpp>

#include <MatrixManagement.hpp>
#include <SolverInformationCenter.hpp>

#include <FEMDiscretization.hpp>
#include <BoundaryConditionDiscretizationFEM.hpp>

#include <ScalarDiscretizationTypeSpectral.hpp>

#include <SpectralConformTransformation.hpp>
#include <LegendreBasis.hpp>

#include <IdentityPrecond.hpp>
#include <DiagPrecond.hpp>
#include <ConjugateGradient.hpp>

#include <FEMFunctionBuilder.hpp>
#include <FEMFunction.hpp>

#include <VariationalProblem.hpp>
#include <ScalarFunctionConstant.hpp>
#include <VariationalOperatorAlphaUV.hpp>
#include <VariationalOperatorFV.hpp>

#include <SpectralLegendreDiscretizationConform.hpp>
#include <BoundaryConditionDiscretizationSpectralConform.hpp>

class SpectralFEMPreconditioner::Internal
{
private:
  const Problem& __problem;

  void __legendreToLagrange(const SpectralMesh& mesh,
			    const Structured3DVector<real_t>& legendre,
			    Structured3DVector<real_t>& lagrange) const
  {
    
    TinyVector<3, ConstReferenceCounting<LegendreBasis> > legendreBasis;
    legendreBasis[0] = new LegendreBasis(mesh.degree(0));
    legendreBasis[1] = new LegendreBasis(mesh.degree(1));
    legendreBasis[2] = new LegendreBasis(mesh.degree(2));


    TinyVector<3,Vector<Vector<real_t> > >  legendreBaseValues;
    legendreBaseValues[0].resize(mesh.shape().nx());
    legendreBaseValues[1].resize(mesh.shape().ny());
    legendreBaseValues[2].resize(mesh.shape().nz());

    for(size_t i=0; i<3; ++i) {
      for(size_t j=0; j<mesh.shape().shape()[i]; ++j){
	// Compute position of vertex j in direction i
	TinyVector<3,size_t> index(0,0,0);
	index[i] = j;
	const size_t vertexNumber = mesh.shape().shape()(index);
	real_t xj = mesh.vertex(vertexNumber)[i];

	legendreBaseValues[i][j].resize(legendreBasis[i]->dimension());
	legendreBasis[i]->getValues(xj,legendreBaseValues[i][j]);
      }
    }

    const Structured3DVector<real_t>& u_ijk = legendre;

    Structured3DVector<real_t> u_ijt(Array3DShape(legendreBasis[0]->dimension(),
						  legendreBasis[1]->dimension(),
						  mesh.shape().nz()));
    u_ijt=0;

    {
      for (size_t i=0; i< legendreBasis[0]->dimension(); ++i) {
	for (size_t j=0; j< legendreBasis[1]->dimension(); ++j) {
	  for (size_t k=0; k< legendreBasis[2]->dimension(); ++k) {
	    const real_t& u_ijk_value = u_ijk(i,j,k);
	    for (size_t t=0; t< mesh.shape().nz(); ++t) {
	      u_ijt(i,j,t) += u_ijk_value * legendreBaseValues[2][t][k];
	    }
	  }
	}
      }
    }

    Structured3DVector<real_t> u_ist(Array3DShape(legendreBasis[0]->dimension(),
						  mesh.shape().ny(),
						  mesh.shape().nz()));
    u_ist=0;

    for (size_t i=0; i<legendreBasis[0]->dimension(); ++i) {
      for (size_t j=0; j<legendreBasis[1]->dimension(); ++j) {
	for (size_t t=0; t<mesh.shape().nz(); ++t) {
	  const real_t& u_ijt_value = u_ijt(i,j,t);
	  for (size_t s=0; s<mesh.shape().ny(); ++s) {
	    u_ist(i,s,t) += u_ijt_value*legendreBaseValues[1][s][j];
	  }
	}
      }
    }

    Structured3DVector<real_t>& u_rst = lagrange;
    u_rst=0;
    
    for (size_t i=0; i<legendreBasis[0]->dimension(); ++i) {
      for (size_t s=0; s<mesh.shape().ny(); ++s) {
	for (size_t t=0; t<mesh.shape().nz(); ++t) {
          const real_t& u_ist_value = u_ist(i,s,t);
	  for (size_t r=0; r<mesh.shape().nx(); ++r) {
	    u_rst(r,s,t) += u_ist_value*legendreBaseValues[0][r][i];
	  }
	}
      }
    }
  }

  void __lagrangeToLegendre(const SpectralMesh& mesh,
			    const Structured3DVector<real_t>& lagrange,
			    Structured3DVector<real_t>& legendre) const
  {
    TinyVector<3, ConstReferenceCounting<LegendreBasis> > legendreBasis;
    legendreBasis[0] = new LegendreBasis(mesh.degree(0));
    legendreBasis[1] = new LegendreBasis(mesh.degree(1));
    legendreBasis[2] = new LegendreBasis(mesh.degree(2));

    TinyVector<3, ConstReferenceCounting<GaussLobatto> > gaussLobatto;
    gaussLobatto[0] = new GaussLobatto(legendreBasis[0]->degree());
    gaussLobatto[1] = new GaussLobatto(legendreBasis[1]->degree());
    gaussLobatto[2] = new GaussLobatto(legendreBasis[2]->degree());

    TinyVector<3,Vector<Vector<real_t> > >  legendreBaseValues;
    legendreBaseValues[0].resize(mesh.shape().nx());
    legendreBaseValues[1].resize(mesh.shape().ny());
    legendreBaseValues[2].resize(mesh.shape().nz());

    for(size_t i=0; i<3; ++i) {
      for(size_t j=0; j<mesh.shape().shape()[i]; ++j){
	// Compute position of vertex j in direction i
	TinyVector<3,size_t> index(0,0,0);
	index[i] = j;
	const size_t vertexNumber = mesh.shape().shape()(index);
	real_t xj = mesh.vertex(vertexNumber)[i];

	legendreBaseValues[i][j].resize(legendreBasis[i]->dimension());
	legendreBasis[i]->getValues(xj,legendreBaseValues[i][j]);
      }
    }

    const Structured3DVector<real_t>& u_rst = lagrange;

    Structured3DVector<real_t> u_rsk(Array3DShape(mesh.shape().nx(),
						  mesh.shape().ny(),
						  legendreBasis[2]->dimension()));
    u_rsk = 0;
    
    {
      for (size_t r=0; r < mesh.shape().nx(); ++r) {
	for (size_t s=0; s < mesh.shape().ny(); ++s) {
	  for (size_t t=0; t < mesh.shape().nz(); ++t) {
	    const real_t& wt = gaussLobatto[2]->weight(t);
	    const real_t u_rst_value = u_rst(r,s,t) * wt;
	    for (size_t k=0; k<legendreBasis[2]->dimension(); ++k) {
	      u_rsk(r,s,k) += u_rst_value * legendreBaseValues[2][t][k];
	    }
	  }
	}
      }
    }

    Structured3DVector<real_t> u_rjk(Array3DShape(mesh.shape().nx(),
						  legendreBasis[1]->dimension(),
						  legendreBasis[2]->dimension()));
    u_rjk = 0;
    
    {
      for (size_t r=0; r < mesh.shape().nx(); ++r) {
	for (size_t s=0; s < mesh.shape().ny(); ++s) {
	  const real_t& ws = gaussLobatto[1]->weight(s);
	  for (size_t k=0; k < legendreBasis[2]->dimension(); ++k) {
	    const real_t u_rsk_value = u_rsk(r,s,k) * ws;
	    for (size_t j=0; j<legendreBasis[1]->dimension(); ++j) {
	      u_rjk(r,j,k) += u_rsk_value * legendreBaseValues[1][s][j];
	    }
	  }
	}
      }
    }

    Structured3DVector<real_t>& u_ijk = legendre;
    {
      for (size_t r=0; r < mesh.shape().nx(); ++r) {
	const real_t& wr = gaussLobatto[0]->weight(r);
	for (size_t j=0; j < legendreBasis[1]->dimension(); ++j) {
	  for (size_t k=0; k < legendreBasis[2]->dimension(); ++k) {
	    const real_t u_rjk_value = u_rjk(r,j,k) * wr;
	    for (size_t i=0; i<legendreBasis[0]->dimension(); ++i) {
	      u_ijk(i,j,k) += u_rjk_value * legendreBaseValues[0][r][i];
	    }
	  }
	}
      }
    }
    
    /**
     * Taking into account of the renormalization of the legendre polynomials
     */    
    for (size_t i=0; i<legendreBasis[0]->dimension(); ++i) {
      const real_t wi_8 = 1./8. * (2*i+1);
      for (size_t j=0;j<legendreBasis[1]->dimension(); ++j) { 
	const real_t wi_wj_8 = wi_8 * (2*j+1);
	for (size_t k=0; k<legendreBasis[2]->dimension(); ++k) {
	  const real_t wi_wj_wk_8 = wi_wj_8 * (2*k+1);
	  u_ijk(i,j,k) *= wi_wj_wk_8;
	}
      }
    }

  }


public:
  /** 
   * Constructor
   * 
   * @param problem problem to precondition
   */
  Internal(const Problem& problem)
    : __problem(problem)
  {
    ;
  }

  /** 
   * Computes \f$ z = C^{-1}r \f$
   * 
   * @param r given residue
   * @param z preconditioned residue
   */
  void computes(const Vector<real_t>& r,
		Vector<real_t>& z) const
  {
    const Mesh& solverMesh = SolverInformationCenter::instance().mesh();
    const DiscretizationType& discretization = SolverInformationCenter::instance().discretizationType();

    // Only works for scalar
    const ScalarDiscretizationTypeBase& scalarDiscretization = discretization[0];
    if (scalarDiscretization.type() != ScalarDiscretizationTypeBase::spectralLegendre) {
      throw ErrorHandler(__FILE__,__LINE__,
			 "bad discretization",
			 ErrorHandler::unexpected);
    }

    const ScalarDiscretizationTypeSpectral& spectralDiscretization
      = dynamic_cast<const ScalarDiscretizationTypeSpectral&>(scalarDiscretization);

    const TinyVector<3,size_t>& degrees = spectralDiscretization.degrees();
    const TinyVector<3,real_t>& a = spectralDiscretization.a();
    const TinyVector<3,real_t>& b = spectralDiscretization.b();

    if (solverMesh.type() == Mesh::spectralMesh) {
      const SpectralMesh& mesh = dynamic_cast<const SpectralMesh&>(solverMesh);

      const TinyVector<3,size_t> dimension = mesh.degrees()+TinyVector<3,size_t>(1,1,1);
      Structured3DVector<real_t> legendreResidu(dimension);
      legendreResidu = r;

      Structured3DVector<real_t> lagrangeResidu(mesh.shape().shape());

      __legendreToLagrange(mesh, legendreResidu, lagrangeResidu);
      __lagrangeToLegendre(mesh, lagrangeResidu, legendreResidu);

      z = legendreResidu;
    } else {
      fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      std::exit(1);
    }
  }
};

void SpectralFEMPreconditioner::
initializes()
{
  int oldVerbosity = StreamCenter::instance().getDebugLevel();
  StreamCenter::instance().setDebugLevel(oldVerbosity-2);
  __internal = new SpectralFEMPreconditioner::Internal(__problem);
  StreamCenter::instance().setDebugLevel(oldVerbosity);
}

void
SpectralFEMPreconditioner::
computes(const Vector<real_t>& r,
	 Vector<real_t>& z) const
{
  int oldVerbosity = StreamCenter::instance().getDebugLevel();
  StreamCenter::instance().setDebugLevel(oldVerbosity-2);
  __internal->computes(r,z);
  StreamCenter::instance().setDebugLevel(oldVerbosity);
}

SpectralFEMPreconditioner::
SpectralFEMPreconditioner(const Problem& problem)
  : Preconditioner (problem,
		    Preconditioner::spectralFEM)
{
  ;
}

SpectralFEMPreconditioner::
~SpectralFEMPreconditioner()
{
  ;
}
