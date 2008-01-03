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

  ReferenceCounting<Structured3DMesh> __femMesh;

  Vector<TinyVector<3, size_t> >  __dofShape;
  Vector<TinyVector<3, ConstReferenceCounting<LegendreBasis>  > > __basisU;
  Vector<TinyVector<3, ConstReferenceCounting<Interval> > > __intervalU;
  Vector<TinyVector<3, ConstReferenceCounting<SpectralConformTransformation> > > __transformU;

  ConstReferenceCounting<DegreeOfFreedomSet> __spectralDegreeOfFreedomSet;
  ConstReferenceCounting<DegreeOfFreedomSet> __femDegreeOfFreedomSet;

  static ConstReferenceCounting<DegreeOfFreedomSet>
  getSpectralDegreeOfFreedomSet()
  {
    DegreeOfFreedomSetBuilder dofSetBuilder(SolverInformationCenter::instance().discretizationType(),
					    SolverInformationCenter::instance().mesh());
    return dofSetBuilder.getDegreeOfFreedomSet();
  }

  void __getResidualValues(const Vector<real_t>& r,
			   const size_t& unknownNumber,
			   Structured3DVector<real_t>& r_ijk) const
  {
    std::vector<ConstReferenceCounting<BoundaryConditionSet> > bc;
    bc.push_back(new BoundaryConditionSet);
    VariationalProblem projectionProblem(bc);

    projectionProblem.add(new VariationalAlphaUVOperator(0, VariationalOperator::normal,
							 0, VariationalOperator::normal,
							 new ScalarFunctionConstant(1)));
    //       projectionProblem.add(new VariationalOperatorFV(0, VariationalOperator::normal,
    // 						      static_cast<FEMFunctionBase*>(pF)));

    const SpectralMesh& spectralMesh
      = dynamic_cast<const SpectralMesh&>(SolverInformationCenter::instance().mesh());

    DiscretizationType projectionDiscretizationType;
    const ScalarDiscretizationTypeSpectral& scalarSpectralDiscretization
      = dynamic_cast<const ScalarDiscretizationTypeSpectral&>(SolverInformationCenter::instance().discretizationType()[unknownNumber]);

    projectionDiscretizationType.add(new ScalarDiscretizationTypeSpectral(scalarSpectralDiscretization));

    DegreeOfFreedomSetBuilder dofBuilder(projectionDiscretizationType,
					 spectralMesh);

    ConstReferenceCounting<DegreeOfFreedomSet>
      projectionDegreeOfFreedomSet = dofBuilder.getDegreeOfFreedomSet();

    ReferenceCounting<BaseMatrix> A;
    ReferenceCounting<BaseVector> fakeB;

    MemoryManager MM;
      
    MM.ReserveMatrix(A,
		     projectionProblem.numberOfUnknown(),
		     projectionDegreeOfFreedomSet->size());

    MM.ReserveVector(fakeB,
		     projectionProblem.numberOfUnknown(),
		     projectionDegreeOfFreedomSet->size());

    ffout(2) << "Spectral method: disretization...\n";

    ReferenceCounting<SpectralLegendreDiscretizationConform> spectralMethod
      = new SpectralLegendreDiscretizationConform(projectionProblem,
						  dynamic_cast<const SpectralMesh&>(spectralMesh),
						  *A,*fakeB, *projectionDegreeOfFreedomSet,
						  projectionDiscretizationType);

    spectralMethod->assembleMatrix();
    spectralMethod->assembleSecondMember();

    ffout(2) << "- discretizing boundary conditions\n";

    ReferenceCounting<BoundaryConditionDiscretization> bcDiscretization
      = new BoundaryConditionDiscretizationSpectralConform(projectionProblem,
							   dynamic_cast<const SpectralMesh&>(spectralMesh),
							   *projectionDegreeOfFreedomSet,
							   projectionDiscretizationType);
    
    ffout(2) << "- second member modification\n";
    bcDiscretization->setSecondMember(A,fakeB);
    
    ffout(2) << "- matrix modification\n";
    bcDiscretization->setMatrix(A,fakeB);

    ffout(2) << "Spectral method: disretization done\n";

    ReferenceCounting<Preconditioner> P = new IdentityPrecond(projectionProblem);

    Structured3DVector<real_t> r_component(r_ijk);
    for (size_t i=0; i<r.size(); ++i) {
      r_component[i] = r[i];
    }

    r_ijk=0;
    ConjugateGradient cg(dynamic_cast<Vector<real_t>&>(r_component),
			 *A, *P,
			 static_cast<Vector<real_t>&>(r_ijk),2000,1E-100);
  }
  
  
  void __projectOnFEM(const Vector<real_t>& r,
		      Vector<real_t>& r_fem) const
  {
//     Vector<TinyVector<3,Vector<Vector<real_t> > > > baseValuesU(__problem.numberOfUnknown()); 

//     for (size_t testFunctionNumber=0; testFunctionNumber<__problem.numberOfUnknown(); ++testFunctionNumber) {
//       const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
// 	= __basisU[testFunctionNumber];
//       for(size_t i=0; i<3; ++i){
// 	const size_t directionalNumberOfVertices = __femMesh->shape().shape()[i];
// 	baseValuesU[testFunctionNumber][i].resize(directionalNumberOfVertices);
// 	for(size_t j=0; j<directionalNumberOfVertices;++j){
// 	  TinyVector<3,size_t> vertex(0,0,0);
// 	  vertex[i] = j;
// 	  const TinyVector<3,real_t> x = __femMesh->vertex(vertex[0],vertex[1],vertex[2]);
// 	  real_t xi= (*__transformU[testFunctionNumber][i]).inverse(x[i]);
// 	  baseValuesU[testFunctionNumber][i][j].resize(testBasis[i]->dimension());
// 	  testBasis[i]->getValues(xi,baseValuesU[testFunctionNumber][i][j]);
// 	}
//       }
//     }  

//     for (size_t unknownNumber = 0; unknownNumber<__problem.numberOfUnknown();
// 	 ++unknownNumber) {
//       const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
// 	= __basisU[unknownNumber];

//       Structured3DVector<real_t> r_ijk(Array3DShape(unknownBasis[0]->dimension(),
// 						    unknownBasis[1]->dimension(),
// 						    unknownBasis[2]->dimension()));
//       r_ijk = r;

//       Structured3DVector<real_t> r_ijt(Array3DShape(unknownBasis[0]->dimension(),
// 						    unknownBasis[1]->dimension(),
// 						    __femMesh->shape().nz()));

//       const TinyVector<3,size_t>& dofShapeU = __dofShape[unknownNumber];
    
//       {
// 	r_ijt = 0;
// 	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][2];
// 	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
// 	  for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
// 	    for (size_t k=0; k< unknownBasis[2]->dimension(); ++k) {
// 	      // 	      size_t l  = i*dofShapeU[1]*dofShapeU[2] + j*dofShapeU[2] + k;
// 	      // 	      real_t r_ijk = r[l];
// 	      for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
// 		r_ijt(i,j,t) += r_ijk(i,j,k)* basisValue[t][k];
// 	      }
// 	    }
// 	  }
// 	}
//       }

//       Structured3DVector<real_t> r_ist(Array3DShape(unknownBasis[0]->dimension(),
// 						    __femMesh->shape().ny(),
// 						    __femMesh->shape().nz()));
    
//       {
// 	r_ist = 0;
// 	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][1];
// 	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
// 	  for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
// 	    for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
// 	      const real_t& r_ijt_value = r_ijt(i,j,t);
// 	      for (size_t s=0; s<__femMesh->shape().ny(); ++s) {
// 		r_ist(i,s,t) += r_ijt_value*basisValue[s][j];
// 	      }
// 	    }
// 	  }
// 	}
//       }
    
//       Structured3DVector<real_t> r_rst(Array3DShape(__femMesh->shape().nx(),
// 						    __femMesh->shape().ny(),
// 						    __femMesh->shape().nz()));
//       {
// 	r_rst = 0;
// 	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][0];
// 	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
// 	  for (size_t s=0; s<__femMesh->shape().ny(); ++s) {
// 	    for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
// 	      const real_t& r_ist_value = r_ist(i,s,t);
// 	      for (size_t r=0; r<__femMesh->shape().nx(); ++r) {
// 		r_rst(r,s,t) += r_ist_value*basisValue[r][i];
// 	      }
// 	    }
// 	  }
// 	}
//       }

//       const size_t shift = unknownNumber*r_rst.size();
//       for (size_t i=0; i<r_rst.size(); ++i) {
// 	r_fem[i+shift] = r_rst[i];
//       }
//     }
  }


  void __projectOnFEMOld(const Vector<real_t>& r,
		      Vector<real_t>& r_fem) const
  {
    Vector<TinyVector<3,Vector<Vector<real_t> > > > baseValuesU(__problem.numberOfUnknown()); 

    for (size_t testFunctionNumber=0; testFunctionNumber<__problem.numberOfUnknown(); ++testFunctionNumber) {
      const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& testBasis
	= __basisU[testFunctionNumber];
      for(size_t i=0; i<3; ++i){
	const size_t directionalNumberOfVertices = __femMesh->shape().shape()[i];
	baseValuesU[testFunctionNumber][i].resize(directionalNumberOfVertices);
	for(size_t j=0; j<directionalNumberOfVertices;++j){
	  TinyVector<3,size_t> vertex(0,0,0);
	  vertex[i] = j;
	  const TinyVector<3,real_t> x = __femMesh->vertex(vertex[0],vertex[1],vertex[2]);
	  real_t xi= (*__transformU[testFunctionNumber][i]).inverse(x[i]);
	  baseValuesU[testFunctionNumber][i][j].resize(testBasis[i]->dimension());
	  testBasis[i]->getValues(xi,baseValuesU[testFunctionNumber][i][j]);
	}
      }
    }  

    for (size_t unknownNumber = 0; unknownNumber<__problem.numberOfUnknown();
	 ++unknownNumber) {
      const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
	= __basisU[unknownNumber];

      Structured3DVector<real_t> r_ijk(Array3DShape(unknownBasis[0]->dimension(),
						    unknownBasis[1]->dimension(),
						    unknownBasis[2]->dimension()));

      this->__getResidualValues(r, unknownNumber, r_ijk);

      Structured3DVector<real_t> r_ijt(Array3DShape(unknownBasis[0]->dimension(),
						    unknownBasis[1]->dimension(),
						    __femMesh->shape().nz()));

      const TinyVector<3,size_t>& dofShapeU = __dofShape[unknownNumber];
    
      {
	r_ijt = 0;
	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][2];
	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
	  for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
	    for (size_t k=0; k< unknownBasis[2]->dimension(); ++k) {
	      // 	      size_t l  = i*dofShapeU[1]*dofShapeU[2] + j*dofShapeU[2] + k;
	      // 	      real_t r_ijk = r[l];
	      for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
		r_ijt(i,j,t) += r_ijk(i,j,k)* basisValue[t][k];
	      }
	    }
	  }
	}
      }

      Structured3DVector<real_t> r_ist(Array3DShape(unknownBasis[0]->dimension(),
						    __femMesh->shape().ny(),
						    __femMesh->shape().nz()));
    
      {
	r_ist = 0;
	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][1];
	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
	  for (size_t j=0; j< unknownBasis[1]->dimension(); ++j) {
	    for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
	      const real_t& r_ijt_value = r_ijt(i,j,t);
	      for (size_t s=0; s<__femMesh->shape().ny(); ++s) {
		r_ist(i,s,t) += r_ijt_value*basisValue[s][j];
	      }
	    }
	  }
	}
      }
    
      Structured3DVector<real_t> r_rst(Array3DShape(__femMesh->shape().nx(),
						    __femMesh->shape().ny(),
						    __femMesh->shape().nz()));
      {
	r_rst = 0;
	Vector<Vector<real_t> >& basisValue = baseValuesU[unknownNumber][0];
	for (size_t i=0; i< unknownBasis[0]->dimension(); ++i) {
	  for (size_t s=0; s<__femMesh->shape().ny(); ++s) {
	    for (size_t t=0; t<__femMesh->shape().nz(); ++t) {
	      const real_t& r_ist_value = r_ist(i,s,t);
	      for (size_t r=0; r<__femMesh->shape().nx(); ++r) {
		r_rst(r,s,t) += r_ist_value*basisValue[r][i];
	      }
	    }
	  }
	}
      }

      const size_t shift = unknownNumber*r_rst.size();
      for (size_t i=0; i<r_rst.size(); ++i) {
	r_fem[i+shift] = r_rst[i];
      }
    }
  }

  void __projectOnSpectralLegendre(const Vector<real_t>& z_fem,
				   Vector<real_t>& z) const
  {
//     for (size_t unknownNumber = 0; unknownNumber<__problem.numberOfUnknown(); ++unknownNumber) {
//       Structured3DVector<real_t> z_fem_rst(Array3DShape(__femMesh->shape().nx(),
// 							__femMesh->shape().ny(),
// 							__femMesh->shape().nz()));

//       z_fem_rst = z_fem;

//       const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
// 	= __basisU[unknownNumber];

//       Structured3DVector<real_t> z_ijk(Array3DShape(unknownBasis[0]->dimension(),
// 						    unknownBasis[1]->dimension(),
// 						    unknownBasis[2]->dimension()));

//     }
  }

  void __projectOnSpectralLegendreOld(const Vector<real_t>& z_fem,
				      Vector<real_t>& z) const
  {
    for (size_t unknownNumber = 0; unknownNumber<__problem.numberOfUnknown(); ++unknownNumber) {
      Structured3DVector<real_t> z_fem_rst(Array3DShape(__femMesh->shape().nx(),
							__femMesh->shape().ny(),
							__femMesh->shape().nz()));

      const size_t shift = unknownNumber * z_fem_rst.size();
      for (size_t i=0; i<__femMesh->numberOfVertices(); ++i) {
	z_fem_rst[i]=z_fem[shift+i];
      }

      FEMFunctionBuilder builder;
      builder.build(ScalarDiscretizationTypeBase::lagrangianFEM1,
		    __femMesh,
		    z_fem_rst);

      ReferenceCounting<FEMFunctionBase> pF = builder.getBuiltFEMFunction();

      std::vector<ConstReferenceCounting<BoundaryConditionSet> > bc;
      bc.push_back(new BoundaryConditionSet);
      VariationalProblem projectionProblem(bc);

      projectionProblem.add(new VariationalAlphaUVOperator(0, VariationalOperator::normal,
							   0, VariationalOperator::normal,
							   new ScalarFunctionConstant(1)));
      projectionProblem.add(new VariationalOperatorFV(0, VariationalOperator::normal,
						      static_cast<FEMFunctionBase*>(pF)));

      const SpectralMesh& spectralMesh
	= dynamic_cast<const SpectralMesh&>(SolverInformationCenter::instance().mesh());

      DiscretizationType projectionDiscretizationType;
      const ScalarDiscretizationTypeSpectral& scalarSpectralDiscretization
	= dynamic_cast<const ScalarDiscretizationTypeSpectral&>(SolverInformationCenter::instance().discretizationType()[unknownNumber]);

      projectionDiscretizationType.add(new ScalarDiscretizationTypeSpectral(scalarSpectralDiscretization));

      DegreeOfFreedomSetBuilder dofBuilder(projectionDiscretizationType,
					   spectralMesh);

      ConstReferenceCounting<DegreeOfFreedomSet>
	projectionDegreeOfFreedomSet = dofBuilder.getDegreeOfFreedomSet();

      ReferenceCounting<BaseMatrix> A;
      ReferenceCounting<BaseVector> b;

      MemoryManager MM;
      
      MM.ReserveMatrix(A,
		       projectionProblem.numberOfUnknown(),
		       projectionDegreeOfFreedomSet->size());

      MM.ReserveVector(b,
		       projectionProblem.numberOfUnknown(),
		       projectionDegreeOfFreedomSet->size());

      ffout(2) << "Spectral method: disretization...\n";

      ReferenceCounting<SpectralLegendreDiscretizationConform> spectralMethod
	= new SpectralLegendreDiscretizationConform(projectionProblem,
						    dynamic_cast<const SpectralMesh&>(spectralMesh),
						    *A,*b, *projectionDegreeOfFreedomSet,
						    projectionDiscretizationType);

      spectralMethod->assembleMatrix();
      spectralMethod->assembleSecondMember();

      ffout(2) << "- discretizing boundary conditions\n";

      ReferenceCounting<BoundaryConditionDiscretization> bcDiscretization
	= new BoundaryConditionDiscretizationSpectralConform(projectionProblem,
							     dynamic_cast<const SpectralMesh&>(spectralMesh),
							     *projectionDegreeOfFreedomSet,
							     projectionDiscretizationType);

      ffout(2) << "- second member modification\n";
      bcDiscretization->setSecondMember(A,b);

      ffout(2) << "- matrix modification\n";
      bcDiscretization->setMatrix(A,b);

      ffout(2) << "Spectral method: disretization done\n";

      ReferenceCounting<Preconditioner> P = new DiagPrecond(projectionProblem, *A);

      const  TinyVector<3, ConstReferenceCounting<LegendreBasis> >& unknownBasis
	= __basisU[unknownNumber];

      Structured3DVector<real_t> r_ijk(Array3DShape(unknownBasis[0]->dimension(),
						    unknownBasis[1]->dimension(),
						    unknownBasis[2]->dimension()));

      r_ijk=0;
//       ConjugateGradient cg(dynamic_cast<Vector<real_t>&>(*b),
// 			   *A, *P,
// 			   static_cast<Vector<real_t>&>(r_ijk));

      z = dynamic_cast<Vector<real_t>&>(*b);
    }
  }

