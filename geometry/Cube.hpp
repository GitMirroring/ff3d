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

// This class provides a toolkit to manipulate Cubes. It inherits from the
// Shape class.

#ifndef CUBE_HPP
#define CUBE_HPP

#include <Shape.hpp>
#include <Index.hpp>
/*!
  \class Cube
  This is the class which defines a Virtual Reality Cube.

  \author Stéphane Del Pino.
*/
class Cube
  : public Shape
{
private:
  /*! Two oposite corners of the box:
    \li \a lower is the corner whose coordinates
    are the smallest (one by one)
    \li \a higher is the corner whose coordinates
    are the highest (one by one)
  */
  Vertex __lower, __higher; 

  //! returns true if the point \a p is inside the shape.
  inline const bool inShape(const TinyVector<3>& p) const;

  /*!
    Compute the distance to the face of the cube.
    \warning Should verify that it works for poinst inside the Cube.
  */
  inline const TinyVector<3> _distance(const TinyVector<3>& V) const;

  //! Prints the Cube informations using the stream \a s.
  std::ostream& put(std::ostream& s) const;

public:

  //! Copies the Cube \a C.
  const Cube& operator = (const Cube& C);

  /*!
    Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
    point of the surface of the Cube to a given \a \em V and which norm is
    1. If W is not on an edge or a corner WV is the external normal to the
    Cube.
  */
  inline const TinyVector<3> normal(const Vertex& V) const;

  //! Builds a Cube based on vertices \a a and \a b
  Cube(const Vertex& a, const Vertex& b);

  //! Default constructor.
  Cube();

  //! Copy constructor.
  Cube(const Cube& C);

  //! Destructor.
  ~Cube()
  {
    ;
  }
};

//! Returns true if the point \a p is inside the Cube.
inline const bool Cube::inShape(const TinyVector<3>& p) const
{
  return ((p[0] <= __higher.X()) && 
	  (p[1] <= __higher.Y()) && 
	  (p[2] <= __higher.Z()) &&
	  (p[0] >= __lower.X())  && 
	  (p[1] >= __lower.Y())  && 
	  (p[2] >= __lower.Z()));
}


/*!
  Computes the vector \f$ \overrightarrow{WV} \f$ where \em W the closest
  point of the surface of the Cube to a given \a \em V and which norm is
  1. If W is not on an edge or a corner WV is the external normal to the
  Cube.
*/
inline const TinyVector<3> Cube::normal(const Vertex& W) const
{
  const TinyVector<3>& v = W.Vector3();
  if (v[0] < __lower.X()) {
    return TinyVector<3>(1,0,0);
  } else if (v[0] > __higher.X()) {
    return TinyVector<3>(-1,0,0);
  } else  if (v[1] < __lower.Y()) {
    return TinyVector<3>(0,1,0);
  } else if (v[1] > __higher.Y()) {
    return TinyVector<3>(0,-1,0);
  } else  if (v[2] < __lower.Z()) {
    return TinyVector<3>(0,0,1);
  } else if (v[2] > __higher.Z()) {
    return TinyVector<3>(0,0,-1);
  } else {
    TinyVector<3> n = _distance(W);
    n /= -Norm(n);
    return n;
  }
}


/*!
  Compute the distance to the face of the cube.
  \warning Should verify that it works for poinst inside the Cube.
*/
inline const TinyVector<3> Cube::_distance(const TinyVector<3>& W) const
{
  Vertex * v = new Vertex[2];
  Vertex v0(0,0,0);
  Vertex v1(1,1,1);
  v[0] = v0;
  v[1] = v1;

  real_t xratio = __higher[0]-__lower[0];
  real_t yratio = __higher[1]-__lower[1];
  real_t zratio = __higher[2]-__lower[2];

  TinyVector<3> V(W[0]/(xratio)-__lower[0],
		  W[1]/(yratio)-__lower[1],
		  W[2]/(zratio)-__lower[2]);

  int imin = 0; // No problem to let those indices uninitialized.
  int jmin = 0;
  int kmin = 0;

  // The following loop will seak for the 3 closest corner vertices.
  real_t idist =1E10;
  real_t jdist =1E10;
  real_t kdist =1E10;
  for (size_t i=0; i<8; i++) {
    Index I(i);
    real_t d = Norm(V - TinyVector<3>(v[I[0]].X(),v[I[1]].Y(),v[I[2]].Z()));
    if (d < idist) {
      // store previous positions
      kdist = jdist;
      kmin  = jmin;
      jdist = idist;
      jmin  = imin;

      idist = d;
      imin  = i;
    } else if (d < jdist) {
      // store previous positions
      kdist = jdist;
      kmin  = jmin;

      jdist = d;
      jmin  = i;
    } else if (d < kdist) {
      kdist = d;
      kmin  = i;
    }
  }

  Index I(imin);
  Index J(jmin);
  Index K(kmin);

  TinyVector<3> OI (v[I[0]].X(),v[I[1]].Y(),v[I[2]].Z());
  TinyVector<3> OJ (v[J[0]].X(),v[J[1]].Y(),v[J[2]].Z());
  TinyVector<3> OK (v[K[0]].X(),v[K[1]].Y(),v[K[2]].Z());
  const TinyVector<3>& OV = V;

  TinyVector<3> IJ = OJ - OI;
  TinyVector<3> IK = OK - OI;
  TinyVector<3> IV = OV - OI;

  TinyVector<3> MV (OV); // This vector will contain the result

  real_t IJIV = IJ*IV;
  real_t IKIV = IK*IV;
  int TheCase = 10*(IJIV<0)+(IKIV<0);
  switch (TheCase) {
  case 11: {
    MV = IV;
    break;
  }
  case 10: {
    MV = OV - (OI + IK * (IK*IV));
    break;
  }
  case 1: {
    MV = OV - (OI + IJ * (IJ*IV));
    break;
  }
  case 0: {
    MV = OV - (OI + IJ * (IJ*IV) + IK * (IK*IV));
    break;
  }
  default: {
    fferr(2) << __FILE__ << ':' << __LINE__
	     << "Not implemented case: " << TheCase << '\n';
    std::exit(1);
  }
  }

  MV[0] *= xratio;
  MV[1] *= yratio;
  MV[2] *= zratio;

  delete [] v;

  return MV;
}

#endif // CUBE_HPP

