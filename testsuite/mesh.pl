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

# Test of the "mesh" keyword

require 'check.ph';

# The Povray scene. It uses intersections massively because that is
# what actvates the most of FF3D features. The resulting cube is also
# aligned with mesh elements because this is when many special cases
# arise.

WriteFile("test-mesh.pov",<< 'EOF');
intersection{
    plane{<1,0,0>,1.0}
    plane{<-1,0,0>,1.0}
    plane{<0,1,0>,1.0}
    plane{<0,-1,0>,1.0}
    plane{<0,0,1>,1.0}
    plane{<0,0,-1>,1.0}
    rotate <0.1,0.1,0.1>
    pigment{color rgb <1,0,0>}
}
EOF


# Depending on the number of elements in the regular mesh, there are
# many special cases arising. The chosen step for each loop should
# produce odd numbers, even numbers and multiples of 4 because this
# has an impact on whether a face of the above cube is aligned with
# the hexahedra from the regular mesh.

$Nmin = 10;
$Nmax = 16;
$Ninc = 3;

$nbcases = 0;
$umax = -1000;
$umin = +1000;
for($x = $Nmin;$x <= $Nmax;$x+=$Ninc){
    for($y = $Nmin;$y <= $Nmax;$y+=$Ninc){
	for($z = $Nmin;$z <= $Nmax;$z+=$Ninc){

	    print "mesh.pl: checking $x x $y x $z mesh ...\n";

	    $prog = 
		"vector n = ($x,$y,$z);\n"
		."vertex a = (-2,-2,-2);\n"
		."vertex b = (2,2,2);\n"
		. << 'EOF';
mesh M = structured(n,a,b);
scene S = pov("test-mesh.pov");
domain O = domain(S,inside(<1,0,0>));

solve(u) in O by M{

    pde(u)
	-div(grad(u)) = 1;
    u = 0 on <1,0,0>;
    u = 0 on M;
};

// Prints the value of one particular point, at the center of the
// domain. If the cube is correctly defined, this point should have a
// precise value.

cout << "u(0,0,0)=" << u(0,0,0) << "\n";

// Also saves the mesh, just for debugging purposes.
save(medit,"test",u,M);
save(medit,"test",M);
EOF

            # Since there are many special cases, it is unlikely that
            # they will all pass in the near future. Therefore,
            # instead of crashing at the first problem, we count the
            # number of failures.

            # Writes the program into a file for ff3d to read.
            open PROGRAM,"> test-mesh.ff";
	    print PROGRAM $prog;
	    close PROGRAM;

	    # Runs ff3d and stores its output into $errlist
	    $nbcases++;
	    $ff3d = '../ff3d';
	    $ff3d = $ENV{FF3DTEST} if defined $ENV{FF3DTEST};
	    $output = `$ff3d test-mesh.ff`;
	    if($?){
		$errors++;
		$errlist .= "*** Error with $x x $y x $z mesh\n";
	    }

	    # Also notes the value of u(0,0,0) because, even when the
	    # program does not return with an error, it can still
	    # produce wrong results. But there is no need to write U
	    # down when the program has already crashed because we
	    # already know there is a problem.

	    else{
		if($output !~ /^u\(0,0,0\)=([0-9\.eE+-]+)$/m){
		    die "Did not produce a value for U";
		}
		else{
		    $u = $1;
		    $umax = $u if $u > $umax;
		    $umin = $u if $u < $umin;
		}
	    }
	}
    }
}

print $errlist;
print "*** ".($nbcases - $errors)." success(es) out of $nbcases cases\n";

print "*** Min(U(0,0,0)) = ",$umin,", Max(U(0,0,0)) = ",$umax,"\n";
if(abs($umax - $umin) > 0.1){
    print"*** The value of U is suspicious\n";
    $errors++;
}

# Produces an non-zero output error code because the testing procedure
# (from Automake) needs it.

die if $errors > 0;
