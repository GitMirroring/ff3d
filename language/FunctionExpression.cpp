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

#include <FunctionExpression.hpp>
#include <Vector3Expression.hpp>
#include <BooleanExpression.hpp>

#include <MeshExpression.hpp>
#include <StringExpression.hpp>

#include <Variable.hpp>

#include <Mesh.hpp>
#include <Structured3DMesh.hpp>
#include <MeshOfHexahedra.hpp>

#include <Structured3DVector.hpp>

#include <Scene.hpp>

#include <Information.hpp>

#include <fstream>

#include <FiniteElementTraits.hpp>
#include <ConformTransformation.hpp>

#include <Q1FiniteElement.hpp>

#include <DomainExpression.hpp>

const ReferenceCounting<FunctionVariable>
FunctionExpressionVariable::variable()
{
  return __functionVariable;
}

ReferenceCounting<FunctionExpression>
FunctionExpressionVariable::value()
{
  return __functionExpression;
}

const real_t
FunctionExpressionVariable::value(const real_t x,
				  const real_t y,
				  const real_t z)
{
  return (*__functionExpression).value(x,y,z);
}

void FunctionExpressionVariable::execute()
{
  __functionExpression = (*__functionVariable).expression();
  (*__functionExpression).execute();
}

FunctionExpressionVariable::FunctionExpressionVariable(ReferenceCounting<FunctionVariable> functionVariable)
  : FunctionExpression(FunctionExpression::variable),
    __functionVariable(functionVariable),
    __functionExpression(0)
{
  ;
}

FunctionExpressionVariable::
FunctionExpressionVariable(const FunctionExpressionVariable& f)
  : FunctionExpression(f),
    __functionVariable(f.__functionVariable),
    __functionExpression(f.__functionExpression)
{
  ;
}

FunctionExpressionVariable::~FunctionExpressionVariable()
{
  ;
}

/*!
  FEM FunctionExpression.
*/

ReferenceCounting<MeshExpression>
FunctionExpressionFEM::mesh()
{
  return __mesh;
}

template <typename MeshType> 
const real_t FunctionExpressionFEM::__evaluate(const real_t x,
					       const real_t y,
					       const real_t z)
{
  MeshType& M = static_cast<MeshType&>(*(*__mesh).mesh());
  typename MeshType::iterator i = M.find(x,y,z);

  if (i == 0) { // outside of the mesh!
    return 0;
  }

  typedef typename MeshType::ElementsGeometry CellType;
  typedef typename FiniteElementTraits<CellType>::Transformation TransformationType;
  typedef typename FiniteElementTraits<CellType>::Type FEMType;

  TransformationType T(*i);

  TinyVector<3,real_t> Xhat;
  if (not(T.invertT(x,y,z,Xhat))) {
    return 0;
  }

  TinyVector<CellType::NumberOfVertices, real_t> wiValues;
  TinyVector<CellType::NumberOfVertices, real_t> fiValues;

  for (size_t k = 0; k<CellType::NumberOfVertices; ++k) {
    wiValues[k] = FEMType::instance().W(k,Xhat);
  }

  Vector<real_t>& f = (*__value);
  for (size_t k = 0; k<CellType::NumberOfVertices; ++k) {
    fiValues[k] = f[M.vertexNumber((*i)(k))];
  }

  T.invertT(x,y,z,Xhat);

  return (wiValues*fiValues);
}

const real_t FunctionExpressionFEM::value(const real_t x,
					  const real_t y,
					  const real_t z)
{  
  switch ((*(*__mesh).mesh()).type()) {
  case Mesh::cartesianHexahedraMesh: {
    return __evaluate<Structured3DMesh>(x,y,z);
    break;
  } 
  case Mesh::hexahedraMesh: {
    return __evaluate<MeshOfHexahedra>(x,y,z);
    break;
  } 
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__
	     << ": not implemented\n";
    std::exit(1);
    return 0;
  }
  }
}

