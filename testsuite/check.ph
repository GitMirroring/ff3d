# Tools for the FreeFEM3D checking procedure
# $Id$

# Error count
$errors = 0;

# ff3d execution trace
$output = '';

# Runs ff3d on the program given as parameter

sub Run{
    my ($program) = @_;

    # Writes the program into a file for ff3d to read.
    open PROGRAM,"> test.ff";
    print PROGRAM $program;
    close PROGRAM;

    # Runs ff3d and stores its output into $output
    $output = `../ff3d test.ff`;
    die "*** ff3d could not be run" if $?;
}

# Checks that one expected result (expressed as a regexp) is present
# in $output.

sub Check{
    my ($expect) = @_;
    if($output !~ /$expect/){
	print "*** Error: \"$expect\" not found\n";
	$errors += 1;
    }
}

# Checks a numerical value to a given precision. The value is found on
# a line starting with the regexp $title. The value is then compared
# to the reference value $ref. If $ref is non-zero, $prec in a
# relative acceptable variation. If $ref is zero, $prec is an absolute
# acceptable variation.

sub NumCheck{

    my($title,$ref,$prec) = @_;

    # If $prec is not defined, it is supposed to be 0 (perfect match
    # between $value and $ref).

    $prec = 0 unless defined $prec;
    die "Precision should be positive" unless $prec >= 0;

    if($output =~ /$title\s*([0-9\.eE+-]+)/){
	my $value = $1;

	# Is this really a number?
	if ($value == 0 && $value ne "0")  {
	    print "*** $title $value doesn't look like a number\n";
	    $errors += 1;
	}

	# Is it in the given bounds?
	if(($ref == 0 && ($value < -$prec || $value > $prec))
	   || ($ref > 0
	       && ($value < (1-$prec)*$ref || $value > (1+$prec)*$ref))
	   || ($ref < 0
	       && ($value < (1+$prec)*$ref || $value > (1-$prec)*$ref))
	   ){
	    print "*** $title $value should be $ref\n";
	    $errors += 1;
	}
    }
    else{
	print "*** \"$title\" not found\n";
	$errors += 1;
    }
}

# Final report, after all checks have been done on one ff3d run.

sub Report{
    if($errors > 0){
	print "*** Erroneous output:\n";
	print $output;
	print "*** $errors error(s)\n";
	die;
    }
}

1;
