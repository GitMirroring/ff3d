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

# Tools for the FreeFEM3D checking procedure

# Error count
$errors = 0;

# ff3d execution trace
$output = '';

# Gives a different name to every test file, to make sure we can run
# tests in parallel.
$nametag = `basename $0 .pl`;
chomp $nametag;

# Creates a file with the given filename and contents

sub WriteFile{
    my($name,$contents) = @_;

    open FILE,"> $name";
    print FILE $contents;
    close FILE;
}

# Erase the given list of file if they exist, to make sure that any
# results comparisons will use new values.

sub CleanUp{
    my(@files)=@_;
    foreach $file (@files){
	unlink $file if -f $file;
    }
}

# Runs ff3d on the program given as parameter

sub Run{
    my ($program,$name) = @_;

    # The program can be provided either as a full program text, or as
    # a file name.
    if(defined $name){
	ReportAndDie("File $name not here") unless -f $name;
    }
    else{
	# Writes the program into a file for ff3d to read.
	$name = "test-$nametag.ff";
	open PROGRAM,"> $name";
	print PROGRAM $program;
	close PROGRAM;
    }

    # Where to find the executable
    # Default value
    $ff3d = '../ff3d';
    # User-defined environment
    $ff3d = $ENV{FF3DTEST} if defined $ENV{FF3DTEST};

    # Runs ff3d, displays its output but also stores it into $output.

    print "*** check.pl: running \"$ff3d $name\"\n";
    system "$ff3d $name | tee test-$nametag.out";
    if($?){
	print $output;
	ReportAndDie("*** ff3d crashed");
    }
    ReportAndDie("$ff3d produced no output") unless -f "test-$nametag.out";
    $output = `cat test-$nametag.out`;
}

# Checks that one expected result (expressed as a regexp) is present
# in $output. Regexp matches use the /m modifier so that ^ and $
# identify to he extremities of one line.

sub LineCheck{
    my ($expect) = @_;
    if($output !~ /$expect/m){
	print "*** Error: Checking regexp \"$expect\" failed\n";
	$errors += 1;
    }
}

# Checks a numerical value to a given precision. The value is found on
# a line starting with the regexp $title. The value is then compared
# to the reference value $ref. If $ref is non-zero, $prec in a
# relative acceptable variation. If $ref is zero, $prec is an absolute
# acceptable variation.

sub BoundCheck{
    my($title,$value,$ref,$prec) = @_;

    # Is it in the given bounds?
    if(($ref == 0 && ($value < -$prec || $value > $prec))
       || ($ref > 0
	   && ($value < (1-$prec)*$ref || $value > (1+$prec)*$ref))
       || ($ref < 0
	   && ($value < (1+$prec)*$ref || $value > (1-$prec)*$ref))
       ){
	print "*** $title$value (it should be $ref +/- $prec)\n";
	$errors += 1;
    }
}

sub NumCheck{

    my($title,$ref,$prec) = @_;

    # If $prec is not defined, it is supposed to be 0 (perfect match
    # between $value and $ref).

    $prec = 0 unless defined $prec;
    ReportAndDie("Precision should be positive") unless $prec >= 0;

    if($output =~ /$title\s*([0-9\.eE+-]+)/m){
	my $value = $1;

	# Is this really a number?
	if ($value == 0 && $value ne "0")  {
	    print "*** $title $value doesn't look like a number\n";
	    $errors += 1;
	}

	BoundCheck($title,$value,$ref,$prec);
    }
    else{
	print "*** \"$title\" not found\n";
	$errors += 1;
    }
}

# Final report, after all checks have been done on one ff3d run.

sub Report{
    open STATS,">> STATS";
    my $now = localtime;
    print STATS "$now $nametag : $errors error(s)\n";
    close STATS;

    if($errors > 0){
	die "*** $errors error(s)";
    }
}

# This routine produces a final before dying (very useful for parallel
# tests, where one silently-crashing test may not be noticed among the
# other messages).

sub ReportAndDie{
    my($msg) = @_;
    $errors++;
    print $msg,"\n";
    Report();
}

# Builds the given povray scene, read it in ff3d and checks wether the
# given signature is ok.