const real_t FunctionExpressionFEM::dx(const TinyVector<3>& X,
				       const size_t i) const
{
  Vector<real_t>& f = (*__value);

  fferr(0) << __FILE__ << ':' << __LINE__
	   << ": not implemented\n";
  std::exit(1);
  /*
  Structured3DMesh& M
    = dynamic_cast<Structured3DMesh&>(*(*__mesh).mesh());

  const Index I = M.cellIndex(X);

  if (!I.isGood()) {
    return 0.; // Outside of the mesh values of the function are 0.
  }

  ConformTransformationFEMStructuredHexahedra T0(M.cell(I));
  ConformTransformationFEMStructuredHexahedraJacobian J(T0);

  TinyVector<3> Xhat;
  T0.invertT(X, Xhat);

  TinyVector<8> dxW;

  switch (i) {
  case 0: {
    for (size_t l=0; l<8; ++l) {
      dxW[l] = Q1FiniteElement::instance().dxW(l,Xhat)
	* J.invJacobian(0,0);
    }
    break;
  }
  case 1: {
    for (size_t l=0; l<8; ++l) {
      dxW[l] = Q1FiniteElement::instance().dyW(l,Xhat)
	* J.invJacobian(1,1);
    }
    break;
  }
  case 2: {
    for (size_t l=0; l<8; ++l) {
      dxW[l] = Q1FiniteElement::instance().dzW(l,Xhat)
	* J.invJacobian(2,2);
    }
    break;
  }
  default: {
    fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
  }

  const Cell& C = M.cell(I);

  real_t dxValue = 0;
  for(size_t l=0; l<8; ++l) {
    dxValue += dxW[l]*f[M.number(C(l))];
  }

  return dxValue;
  */
  return 0;
}

void FunctionExpressionFEM::
setValue(ReferenceCounting<Vector<real_t> > values)
{
  __value = values;
}

void FunctionExpressionFEM::execute()
{
  if (__function != 0) {
    (*__mesh).execute();
    Information::instance().setMesh(__mesh);

    (*__function).execute();

    const Mesh& M
      = dynamic_cast<const Mesh&>(*(*__mesh).mesh());

    __value = new Vector<real_t>(M.numberOfVertices());
    Vector<real_t>& V = (*__value);
#warning OPTIMIZE HERE
    for (size_t i=0; i<M.numberOfVertices(); ++i) {
      const TinyVector<3>& x = M.vertex(i).Vector3();
      V[i] = (*__function).value(x[0],x[1],x[2]);
    }
    // function has now been evaluated.
    __function = 0;
    Information::instance().unsetMesh();
  }
}

FunctionExpressionFEM::
FunctionExpressionFEM(ReferenceCounting<MeshExpression> mesh,
		      ReferenceCounting<FunctionExpression> function)
  : FunctionExpression(FunctionExpression::fem),
    __mesh(mesh),
    __function(function)
{
  ;
}

FunctionExpressionFEM::
FunctionExpressionFEM(ReferenceCounting<MeshExpression> mesh)
  : FunctionExpression(FunctionExpression::fem),
    __mesh(mesh)
{
  ;
}

FunctionExpressionFEM::
FunctionExpressionFEM(const FunctionExpressionFEM& femFunction)
  : FunctionExpression(femFunction),
    __mesh(femFunction.__mesh),
    __value(femFunction.__value),
    __function(femFunction.__function)
{
  ;
}

FunctionExpressionFEM::~FunctionExpressionFEM()
{
  ;
}


ReferenceCounting<FunctionExpression> FunctionExpressionDx::value()
{
  if (__isToEvaluate) {
    return this;
  } else {
    return __functionDxi;
   }
}

//! \bug fix this function as soon as possible.
const real_t FunctionExpressionDx::value(const real_t x,
					 const real_t y,
					 const real_t z)
{
  if (__isToEvaluate) {
    this->execute();
    if (__isToEvaluate) { // Should have now been evaluated.
      fferr(2) << "Cannot evaluate the function no mesh has been found\n";
      std::exit(1);
    }
  }
  return (*__functionDxi).value(x,y,z);
}

