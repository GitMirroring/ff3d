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


#include <BaseVector.hpp>
#include <BaseMatrix.hpp>

#include <Vector.hpp>
#include <SparseMatrix.hpp>

#include <KrylovSolver.hpp>

#include <Preconditioner.hpp>
#include <DiagPrecond.hpp>
#include <IncompleteCholeskiFactorization.hpp>
#include <IdentityPrecond.hpp>

#include <PDESystem.hpp>

#include <ConjugateGradient.hpp>
#include <BiConjugateGradient.hpp>
#include <BiConjugateGradientStabilized.hpp>

#include <MultiGrid.hpp>

#include <Timer.hpp>

void KrylovSolverDim(BaseVector& u,
		     const BaseMatrix& A, const BaseVector& b,
		     const Problem& problem,
		     ReferenceCounting<Structured3DMeshShape> meshShape,
		     const KrylovSolverOptions::Type& type,
		     const KrylovSolverOptions::PreconditionerType& pType,
		     const DegreeOfFreedomSet& degreeOfFreedomSet)
{
  ReferenceCounting<Preconditioner> P = 0;

  switch (pType) {
  case KrylovSolverOptions::none: {
    P = new IdentityPredond(problem);
    break;
  }
  case KrylovSolverOptions::diagonal: {
    P = new DiagPrecond(problem, A);
    break;
  }
  case KrylovSolverOptions::incompleteCholeski: {
    P = new IncompleteCholeskiFactorization(problem, A);
    break;
  }
  case KrylovSolverOptions::multiGrid: {
    if (meshShape == 0) {
      throw ErrorHandler(__FILE__,__LINE__,
			 "Cartesian 3D mesh is mandatory to use multigrid precond",
			 ErrorHandler::normal);
    }
    P = new MultiGrid(problem,
		      static_cast<const SparseMatrix&>(A),
		      degreeOfFreedomSet,
		      *meshShape);
    break;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected preconditioner type",
		       ErrorHandler::unexpected);
  }
  }

  (*P).Init();

  switch (type) {
  case (KrylovSolverOptions::conjugateGradient): {
    ConjugateGradient cg(static_cast<const Vector<real_t>&>(b),
			 A,
			 *P,
			 static_cast<Vector<real_t>&>(u));
    break;
  }
  case (KrylovSolverOptions::biConjugateGradient): {
    BiConjugateGradient bicg(static_cast<const Vector<real_t>&>(b),
			     A,
			     *P,
			     static_cast<Vector<real_t>&>(u));
    break;
  }
  case (KrylovSolverOptions::biConjugateGradientStabilized): {
    BiConjugateGradientStabilized bicgstab(static_cast<const Vector<real_t>&>(b),
					   A,
					   *P,
					   static_cast<Vector<real_t>&>(u));
    break;
  }
//   case (KrylovSolverOptions::multiGrid): {
//     MultiGrid<1, real, real_t> mg(static_cast<const Vector<real_t>&>(b),
// 				    static_cast<SparseMatrix<real_t>&>(A),
// 				    static_cast<Vector<real_t>&>(u),
// 				    os);
//     break;
//   }
  case (KrylovSolverOptions::iterativeLUFactorization): {
//     IterativeLUFactorization<1,real,real_t>(static_cast<const Vector<real_t>&>(b),
// 					      static_cast<SparseMatrix<real_t>&>(A),
// 					      static_cast<Vector<real_t>&>(u));
    throw ErrorHandler(__FILE__,__LINE__,
		       "not implemented",
		       ErrorHandler::unexpected);
    break;
  }
  default: {
    throw ErrorHandler(__FILE__,__LINE__,
		       "unexpected preconditioner type",
		       ErrorHandler::unexpected);
  }
  }
}

void KrylovSolver::solve(BaseVector& u, const Problem& problem)
{
  // initializing the timer.
  Timer t;
  t.start();

  KrylovSolverDim(u, __A, __b, problem, __meshShape, __type, __pType,
		  __degreeOfFreedomSet);
  // measure the time
  t.stop();
  ffout(2) << "Krylov solver:\n"  << t << '\n';
}

// Mon ajout 2004-08-19 J.-B.
//====================================================================

void KrylovSolverDim(BaseVector& u,
		     const BaseMatrix& A, const BaseVector& b,
		     const Problem& problem,
		     ReferenceCounting<Structured3DMeshShape> meshShape,
		     const KrylovSolverOptions::Type& type,
		     const KrylovSolverOptions::PreconditionerType& pType)
{
  ReferenceCounting<Preconditioner> P = 0;

  switch (pType) {
  case KrylovSolverOptions::none: {
    P = new IdentityPredond(problem);
    break;
  }
  case KrylovSolverOptions::diagonal: {
    P = new DiagPrecond(problem, A);
    break;
  }
  case KrylovSolverOptions::incompleteCholeski: {
    P = new IncompleteCholeskiFactorization(problem, A);
    break;
  }
 
  default: {
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);
  }
  }

  (*P).Init();

  switch (type) {
  case (KrylovSolverOptions::conjugateGradient): {
    ConjugateGradient cg(static_cast<const Vector<real_t>&>(b),
			 A,
			 *P,
			 static_cast<Vector<real_t>&>(u));
    break;
  }
  case (KrylovSolverOptions::biConjugateGradient): {
    BiConjugateGradient bicg(static_cast<const Vector<real_t>&>(b),
			     A,
			     *P,
			     static_cast<Vector<real_t>&>(u));
    break;
  }
  case (KrylovSolverOptions::biConjugateGradientStabilized): {
    BiConjugateGradientStabilized bicgstab(static_cast<const Vector<real_t>&>(b),
					   A,
					   *P,
					   static_cast<Vector<real_t>&>(u));
    break;
  }

  case (KrylovSolverOptions::iterativeLUFactorization): {
//     IterativeLUFactorization<1,real,real_t>(static_cast<const Vector<real_t>&>(b),
// 					      static_cast<SparseMatrix<real_t>&>(A),
// 					      static_cast<Vector<real_t>&>(u));
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);

    break;
  }
  default: {
    fferr(2) << '\n' << __FILE__ << ':' << __LINE__
	     << ':' << "Not implemented\n";
    std::exit(1);
  }
  }
}


//====================================================================

void DGKrylovSolver::solve(BaseVector& u, const Problem& problem)
{
  // initializing the timer.
  Timer t;
  t.start();

//  KrylovSolverDim(u, __A, __b, problem, __meshShape, __type, __pType);

  KrylovSolverDim(u, __A, __b, problem, __meshShape,
		  KrylovSolverOptions::biConjugateGradient,
		  KrylovSolverOptions::diagonal);

  // measure the time
  t.stop();
  ffout(2) << "Krylov solver:\n"  << t << '\n';
}
