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

#include <InsideListExpression.hpp>

#include <Scene.hpp>
#include <Object.hpp>
#include <Union.hpp>
#include <Intersection.hpp>
#include <Not.hpp>

ReferenceCounting<Object> InsideListExpressionAnd::objects(const Scene& S)
{
  Intersection* intersection = new Intersection();

  (*intersection).push_back((*__node1).objects(S));
  (*intersection).push_back((*__node2).objects(S));

  return new Object(intersection, TinyVector<3>( 0 ));
}

ReferenceCounting<Object> InsideListExpressionOr::objects(const Scene& S)
{
  Union* merge = new Union();

  (*merge).push_back((*__node1).objects(S));
  (*merge).push_back((*__node2).objects(S));

  return new Object(merge, TinyVector<3>( 0 ));
}


ReferenceCounting<Object> InsideListExpressionNot::objects(const Scene& S)
{
  return new Object(new Not((*__node).objects(S)), TinyVector<3>( 0 ));
}

ReferenceCounting<Object> InsideListExpressionLeaf::objects(const Scene& S)
{
  Union* merge = new Union();

  TinyVector<3> reference = (*__leaf).reference();

  for (size_t i = 0; i<S.nbObjects(); ++i) {
    if (S.object(i).reference() == reference) {
      (*merge).push_back(new Object(S.object(i)));
    }
  }

  if ((*merge).begin() == (*merge).end()) {
    fferr(0) << "\nNo object has reference " << reference << " in scene\n";
    std::exit(1);
  }

  if ((*__leaf).inside()) {
    return new Object(merge, reference);
  } else {
    return new Object(new Not(new Object(merge, TinyVector<3>( 0 ))), reference);
  }
}

