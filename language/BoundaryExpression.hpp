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

#ifndef _BOUNDARY_EXPRESSION_HPP_
#define _BOUNDARY_EXPRESSION_HPP_

#include <Expression.hpp>

#include <Vector3Expression.hpp>
#include <Variable.hpp>


/*!
  \class BoundaryExpression

  This class defines the base class of Boundary expressions (which
  are used for boundary boundarys)

  \author Stephane Del Pino
*/
class Boundary;
class BoundaryExpression
  : public Expression
{
public:
  enum BoundaryType {
    undefined,
    structured3DMesh,
    surfaceMesh,
    povray,
    variable
  };

private:
  BoundaryExpression::BoundaryType __boundaryType;

protected:
  ReferenceCounting<Boundary> __boundary;

public:
  const BoundaryExpression::BoundaryType& boundaryType() const
  {
    return __boundaryType;
  }

  ReferenceCounting<Boundary> boundary();

  BoundaryExpression(const BoundaryExpression& e);

  BoundaryExpression(const BoundaryExpression::BoundaryType& t);

  virtual ~BoundaryExpression();
};

class BoundaryExpressionStructured3DMesh
  : public BoundaryExpression
{
private:
  bool __faces[6];

  std::ostream& put(std::ostream& os) const;

public:
  void execute();

  BoundaryExpressionStructured3DMesh()
    : BoundaryExpression(BoundaryExpression::structured3DMesh)
  {
    for (size_t i=0; i<6; ++i)
      __faces[i] = true;
  }

  BoundaryExpressionStructured3DMesh(int faceNumber)
    : BoundaryExpression(BoundaryExpression::structured3DMesh)
  {
    for (size_t i=0; i<6; ++i)
      __faces[i] = false;
    __faces[faceNumber] = true;
  }

  ~BoundaryExpressionStructured3DMesh()
  {
    ;
  }
};

/*!
  \class BoundaryExpressionSurfaceMesh

  This class defines the class of Surface Mesh Boundary expressions.

  \author Stephane Del Pino
 */
class BoundaryExpressionSurfaceMesh
  : public BoundaryExpression
{
private:
  ReferenceCounting<MeshExpression> __surfaceMeshExpression;

  std::ostream& put(std::ostream& os) const;

public:
  void execute();

  BoundaryExpressionSurfaceMesh(ReferenceCounting<MeshExpression> m);

  BoundaryExpressionSurfaceMesh(const BoundaryExpressionSurfaceMesh& m);

  ~BoundaryExpressionSurfaceMesh();
};

/*!
  \class BoundaryExpressionPOVRay

  This class defines the class of POVRay Boundary expressions.

  \author Stephane Del Pino
 */
class BoundaryExpressionPOVRay
  : public BoundaryExpression
{
private:
  ReferenceCounting<Vector3Expression> __povrayReference;

  std::ostream& put(std::ostream& os) const;

public:
  void execute();

  BoundaryExpressionPOVRay(ReferenceCounting<Vector3Expression> r)
    : BoundaryExpression(BoundaryExpression::povray),
      __povrayReference(r)
  {
    ;
  }

  BoundaryExpressionPOVRay(const BoundaryExpressionPOVRay& r)
    : BoundaryExpression(r),
      __povrayReference(r.__povrayReference)
  {
    ;
  }

  ~BoundaryExpressionPOVRay()
  {
    ;
  }
};

#endif // _BOUNDARY_EXPRESSION_HPP_

