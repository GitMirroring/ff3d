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

ReferenceCounting<Shape> InsideListExpressionAnd::shape(const Scene& S)
{
  Intersection* intersection = new Intersection();

  (*intersection).AddObject((*__node1).shape(S));
  (*intersection).AddObject((*__node2).shape(S));

  return intersection;
}

ReferenceCounting<Shape> InsideListExpressionOr::shape(const Scene& S)
{
  Union* merge = new Union();

  (*merge).AddObject((*__node1).shape(S));
  (*merge).AddObject((*__node2).shape(S));

  return merge;
}


ReferenceCounting<Shape> InsideListExpressionNot::shape(const Scene& S)
{
  return new Not((*__node).shape(S));
}

ReferenceCounting<Shape> InsideListExpressionLeaf::shape(const Scene& S)
{
  Union* merge = new Union();

  TinyVector<3> reference = (*__leaf).reference();

  for (size_t i = 0; i<S.nbObjects(); ++i) {
    if (S.object(i).reference() == reference) {
      (*merge).AddObject(S.object(i));
    }
  }

  if ((*merge).NbObjects() == 0) {
    fferr(0) << "\nNo object has reference " << reference << " in scene\n";
    std::exit(1);
  }

  if ((*__leaf).inside()) {
    return merge;
  } else {
    return new Not(merge);
  }
}