public:

  void computes(const Vector<real_t>& r,
		Vector<real_t>& z) const
  {
    ReferenceCounting<VariationalProblem> femProblem;

    switch (__problem.type()) {
    case Problem::variational: {
      const VariationalProblem& variationalProblem
	= dynamic_cast<const VariationalProblem&>(__problem);
      femProblem = new VariationalProblem(variationalProblem, true);
      break;
    }
    case Problem::pde:
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "Spectral FEM preconditioner is not implemented for "+__problem.typeName(),
			 ErrorHandler::unexpected);
    }
    }

    Vector<real_t> r_fem(femProblem->numberOfUnknown() * __femMesh->numberOfVertices());
    Vector<real_t> z_fem(r_fem.size());
    this->__projectOnFEM(r,r_fem);

//     FEMFunctionBuilder builder;
//     builder.build(ScalarDiscretizationTypeBase::lagrangianFEM1,
// 		  __femMesh,
// 		  r_fem);

//     ReferenceCounting<FEMFunctionBase> pF = builder.getBuiltFEMFunction();

//     femProblem->add(new VariationalOperatorFV(0, VariationalOperator::normal,
// 					      static_cast<FEMFunctionBase*>(pF)));


//     ReferenceCounting<Preconditioner> P = new IdentityPrecond(*femProblem);

