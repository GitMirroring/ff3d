#! /usr/bin/perl -w

#  This file is part of ff3d - http://www.freefem.org/ff3d
#  Copyright (C) 2003  Laboratoire J.-L. Lions UPMC Paris

#  This program is free software; you can redistribute it and/or modify
#  it under the terms of the GNU General Public License as published by
#  the Free Software Foundation; either version 2, or (at your option)
#  any later version.

#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU General Public License for more details.

#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software Foundation,
#  Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  

#  $Id$

# A real-world test case from Stephane Del Pino's PhD Thesis,
# paragraph 4.2.4: natural convection.

require 'check.ph';

# Povray scene: two cylinders assembled in a T shape.
WriteFile('test.pov',<< 'EOF');
union {
  cylinder {<0.3,0.5,0.5>, <1,0.5,0.5>, 0.1 }
  cylinder {<0.3,0.5,0>,   <0.3,0.5,1>, 0.1 }

  pigment { color rgb <1,0,0> }
}

EOF

Run(<< 'EOF');
vector n = (20,20,20);
vertex A = (0,0,0);
vertex B = (1,1,1);

scene S = pov("test.pov");
mesh M = structured(n,A,B);
domain Omega = domain(S,outside(<1,0,0>));
mesh T=surface(Omega,M); save(opendx,"T.dat",T);

function u1 = 0;
function u2 = 0;
function u3 = 0;
function p = 0;

function teta0 = 0;

double dt = 1;
double K = 0.1;
double eps = 1E-3;

function Ki = 1-one(<1,0,0>);

double i=0;
for (i=0; i<10; i=i+1) {
   solve(teta) in Omega by M method(type=penalty),
     krylov(precond=diagonal), memory(matrix=sparse), cg(epsilon=1E-10)
   {
      pde(teta)
      teta-div(dt*grad(teta))=Ki*convect(Ki*u1,Ki*u2,Ki*u3,dt,teta0);
      teta = 100 on T;
      teta = 0 on M;
   };

   teta0 = Ki*teta;
   u1 = 0;
   u2 = 0;
   u3 = 0;
   p = 0;

   solve(u1,u2,u3,p) in Omega by M
     method(type=eliminate), krylov(precond=none,type=cg),
     cg(epsilon=1E-5), memory(matrix=none)
   {	
      pde(u1)
	(1-Ki)*u1-div(Ki*grad(u1))+Ki*dx(p)=0;

      u1 = 0 on M;
      u1 = 0 on T; 

      pde(u2)
	(1-Ki)*u2-div(Ki*grad(u2))+Ki*dy(p)=K*teta0;

      u2 = 0 on M;
      u2 = 0 on T; 

      pde(u3)
	(1-Ki)*u3-div(Ki*grad(u3))+Ki*dz(p)=0;

      u3 = 0 on M;
      u3 = 0 on T;

      pde(p)
	-div(eps*grad(p))+eps*p+Ki*dx(u1)+Ki*dy(u2)+Ki*dz(u3)=0;
   };
   save(opendx,"u".i.".dat", u1, M); save(opendx,"v".i.".dat", u2, M);
   save(opendx,"w".i.".dat", u3, M); save(opendx,"p".i.".dat", p, M);

   save(opendx,"teta".i.".dat", teta0, M);
}
EOF

# Compares the resulting output with a reference

VectorCheck('test.bb','natural-convection-ref.bb',1e-6);

Report();
