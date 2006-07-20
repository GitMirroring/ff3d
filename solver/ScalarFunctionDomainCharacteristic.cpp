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

#include <Domain.hpp>
#include <ScalarFunctionDomainCharacteristic.hpp>

real_t ScalarFunctionDomainCharacteristic::
operator()(const TinyVector<3, real_t>& X) const
{
  return __domain->inside(X);
}

ScalarFunctionDomainCharacteristic::
ScalarFunctionDomainCharacteristic(ConstReferenceCounting<Domain> domain)
  : ScalarFunctionBase(ScalarFunctionBase::domainCharacteristic),
    __domain(domain)
{
  ;
}

ScalarFunctionDomainCharacteristic::
ScalarFunctionDomainCharacteristic(const ScalarFunctionDomainCharacteristic& f)
  : ScalarFunctionBase(f),
    __domain(f.__domain)
{
  ;
}

ScalarFunctionDomainCharacteristic::
~ScalarFunctionDomainCharacteristic()
{
  ;
}