sub SceneCheck{
    my ($povray,$signature)  =@_;
    WriteFile("test-$nametag.pov",$povray);

    # Builds a ff3d script that loads the scene in and checks its
    # indicator function on points spread evenly on a unit cube (from
    # (-1,-1,-1) to (1,1,1)).

    my $script = "scene S = pov(\"test-$nametag.pov\");\n";
    for(my $x = -1;$x <= 1;$x++){
	for(my $y = -1;$y <= 1;$y++){
	    for(my $z = -1;$z <= 1;$z++){
		$script .= "cout << $x << \",\" << $y << \",\" << $z;\n"
		    ."cout << \":\" << one(<1,0,0>)($x,$y,$z) << \"\\n\";\n\n";
	    }
	}
    }

    Run($script);

    # Tests each line in the signature separately, just to make error
    # reports more precise.

    my @sig = split /\n/,$signature;
    foreach my $line (@sig){
	LineCheck('^'.$line.'$');
    }
}

# Povray scene for domain tests
sub WriteDomainPovrayScene{
    WriteFile("test-$nametag.pov",<< 'EOF');

/* One big sphere */
sphere{
	<0,0,0>,1.1
	pigment{color rgb <1,0,0>}
}

/* One smaller sphere, centered on a test point and intersecting the
first sphere. A test point is contained in the intersection */

sphere{
	<1,0,0>,0.5
	pigment{color rgb <0,1,0>}
}

/* One smaller sphere, centered on a test point which is not reached
by the first sphere. */

sphere{
	<1,1,1>,0.5
	pigment{color rgb <0,0,1>}
}
EOF
}

# Builds a domain with the given domain operations, reads it in ff3d
# and checks wether the given signature is ok.

sub DomainCheck{
    my ($domainop,$signature)  =@_;

    # The list of useful povray objects, written to one povray file
    # and used as necessary in the following FF3D script.
    WriteDomainPovrayScene();

    # Builds a ff3d script that loads the scene in and checks its
    # indicator function on points spread evenly on a unit cube (from
    # (-1,-1,-1) to (1,1,1)).

    my $script = "scene S = pov(\"test-$nametag.pov\");\n"
    ."domain O = domain(S,$domainop);\n";
    for(my $x = -1;$x <= 1;$x++){
	for(my $y = -1;$y <= 1;$y++){
	    for(my $z = -1;$z <= 1;$z++){
		$script .= "cout << $x << \",\" << $y << \",\" << $z;\n"
		    ."cout << \":\" << one(O)($x,$y,$z) << \"\\n\";\n\n";
	    }
	}
    }

    Run($script);

    # Tests each line in the signature separately, just to make error
    # reports more precise.

    my @sig = split /\n/,$signature;
    foreach my $line (@sig){
	LineCheck('^'.$line.'$');
    }
}

# Builds a domain, then runs a simple differential equation resolution
# to give different values to inside and outside points.

