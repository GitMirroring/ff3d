#! /usr/bin/perl -w

# Test of the "scene" keyword

require 'check.ph';

Run(<< 'EOF');
vector n = (10,10,10);
vertex a = (0,0,0);
vertex b = (1,1,1);
mesh M = structured(n,a,b);
EOF

### Not implemented yet!
LineCheck('toto');

Report();