void FunctionExpressionDx::execute()
{
  (*__function).execute();

  if (Information::instance().usesMesh()) {
    ReferenceCounting<MeshExpression> __mesh
      = Information::instance().getMesh();

    if ((*(*__mesh).mesh()).type() != Mesh::cartesianHexahedraMesh) {
      fferr(2) << __FILE__ << ':' << __LINE__
	       <<  ": Partial derivative computation is not implemented\n"
	       << "\tif mesh is not cartesian\n";
      std::exit(1);
    }

    Structured3DMesh& SMesh
      = dynamic_cast<Structured3DMesh&>(*(*__mesh).mesh());

    Vector<real_t> Values(SMesh.numberOfVertices());

    ConformTransformationQ1StructuredHexahedra T0(*(SMesh.begin()));
    ConformTransformationQ1StructuredHexahedraJacobian J(T0);

    ReferenceCounting<Structured3DVector<real_t> > v
      = new Structured3DVector<real_t>(SMesh.shape().shape());
    (*v)=0;

    Vector<real_t> volumes(SMesh.numberOfVertices());

    for (size_t i=0; i<SMesh.numberOfVertices(); ++i) {
      const TinyVector<3>& X = SMesh.vertex(i);
      Values[i] = (*__function).value(X[0], X[1], X[2]);
    }

    volumes = 0;

    for (Mesh::iterator iCell=SMesh.begin();
	 iCell!=SMesh.end(); ++iCell) {
      const CartesianHexahedron& H
	= dynamic_cast<const CartesianHexahedron&>(*iCell);

      TinyVector<8, size_t> index;

      // Sets the global numbers.
      for (size_t l=0; l<8; ++l)
	index[l] = (*(*__mesh).mesh()).vertexNumber(H(l));

      for (size_t i=0; i<8; ++i) {
	for (size_t l=0; l<8; ++l) {
	  (*v)[index[i]]
	    += Q1FiniteElement::instance().dxW(l,i)
	    * J.invJacobian(0,0) * J.jacobianDet()
	    * Values[index[l]];
	}
	volumes[index[i]] += J.jacobianDet();
      }
    }

    for (size_t i=0; i<SMesh.numberOfVertices(); ++i) {
      (*v)[i] /= volumes[i];
    }

    ReferenceCounting<Vector<real_t> > v2 = new Vector<real_t>(*v);

    FunctionExpressionFEM* newFunction
      = new FunctionExpressionFEM(__mesh);
    (*newFunction).setValue(v2);

    __functionDxi = newFunction;

    //! Function has been built
    __isToEvaluate = false;
  } else {
    __isToEvaluate = true;
  }
}

FunctionExpressionDx::
FunctionExpressionDx(ReferenceCounting<FunctionExpression> function,
		     FunctionExpressionDx::Direction d)
  : FunctionExpression(FunctionExpression::dx),
    __isToEvaluate(true),
    __direction(d),
    __function(function),
    __functionDxi(0)
{
  ;
}

FunctionExpressionDx::
FunctionExpressionDx(const FunctionExpressionDx& f)
  : FunctionExpression(f),
    __isToEvaluate(f.__isToEvaluate),
    __direction(f.__direction),
    __function(f.__function),
    __functionDxi(f.__functionDxi)
{
  ;
}

FunctionExpressionDx::
~FunctionExpressionDx()
{
  ;
}



ReferenceCounting<FunctionExpression>
FunctionExpressionConvection::value()
{
  return this;
}