//     MemoryManager MM;

//     ReferenceCounting<BaseMatrix> __A;
//     ReferenceCounting<BaseVector> __b;

//     bool performAssembling =MM.ReserveMatrix(__A,
// 					     femProblem->numberOfUnknown(),
// 					     __femDegreeOfFreedomSet->size());
//     MM.ReserveVector(__b, femProblem->numberOfUnknown(),
// 		     __femDegreeOfFreedomSet->size());

//     ffout(2) << "Finite element method: disretization...\n";

//     ReferenceCounting<FEMDiscretization<Structured3DMesh,
//       ScalarDiscretizationTypeBase::lagrangianFEM1> > FEM
//       = new FEMDiscretization<Structured3DMesh,
//       ScalarDiscretizationTypeBase::lagrangianFEM1>(*femProblem,
// 						    *__femMesh,
// 						    *__A,*__b,
// 						    *__femDegreeOfFreedomSet);

//     if (performAssembling) {
//       FEM->assembleMatrix();
//     } else {
//       ffout(2) << "- keeping previous operator discretization\n";
//     }

//     FEM->assembleSecondMember();


//     ffout(2) << "- discretizing boundary conditions\n";

//     BoundaryConditionDiscretizationFEM<Structured3DMesh,
//       ScalarDiscretizationTypeBase::lagrangianFEM1>* bcd
//       = new BoundaryConditionDiscretizationFEM<Structured3DMesh,
//       ScalarDiscretizationTypeBase::lagrangianFEM1>(*femProblem,
// 						    *__femMesh,
// 						    *__femDegreeOfFreedomSet);

