#! /usr/bin/perl -w

# povray difference

require 'check.ph';

$sig = << 'EOF';
-1,-1,-1:0
-1,-1,0:0
-1,-1,1:0
-1,0,-1:0
-1,0,0:0
-1,0,1:0
-1,1,-1:0
-1,1,0:0
-1,1,1:0
0,-1,-1:0
0,-1,0:0
0,-1,1:0
0,0,-1:0
0,0,0:0
0,0,1:0
0,1,-1:0
0,1,0:0
0,1,1:0
1,-1,-1:0
1,-1,0:0
1,-1,1:0
1,0,-1:0
1,0,0:0
1,0,1:0
1,1,-1:0
1,1,0:0
1,1,1:1
EOF

SceneCheck(<< 'EOF',$sig);

// The following scene extract 7 small cubes from one big cube. Only
// point (1,1,1) should remain in the signature grid.

difference{
    box{
	<-1.1,-1.1,-1.1>, <1.1,1.1,1.1>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <-1,0,0>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <0,-1,0>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <0,0,-1>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <-1,-1,0>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <-1,0,-1>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <0,-1,-1>
    }
    box{
	<-0.1,-0.1,-0.1>, <1.1,1.1,1.1>
	translate <-1,-1,-1>
    }
    pigment{color rgb <1,0,0>}
}
EOF

Report();