const real_t FunctionExpressionConvection::value(const real_t x,
						 const real_t y,
						 const real_t z)
{
  if (__isToEvaluate) {
    fferr(2) << "Cannot evaluate the function no mesh has been found\n";
    std::exit(1);
    return 0;
  } else {
    FunctionExpression& u0 = (*__v0Function);
    FunctionExpression& u1 = (*__v1Function);
    FunctionExpression& u2 = (*__v2Function);

    Structured3DMesh& mesh = dynamic_cast<Structured3DMesh&>(*(*__mesh).mesh());

    real_t dt0 = __timeStepValue;

    TinyVector<3> X0(x,y,z);
    real_t& x0 = X0[0];
    real_t& y0 = X0[1];
    real_t& z0 = X0[2];

    do {
      const real_t UX = std::abs(u0.value(x0,y0,z0));
      const real_t UY = std::abs(u1.value(x0,y0,z0));
      const real_t UZ = std::abs(u2.value(x0,y0,z0));

      real_t dt1 = dt0;

      dt0 = (UX*dt0>mesh.shape().hx()) ? mesh.shape().hx()/UX : dt0;
      dt0 = (UY*dt0>mesh.shape().hy()) ? mesh.shape().hy()/UY : dt0;
      dt0 = (UZ*dt0>mesh.shape().hz()) ? mesh.shape().hz()/UZ : dt0;

      dt1 -= dt0;

      const real_t x1 = -u0.value(x0,y0,z0)*dt0;
      const real_t y1 = -u1.value(x0,y0,z0)*dt0;
      const real_t z1 = -u2.value(x0,y0,z0)*dt0;

// 	Crank Nicolson (second order):
// 	\par Take the velocity value at middle point.
// 	X2 = X0 + X1;
// 	X2 /= 2.;
         
// 	X1[0] = -u0(X2)*dt0;
// 	X1[1] = -u1(X2)*dt0;
// 	X1[2] = -u2(X2)*dt0;

      dt0 = dt1;
      x0 += x1;
      y0 += y1;
      z0 += z1;

      if(!mesh.inside(X0)) {
	// Going outside of the mesh.
	// implements dirichlet boundary conditions.
	x0 = (x0 > mesh.shape().a(0)) ? x0 : mesh.shape().a(0);
	y0 = (y0 > mesh.shape().a(1)) ? y0 : mesh.shape().a(1);
	z0 = (z0 > mesh.shape().a(2)) ? z0 : mesh.shape().a(2);
	x0 = (x0 < mesh.shape().b(0)) ? x0 : mesh.shape().b(0);
	y0 = (y0 < mesh.shape().b(1)) ? y0 : mesh.shape().b(1);
	z0 = (z0 < mesh.shape().b(2)) ? z0 : mesh.shape().b(2);
	break;
      }
    } while (dt0>0);
    return (*__convectedFunction).value(x0,y0,z0);
  }
}

void FunctionExpressionConvection::execute()
{
  (*__convectedFunction).execute();
  if (Information::instance().usesMesh()) {
    __mesh = Information::instance().getMesh();

    (*__mesh).execute();
    (*__v0Function).execute();
    (*__v1Function).execute();
    (*__v2Function).execute();
    (*__timeStep).execute();

    __timeStepValue = (*__timeStep).realValue();

    __isToEvaluate = false;
  } else {
    __isToEvaluate = true;
  }
}


FunctionExpressionConvection::
FunctionExpressionConvection(ReferenceCounting<FunctionExpression> v0,
			     ReferenceCounting<FunctionExpression> v1,
			     ReferenceCounting<FunctionExpression> v2,
			     ReferenceCounting<RealExpression> dt,
			     ReferenceCounting<FunctionExpression> phi)
  : FunctionExpression(FunctionExpression::convection),
    __isToEvaluate(true),
    __timeStepValue(0),
    __v0Function(v0),
    __v1Function(v1),
    __v2Function(v2),
    __timeStep(dt),
    __convectedFunction(phi)
{
  ;
}


FunctionExpressionConvection::
FunctionExpressionConvection(const FunctionExpressionConvection& f)
  : FunctionExpression(f),
    __isToEvaluate(f.__isToEvaluate),
    __timeStepValue(f.__timeStepValue),
    __v0Function(f.__v0Function),
    __v1Function(f.__v1Function),
    __v2Function(f.__v2Function),
    __timeStep(f.__timeStep),
    __convectedFunction(f.__convectedFunction),
    __mesh(f.__mesh)
{
  ;
}

