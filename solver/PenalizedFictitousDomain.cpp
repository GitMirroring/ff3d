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


#include <PenalizedFictitousDomain.hpp>

#include <PDESystem.hpp>

#include <MeshOfHexahedra.hpp>
#include <Structured3DMesh.hpp>

#include <Dirichlet.hpp>
#include <Fourrier.hpp>
#include <Neumann.hpp>

#include <Scene.hpp>

#include <map>
#include <list>

#include <MatrixManagement.hpp>

#include <DoubleHashedMatrix.hpp>
#include <SparseMatrix.hpp>

#include <FEMDiscretization.hpp>

#include <BoundaryConditionDiscretizationPenalty.hpp>

#include <KrylovSolver.hpp>
#include <Timer.hpp>

#include <DegreeOfFreedomSet.hpp>

#include <PDESolution.hpp>

template <typename MeshType>
void PenalizedFictitousDomain::__discretize()
{
  MemoryManager MM;

  

  bool performAssembling =MM.ReserveMatrix(__A,
					   problem().numberOfUnknown(),
					   __degreeOfFreedomSet.size());

  MM.ReserveVector(__b,
		   problem().numberOfUnknown(), 
		   __degreeOfFreedomSet.size());
  
  ffout(2) << "Discretizing the PDE Problem ... ";

  ReferenceCounting<FEMDiscretization<Structured3DMesh> > FEM
    = new FEMDiscretization<Structured3DMesh>(problem(),
					      dynamic_cast<Structured3DMesh&>(*__mesh),
					      *__A,*__b, __degreeOfFreedomSet);

  if (performAssembling) {
    (*FEM).assembleMatrix();
  } else {
    ffout(2) << "keeping previous operator discretization\n";
  }

  (*FEM).assembleSecondMember();

  ffout(2) << "done\n";

  ffout(2) << "Discretizing Boundary Conditions\n";

  ReferenceCounting<BoundaryConditionDiscretization> bcDiscretization
    = new BoundaryConditionDiscretizationPenalty<Structured3DMesh>(problem(),
								   dynamic_cast<Structured3DMesh&>(mesh()),
								   __degreeOfFreedomSet,
								   __epsilon);

  ffout(2) << "Second Member Modification\n";

  (*bcDiscretization).setSecondMember(__A,__b);


  ffout(2) << "Matrix Modification\n";

  (*bcDiscretization).setMatrix(__A,__b);

  ffout(2) << "done\n";

  if ((*__A).type() == BaseMatrix::doubleHashedMatrix) {
    Timer t;
    t.start();

    SparseMatrix* aa
      = new SparseMatrix(__degreeOfFreedomSet.size(),
			 __degreeOfFreedomSet.numberOfVariables()*27);
    *aa = static_cast<DoubleHashedMatrix&>(*__A);
    __A = aa;

    t.stop();
    ffout(2) << "Matrix copy: " << t << '\n';
  }
}

void PenalizedFictitousDomain::Discretize (ConstReferenceCounting<Problem> givenProblem)
{
  ffout(2) << "Adding Characteristic function of the domain to PDEs ... " << std::flush;
  ConstReferenceCounting<UserFunction> u = new OneDomainUserFunction((*givenProblem).domain());
  __problem = (*givenProblem) * u;
  ffout(2) << "done\n";

  Vector<bool> insideVertices(mesh().numberOfVertices());

  const Domain& domain = (*(*givenProblem).domain());

  for (size_t i=0; i<mesh().numberOfVertices(); ++i) {
    insideVertices[i] = domain.inside(mesh().vertex(i));
  }

  switch (mesh().type()) {
  case Mesh::cartesianHexahedraMesh: {
    Structured3DMesh& m = static_cast<Structured3DMesh&>(*__mesh);
    for (size_t i=0; i<m.numberOfCells();++i) {
      CartesianHexahedron& h = m.cell(i);
      unsigned numberIn = 0;
      for (unsigned j=0; j<h.numberOfVertices(); ++j) {
	numberIn += (insideVertices(m.vertexNumber(h(j))))?1:0;
      }
      h.isFictitious() = (numberIn == 0);
    }

    this->__discretize<Structured3DMesh>();
    break;
  }
  default: {
    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    fferr(0) << "this mesh type is not supported by FDM penalty\n";
    std::exit(1);
  }
  }
}

void PenalizedFictitousDomain::Compute (Solution& U)
{
  PDESolution& u = static_cast<PDESolution&>(U);

  ffout(2) << "Solving the linear system\n";

  KrylovSolver K(*__A, *__b, __degreeOfFreedomSet,
		 new Structured3DMeshShape(dynamic_cast<Structured3DMesh&>(mesh()).shape()));

  K.solve(u.values(), problem());
}

