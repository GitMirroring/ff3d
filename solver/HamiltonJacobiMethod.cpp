#include <Structured3DMesh.hpp>

#include <HamiltonJacobiMethod.hpp>

HamiltonJacobiMethod::
HamiltonJacobiMethod()
{
  ffout(0) << "running discontinuous Galerkin method\n";

  TinyVector<3, real_t> a(0,0,0);
  TinyVector<3, real_t> b(1,1,1);

  const size_t nx = 10;
  const size_t ny = 10;
  const size_t nz = 10;

  Structured3DMeshShape shape(nx, ny, nz, a, b);

  Structured3DMesh mesh(shape);

  const size_t& hx = mesh.hx();
  const size_t& hy = mesh.hy();
  const size_t& hz = mesh.hz();

  Vecteur<real_t> u(mesh.numberOfVertices());
  u = 0;

  for (size_t i=1; i<nx-1; ++i) {
    for (size_t j=1; j<ny-1; ++j) {
      for (size_t k=1; k<nz-1; ++k) {
	size_t number = mesh.vertexNumber(mesh.vertex(i,j,k));
      }
    }
  }
}
