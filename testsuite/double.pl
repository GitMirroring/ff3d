#! /usr/bin/perl -w

# A detailed analysis of all operations on type double.

require 'check.ph';

Run(<< 'EOF');
double a = 1;
double e = 2.71828;
cout << "a = " << a << "\n";
cout << "e = " << e << "\n";
cout << "e - exp(a) = " << e - exp(a) << "\n";
EOF

LineCheck('a = 1');
NumCheck('e = ',2.71828);
NumCheck('e - exp\(a\) = ',0,1e-4);

Report();