//     bcd->associatesMeshesToBoundaryConditions();
//     ReferenceCounting<BoundaryConditionDiscretization> bcDiscretization = bcd;

//     // Set Dirichlet information to the matrix
//     FEM->setDirichletList(bcDiscretization->getDirichletList());

//     ffout(2) << "- matrix modification\n";
//     bcDiscretization->setMatrix(__A,__b);

//     ffout(2) << "Finite element method: disretization done\n";

//     if (__A->type() == BaseMatrix::doubleHashedMatrix) {
//       fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
//       std::exit(1);
//     }

//     z_fem=0;
//     ConjugateGradient cg(static_cast<Vector<real_t>&>(*__b),*__A, *P, z_fem,1000,1E-20);

    this->__projectOnSpectralLegendre(z_fem,z);
  }

  void computesOld(const Vector<real_t>& r,
		Vector<real_t>& z) const
  {
    ReferenceCounting<VariationalProblem> femProblem;

    switch (__problem.type()) {
    case Problem::variational: {
      const VariationalProblem& variationalProblem
	= dynamic_cast<const VariationalProblem&>(__problem);
      femProblem = new VariationalProblem(variationalProblem, true);
      break;
    }
    case Problem::pde:
    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "Spectral FEM preconditioner is not implemented for "+__problem.typeName(),
			 ErrorHandler::unexpected);
    }
    }

    Vector<real_t> r_fem(femProblem->numberOfUnknown() * __femMesh->numberOfVertices());
    Vector<real_t> z_fem(r_fem.size());
    this->__projectOnFEMOld(r,r_fem);

    FEMFunctionBuilder builder;
    builder.build(ScalarDiscretizationTypeBase::lagrangianFEM1,
		  __femMesh,
		  r_fem);

    ReferenceCounting<FEMFunctionBase> pF = builder.getBuiltFEMFunction();

    femProblem->add(new VariationalOperatorFV(0, VariationalOperator::normal,
					      static_cast<FEMFunctionBase*>(pF)));


    ReferenceCounting<Preconditioner> P = new IdentityPrecond(*femProblem);

    MemoryManager MM;

    ReferenceCounting<BaseMatrix> __A;
    ReferenceCounting<BaseVector> __b;

    bool performAssembling =MM.ReserveMatrix(__A,
					     femProblem->numberOfUnknown(),
					     __femDegreeOfFreedomSet->size());
    MM.ReserveVector(__b, femProblem->numberOfUnknown(),
		     __femDegreeOfFreedomSet->size());

    ffout(2) << "Finite element method: disretization...\n";

    ReferenceCounting<FEMDiscretization<Structured3DMesh,
      ScalarDiscretizationTypeBase::lagrangianFEM1> > FEM
      = new FEMDiscretization<Structured3DMesh,
      ScalarDiscretizationTypeBase::lagrangianFEM1>(*femProblem,
						    *__femMesh,
						    *__A,*__b,
						    *__femDegreeOfFreedomSet);

    if (performAssembling) {
      FEM->assembleMatrix();
    } else {
      ffout(2) << "- keeping previous operator discretization\n";
    }

    FEM->assembleSecondMember();


    ffout(2) << "- discretizing boundary conditions\n";

    BoundaryConditionDiscretizationFEM<Structured3DMesh,
      ScalarDiscretizationTypeBase::lagrangianFEM1>* bcd
      = new BoundaryConditionDiscretizationFEM<Structured3DMesh,
      ScalarDiscretizationTypeBase::lagrangianFEM1>(*femProblem,
						    *__femMesh,
						    *__femDegreeOfFreedomSet);

    bcd->associatesMeshesToBoundaryConditions();
    ReferenceCounting<BoundaryConditionDiscretization> bcDiscretization = bcd;

    // Set Dirichlet information to the matrix
    FEM->setDirichletList(bcDiscretization->getDirichletList());

    ffout(2) << "- matrix modification\n";
    bcDiscretization->setMatrix(__A,__b);

    ffout(2) << "Finite element method: disretization done\n";

    if (__A->type() == BaseMatrix::doubleHashedMatrix) {
      fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
      std::exit(1);
    }

    z_fem=0;
    ConjugateGradient cg(static_cast<Vector<real_t>&>(*__b),*__A, *P, z_fem,1000,1E-20);
    this->__projectOnSpectralLegendreOld(z_fem,z);
  }


  Internal(const Problem& problem)
    : __problem(problem),
      __dofShape(problem.numberOfUnknown()),
      __basisU(problem.numberOfUnknown()),
      __intervalU(problem.numberOfUnknown()),
      __transformU(problem.numberOfUnknown()),
      __spectralDegreeOfFreedomSet(SpectralFEMPreconditioner::Internal::getSpectralDegreeOfFreedomSet())
  {
    {
      const DiscretizationType& discretizationType = SolverInformationCenter::instance().discretizationType();

      // Spectral Initialization
      for (size_t i=0; i < __problem.numberOfUnknown(); i++) {
	if (discretizationType[i].type() != ScalarDiscretizationTypeBase::spectralLegendre) {
	  throw ErrorHandler(__FILE__,__LINE__,
			     "discretization '"
			     +ScalarDiscretizationTypeBase::name(discretizationType[i])
			     +"' is incompatible with spectral method",
			     ErrorHandler::unexpected);
	}
	const ScalarDiscretizationTypeSpectral& discretization
	  = dynamic_cast<const ScalarDiscretizationTypeSpectral&>(discretizationType[i]);

	__dofShape[i] = discretization.degrees()+TinyVector<3,size_t>(1,1,1);

	__intervalU[i][0]= new Interval(discretization.a()[0],discretization.b()[0]);
	__intervalU[i][1]= new Interval(discretization.a()[1],discretization.b()[1]);
	__intervalU[i][2]= new Interval(discretization.a()[2],discretization.b()[2]);
	__transformU[i][0] = new SpectralConformTransformation(*__intervalU[i][0]);
	__transformU[i][1] = new SpectralConformTransformation(*__intervalU[i][1]);
	__transformU[i][2] = new SpectralConformTransformation(*__intervalU[i][2]); 
	__basisU[i][0]= new LegendreBasis(discretization.degrees()[0]);
	__basisU[i][1]= new LegendreBasis(discretization.degrees()[1]);
	__basisU[i][2]= new LegendreBasis(discretization.degrees()[2]);
      }
    }

    {
      const SpectralMesh& spectralMesh
	= dynamic_cast<const SpectralMesh&>(SolverInformationCenter::instance().mesh());

      // FEM Initialization
      Structured3DMeshShape s3dM(spectralMesh.shape().nx(),
				 spectralMesh.shape().ny(),
				 spectralMesh.shape().nz(),
				 spectralMesh.shape().a(),
				 spectralMesh.shape().b());
      ReferenceCounting<VerticesCorrespondance> correspondance
	= new VerticesCorrespondance(s3dM.numberOfVertices());
      __femMesh = new Structured3DMesh(s3dM,correspondance);

      DiscretizationType discretizationType;
      discretizationType.add(new ScalarDiscretizationTypeFEM(ScalarDiscretizationTypeBase::lagrangianFEM1));

      DegreeOfFreedomSetBuilder dofBuilder(discretizationType,
					   *__femMesh);

      __femDegreeOfFreedomSet = dofBuilder.getDegreeOfFreedomSet();
    }
  }

  ~Internal()
  {
    ;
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
