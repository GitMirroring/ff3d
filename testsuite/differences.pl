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

# Defines a povray difference of multiple objects and checks whether
# ff3d reads it in properly.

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