sub DomainMeshCheck{

    # $domainop = required domain operation
    # $bc = value of Dirichlet boundary condition on outside mesh boundary
    # $signature = expected result

    my ($domainop,$bc,$signature) = @_;

    # The list of useful povray objects, written to one povray file
    # and used as necessary in the following FF3D script.
    WriteDomainPovrayScene();

    # The FF3D script, using the above povray objects and the domain
    # composed as described in the perl script. The problem to solve
    # is chosen so that the inside of the domain will converge to the
    # numerical value 1, and the outside to a value smaller than one.

    my $script = "scene S = pov(\"test-$nametag.pov\");\n";
    $script .= "domain O = domain(S,$domainop);\n";
    $script .= << 'EOF';

vertex a = (-2,-2,-2);
vertex b = (2,2,2);

// Because of the way the dirichlet conditions are applied, tests
// points should not be too close to the boundary, compared to the
// hexahedra size (the equations are not solved on the outside of
// the fictitious computational domain any more). So we need a
// big number of points in each direction to reduce the size of the
// boundary layer (2 elements thick).

vector n = (27,27,27);

mesh M = structured(n,a,b);

solve (u) in O by M{
    pde(u)
	-div(grad(u)) = 0;

    // Defines a Dirichlet boundary condition on the frontier. Its
    // value is 0 on the outside cube, and 1 on the embedded object.
    // Therefore, the correct solution for the above problem is one
    // on all points inside the object, and a value between 0 and 1
    // at all other points.
EOF

    # Only set boundary conditions on existing boundaries (see
    # WriteDomainPovrayScene() for list of all possible objects).

    $script .= "u = 1 on <1,0,0>;\n" if $domainop =~ /<1,0,0>/;
    $script .= "u = 1 on <0,1,0>;\n" if $domainop =~ /<0,1,0>/;
    $script .= "u = 1 on <0,0,1>;\n" if $domainop =~ /<0,0,1>/;

    # The outside Dirichlet boundary condition value has to change
    # depending on whether we compute the Laplacian on the inside or
    # on the outside of the immersed object.

    $script .= "u = $bc on M;\n}\n";

    # Debugging output

    $script .= "save(medit,\"test\",M);\nsave(medit,\"test\",u,M);\n";

    # Final trace output, aimed at testing point values scattered
    # around the domain.

    for(my $x = -1;$x <= 1;$x++){
	for(my $y = -1;$y <= 1;$y++){
	    for(my $z = -1;$z <= 1;$z++){

		# Coordinates display

		$script .= "cout << $x << \",\" << $y << \",\" << $z"
		    ." << \":\";\n";

		# Value of u. Values are rounded to one or zero
		# because we are only interested in checking if the
		# point belongs to the defined domain or not.

		$script .= "if(u($x,$y,$z) > 0.9) cout << \"1\\n\";\n"
		    . "else cout << \"0\\n\";\n";
	    }
	}
    }

    # Runs FF3D script

    Run($script);

    # Tests each line in the signature separately, just to make error
    # reports more precise.

    my @sig = split /\n/,$signature;
    foreach my $line (@sig){
	LineCheck('^'.$line.'$');
    }
}

# Reads data from a file in edit format and gives back a array of
# floating point values
sub ReadMEdit{
    my ($filename) = @_;
    ReportAndDie("$filename does not exist") unless -f $filename;
    open DATA,"<$filename";
    my $firstline = <DATA>;
    ReportAndDie("$filename is not in the required MEdit format")
	unless $firstline =~ /^3\s+1\s+(\d+)\s+2$/;
    my $nbval = $1;

    my @vals = ();
    while(<DATA>){
	ReportAndDie("Error in $filename data") unless /^\s*([0-9.+-eE]+)\s*$/;
	push @vals,$1;
    }
    close DATA;

    ReportAndDie("$filename does not contain the right amount of data")
	unless @vals == $nbval;

    return @vals;
}

# Computes the L2 norm of the difference between two vectors. The two
# vectors are passed as references.

sub L2Diff{
    my($ref1,$ref2) = @_;
    ReportAndDie("The two vectors should have the same size")
	unless @$ref1 == @$ref2;
    my $diff = 0;
    for(my $i = 0;$i < @$ref1;$i++){
	$diff += ($$ref2[$i] - $$ref1[$i])**2;
    }
    return sqrt($diff);
}

# Checks that two result files in MEdit format contain the same value.

sub VectorCheck{

    # If $difffile is defined, we can produce a file containing the
    # difference between file1 and file and readable in MEdit.

    my ($file1,$file2,$prec,$difffile) = @_;

    # Read the two vectors
    my @vec1 = ReadMEdit($file1);
    my @vec2 = ReadMEdit($file2);
    ReportAndDie("The two vectors should have the same size")
	unless @vec1 == @vec2;
    my $maxdelta = 0;
    my $maxref = 0;

    # Compute the difference between the two vectors.
    my @diff;
    for(my $i = 0;$i < @vec1;$i++){

	# Difference check
	$diff[$i] = $vec1[$i]-$vec2[$i];
	if(abs($diff[$i]) > $prec){
	    $errors++;
	    $maxdelta = abs($diff[$i]);
	    $maxref = $i;
	}
    }

    # Houston, we have a problem!
    if($maxref != -1){

	# Clear error message.
	print "*** Delta Max ($file1,$file2) = $maxdelta\n";

	# Produces a new file containing the result for MEdit, if requested.
	if(defined $difffile){
	    open DIFF,"> $difffile-diff.bb";
	    print DIFF "3 1 ",scalar(@diff)," 2\n";
	    for(my $i = 0;$i < @diff;$i++){
		print DIFF $diff[$i],"\n";
	    }
	    close DIFF;

	    # Also copies a mesh file under the right name, since
	    # MEdit requires it.
	    ReportAndDie("$difffile.mesh does not exist")
		unless -f "$difffile.mesh";
	    system "cp $difffile.mesh $difffile-diff.mesh";

	    print "*** Diff file $difffile-diff produced\n";
	}
    }
}

1;