FunctionExpressionConvection::~FunctionExpressionConvection()
{
  ;
}



std::ostream& FunctionExpressionCharacteristic::put(std::ostream& os)
{
  os << "one(<" << (*__reference).value(0)
     << ',' << (*__reference).value(1)
     << ',' << (*__reference).value(2) << ')';
  return os;
}

const real_t FunctionExpressionCharacteristic::value(const real_t x,
						     const real_t y,
						     const real_t z)
{
  TinyVector<3> V(x,y,z);
  for (std::list<Object* >::iterator i = __objects.begin();
       i != __objects.end(); ++i)
    if ((*(*i)).inside(V))
      return 1;
  return 0;
}

//! \todo optimize this region
void FunctionExpressionCharacteristic::execute()
{
  __scene = Information::instance().getScene();
  Scene& S = *__scene;

  (*__reference).execute();
  __objects.clear();

  TinyVector<3> r;
  for (size_t i=0; i<3; ++i)
    r[i] = (*__reference).value(i);

  for (size_t i =0; i<S.nbObjects() ; ++i) {
    if (S.object(i).reference() == r) {
      __objects.push_back(&S.object(i));
    }
  }

  if (__objects.size() == 0) {
    fferr(2) << "\nerror: no object in the Scene has reference " << r << '\n';
    std::exit(1);
  }
}

FunctionExpressionCharacteristic
::FunctionExpressionCharacteristic(ReferenceCounting<Vector3Expression> ref)
  : FunctionExpression(FunctionExpression::characteristic),
    __reference(ref)
{
  ;
}

FunctionExpressionCharacteristic::
FunctionExpressionCharacteristic(const FunctionExpressionCharacteristic& f)
  : FunctionExpression(FunctionExpression::characteristic),
    __reference(f.__reference),
    __scene(f.__scene)
{
  ;
}

FunctionExpressionCharacteristic::
~FunctionExpressionCharacteristic()
{
  ;
}

// DOMAIN

std::ostream& FunctionExpressionDomainCharacteristic::put(std::ostream& os)
{
  os << "one(<" << (*__domain) << ')';

  return os;
}

const real_t FunctionExpressionDomainCharacteristic::value(const real_t x,
							   const real_t y,
							   const real_t z)
{
  TinyVector<3> X(x,y,z);

  return (*(*__domain).domain()).inside(X);
}

//! \todo optimize this region
void FunctionExpressionDomainCharacteristic::execute()
{
  (*__domain).execute();
}

FunctionExpressionDomainCharacteristic
::FunctionExpressionDomainCharacteristic(ReferenceCounting<DomainExpression> D)
  : FunctionExpression(FunctionExpression::domainCharacteristic),
    __domain(D)
{
  ;
}

FunctionExpressionDomainCharacteristic::
FunctionExpressionDomainCharacteristic(const FunctionExpressionDomainCharacteristic& f)
  : FunctionExpression(FunctionExpression::domainCharacteristic),
    __domain(f.__domain)
{
  ;
}

FunctionExpressionDomainCharacteristic::
~FunctionExpressionDomainCharacteristic()
{
  ;
}


// DOMAIN END

std::ostream&
FunctionExpressionMeshCharacteristic::
put(std::ostream& os)
{
  os << "one(" << *__mesh <<')';
  return os;
}

const real_t
FunctionExpressionMeshCharacteristic::
value(const real_t x,
      const real_t y,
      const real_t z)
{
  return (*__structMesh).inside(x,y,z);
}

void
FunctionExpressionMeshCharacteristic::
execute()
{
  (*__mesh).execute();
  if ((*(*__mesh).mesh()).type() == Mesh::cartesianHexahedraMesh) {
    __structMesh = & dynamic_cast<Structured3DMesh&>(*(*__mesh).mesh());
  } else {
    fferr(2) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);
  }
}

