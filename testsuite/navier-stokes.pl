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
# paragraph 4.2.2: Navier-Stokes.

require 'check.ph';

WriteFile('test.pov',<< 'EOF');
cylinder {
  <0.5,0.5,0>, <0.5,0.5,1>, 0.1
  pigment { color rgb <1,0,0> }
}
EOF

Run(<< 'EOF');
vector n = (200,40,40);
vertex A = (0,0,0);
vertex B = (5,1,1);
mesh M = structured(n,A,B);
scene S = pov("test.pov");
domain Omega = domain(S,outside(<1,0,0>));

femfunction Ki(M) = 1 - one(<1,0,0>);
femfunction Penalty(M) = 1e5 * one(<1,0,0>);

// Computes the area of Omega
double area = int(M)(Ki);

// Cylinder diameter is 0.2 => Re = 400
function uin = 12.5;
function mu = 0.005 * Ki;
femfunction u0(M) = uin;
femfunction v0(M) = 0;
femfunction w0(M) = 0;
femfunction p0(M) = 2 - x;

double dt = 0.01;
double eps = 0.001;
double pp;
double qq;

double i = 0;

do{
    solve(u) in Omega by M memory(matrix=none),method(type=eliminate),
    krylov(type=cg,precond=diagonal){

	pde(u)
	    (Ki/dt+Penalty)*u - div(mu*grad(u))
	    = Ki*((1/dt)*convect(u0,v0,w0,dt,u0) - dx(p0));

	u = uin on M xmin;
	u = convect(u0,v0,w0,dt,u0) on M xmax;
    };

    solve(v) in Omega by M memory(matrix=none),method(type=eliminate),
    krylov(type=cg,precond= diagonal){
	
	pde(v)
	    (Ki/dt+Penalty)*v - div(mu*grad(v))
	    = Ki*((1/dt)*convect(u0,v0,w0,dt,v0) - dy(p0));

	v = 0 on M xmin;
	v = convect(u0,v0,w0,dt,v0) on M xmax;
	v = 0 on M ymin;
	v = 0 on M ymax;
    };

    solve(w) in Omega by M memory(matrix=none),method(type=eliminate),
    krylov(type=cg,precond=diagonal){

	pde(w)
	    (Ki/dt+Penalty)*w - div(mu*grad(w))
	    = Ki*((1/dt)*convect(u0,v0,w0,dt,w0) - dz(p0));

	w = 0 on M xmin;
	w = convect(u0,v0,w0,dt,w0) on M xmax;
	w = 0 on M zmin;
	w = 0 on M zmax;
    };

    qq = int(M)(Ki*(dx(u)+dy(v)+dz(w)))/area;
    solve(q) in Omega by M memory(matrix=none),method(type=eliminate),
    krylov(type=cg,precond=diagonal){

	pde(q)
	    (Ki*eps*dt)*q - div((Ki*dt)*grad(q))
	    = Ki*(dx(u)+dy(v)+dz(w) - qq);

	q = 0 on M xmax;
    };

    p0 = p0 - q;
    pp = int(M)(Ki*p0)/area;
    p0 = Ki*(p0 - pp);
    u0 = Ki*(u + (dt*dx(q)));
    v0 = Ki*(v + (dt*dy(q)));
    w0 = Ki*(w + (dt*dz(q)));

    save(opendx,"u".i.".dx",Ki*u,M);
    save(opendx,"v".i.".dx",Ki*v,M);
    save(opendx,"w".i.".dx",Ki*w,M);
    save(opendx,"p".i.".dx",Ki*p0,M);

    i = i+1;
    cout << "i = " << i << "\n";

} while(i <= 400);
EOF

# Compares the resulting output with a reference

VectorCheck('test.bb','navier-stockes-ref.bb',1e-6);

Report();
