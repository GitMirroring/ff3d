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

CleanUp('natural-convection-u.bb',
	'natural-convection-v.bb',
	'natural-convection-w.bb',
	'natural-convection-p.bb',
	'natural-convection-theta.bb');
Run('','natural-convection.ff');

# Compares the resulting output with a reference

VectorCheck('natural-convection-u.bb','natural-convection-u-ref.bb',1e-6);
VectorCheck('natural-convection-v.bb','natural-convection-v-ref.bb',1e-6);
VectorCheck('natural-convection-w.bb','natural-convection-w-ref.bb',1e-6);
VectorCheck('natural-convection-p.bb','natural-convection-p-ref.bb',1e-6);
VectorCheck('natural-convection-theta.bb',
	    'natural-convection-theta-ref.bb',1e-6);

Report();
