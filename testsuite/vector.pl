#! /usr/bin/perl -w

# A detailed analysis of all operations on type vector/vertex.

# Currently, vectors and vertices are identical types. When this
# changes, a separate "vertex.pl" test will have to be written.

require 'check.ph';

# It is currently (as of 18/7/03) impossible to display the value of
# one vector with "cout", even by saying "cout << x(vector)". So this
# test cannot be fully developed as yet.

Run(<< 'EOF');
vector v = (1,2,3);
cout << "x(v) = " << x(v) << "\n";
cout << "y(v) = " << y(v) << "\n";
cout << "z(v) = " << z(v) << "\n";
EOF

NumCheck('x\v\) = ',1);
NumCheck('y\v\) = ',2);
NumCheck('z\v\) = ',3);

Report();
