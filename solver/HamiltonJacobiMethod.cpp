#include <Structured3DMesh.hpp>

#include <HamiltonJacobiMethod.hpp>

HamiltonJacobiMethod::
HamiltonJacobiMethod()
{
  ffout(0) << "running Hamilton Jacobi\n";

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
	size_t numberijk = mesh.vertexNumber(mesh.vertex(i,j,k));
	size_t numberipjk = mesh.vertexNumber(mesh.vertex(i+1,j,k));
	size_t numberimjk = mesh.vertexNumber(mesh.vertex(i-1,j,k));

	double uip=u[numberipjk];
	double uim=u[numberimjk];

	size_t numberijpk = mesh.vertexNumber(mesh.vertex(i,j+1,k));
	size_t numberijmk = mesh.vertexNumber(mesh.vertex(i,j-1,k));

	double ujp=u[numberijpk];
	double ujm=u[numberijmk];

	size_t numberijkp = mesh.vertexNumber(mesh.vertex(i,j,k+1));
	size_t numberijkm = mesh.vertexNumber(mesh.vertex(i,j,k-1));

	double ukp=u[numberijkp];
	double ukm=u[numberijkm];

	double alfa1=1.;
	double alfa2=1.;
	double alfa3=1.;
	
	double ux1=(uip-uim)/hx/2.;
	double ux2=(ujp-ujm)/hy/2.;
	double ux3=(ukp-ukm)/hz/2.;

	double coefden=(alfa1/hx+alfa2/hy+alfa3/hz);

	double H=sqrt(ux1*ux1+ux2*ux2+u3*ux3)-1.;
	u[numberijk]=H-(alfa1*(uip+uim)/dx+alfa2*(ujp+ujm)/dy+alfa3*(ukp+ukm)/dz);
	u[numberijk]/=-den;
      }
    }
  }
}
