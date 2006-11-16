//  This file is part of ff3d - http://www.freefem.org/ff3d
//  Copyright (C) 2001, 2002, 2003 Stéphane Del Pino

//  This program is free software; you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation; either version 2, or (at your option)
//  any later version.

//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.

//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software Foundation,
//  Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.  

//  $Id$

#include <FieldFunctionWriterBase.hpp>

#include <ScalarFunctionBase.hpp>
#include <Mesh.hpp>

FieldFunctionWriterBase::
FieldFunctionWriterBase(ConstReferenceCounting<ScalarFunctionBase> f1,
			ConstReferenceCounting<ScalarFunctionBase> f2,
			ConstReferenceCounting<ScalarFunctionBase> f3,
			ConstReferenceCounting<Mesh> mesh,
			const std::string& fileName,
			const std::string& CR)
  : __f1(f1),
    __f2(f2),
    __f3(f3),
    __mesh(mesh),
    __fileName(fileName),
    __CR(CR)
{
  ;
}

FieldFunctionWriterBase::
~FieldFunctionWriterBase()
{
  ;
}