FunctionExpressionMeshCharacteristic::
FunctionExpressionMeshCharacteristic(ReferenceCounting<MeshExpression> ref)
  : FunctionExpression(FunctionExpression::meshCharacteristic),
    __mesh(ref)
{
  ;
}

FunctionExpressionMeshCharacteristic::
FunctionExpressionMeshCharacteristic(const FunctionExpressionMeshCharacteristic& re)
  : FunctionExpression(re),
    __structMesh(re.__structMesh),
    __mesh(re.__mesh)
{
  ;
}


FunctionExpressionMeshCharacteristic::
~FunctionExpressionMeshCharacteristic()
{
  ;
}



std::ostream& FunctionExpressionRead::put(std::ostream& os)
{
  os << "read(" << (*__fileName).value() << ')';
  return os;
}

ReferenceCounting<FunctionExpression>
FunctionExpressionRead::value()
{
  return static_cast<FunctionExpression*>(__femFunction);
}

const real_t FunctionExpressionRead::value(const real_t x,
					   const real_t y,
					   const real_t z)
{
  return (*__femFunction).value(x,y,z);
}

void FunctionExpressionRead::execute()
{
  (*__mesh).execute();
  (*__fileName).execute();

  const std::string& filename = (*__fileName).value();

  std::ifstream fin(filename.c_str());

  Structured3DMesh& M = dynamic_cast<Structured3DMesh&>(*(*__mesh).mesh());

  size_t numberOfVertices =  M.numberOfVertices();

  ReferenceCounting<Vector<real_t> > v
    = new Vector<real_t>(numberOfVertices);

  for (size_t i=0; i<numberOfVertices; ++i) {
    fin >> (*v)[i];
  }
  if (fin.bad()) {
    fferr(2) << "Cannot read all datas in file " << filename <<'\n';
  }
  __femFunction = new FunctionExpressionFEM(__mesh);
  (*__femFunction).setValue(v);
}

FunctionExpressionRead::
FunctionExpressionRead(ReferenceCounting<FileDescriptor> descriptor,
		       ReferenceCounting<StringExpression> fileName,
		       ReferenceCounting<MeshExpression> mesh)
  : FunctionExpression(FunctionExpression::read),
    __fileDescriptor(descriptor),
    __fileName(fileName),
    __mesh(mesh)
{
  ;
}

FunctionExpressionRead::
FunctionExpressionRead(const FunctionExpressionRead& f)
  : FunctionExpression(f),
    __fileDescriptor(f.__fileDescriptor),
    __femFunction(f.__femFunction),
    __fileName(f.__fileName),
    __mesh(f.__mesh)
{
  ;
}

FunctionExpressionRead::~FunctionExpressionRead()
{
  ;
}

// BOOLEAN FUNCTION

void FunctionExpressionBooleanValue::execute()
{
  (*__booleanExpression).execute();
}

ReferenceCounting<FunctionExpression>
FunctionExpressionBooleanValue::value()
{
  return this;
}

const real_t
FunctionExpressionBooleanValue::value(real_t x, real_t y, real_t z)
{
  if((*__booleanExpression).value()) {
    return 1;
  } else {
    return 0;
  }
}

const bool
FunctionExpressionBooleanValue::boolean(real_t x, real_t y, real_t z) const
{
  return ((*__booleanExpression).value());
}

FunctionExpressionBooleanValue::
FunctionExpressionBooleanValue(ReferenceCounting<BooleanExpression> boolExp)
  : __booleanExpression(boolExp)
{
  ;
}

FunctionExpressionBooleanValue::
FunctionExpressionBooleanValue(const FunctionExpressionBooleanValue& f)
  : FunctionExpressionBoolean(f)
{
  ;
}

FunctionExpressionBooleanValue::~FunctionExpressionBooleanValue()
{
  ;
}

