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

#ifndef DEGREE_OF_FREEDOM_SET_HPP
#define DEGREE_OF_FREEDOM_SET_HPP

#include <Vector.hpp>

#include <ReferenceCounting.hpp>
#include <ErrorHandler.hpp>

#include <cassert>
#include <cstddef>
/*!
  \class DegreeOfFreedomSet

  This class defines degrees of freedom sets in the case where all the
  unknown share the same sets of vertices.

  \author Stéphane Del Pino
*/

class DegreeOfFreedomSet
{
public:
  typedef Vector<int> Correspondance;

private:
  ReferenceCounting<Correspondance> __correspondance;
  const size_t __numberOfVariables;
  const size_t __numberOfUsedVertices;

public:
  const size_t& numberOfUsedVertices() const
  {
    return __numberOfUsedVertices;
  }

  const size_t& numberOfVertices() const
  {
    return (*__correspondance).size();
  }

  const size_t& numberOfVariables() const
  {
    return __numberOfVariables;
  }

  size_t size() const
  {
    return __numberOfVariables * ((*__correspondance).size());
  }

  size_t operator()(const size_t& variableNumber,
		    const size_t& vertexNumber) const
  {
    assert((*__correspondance)[vertexNumber] != -1);
    return ((*__correspondance)[vertexNumber]*__numberOfVariables+variableNumber);
  }

  bool isDOFVertex(const size_t& vertexNumber) const
  {
    return ((*__correspondance)[vertexNumber] != -1);
  }

  DegreeOfFreedomSet(const size_t& numberOfVariables,
		     const size_t& numberOfUsedVertices,
		     ReferenceCounting<Correspondance> correspondance)
    : __correspondance(correspondance),
      __numberOfVariables(numberOfVariables),
      __numberOfUsedVertices(numberOfUsedVertices)
  {
    ;
  }

  ~DegreeOfFreedomSet()
  {
    ;
  }
};

////////////////////////////////////////////////////


#include <vector>
/*!
  \class DegreeOfFreedomDGMSet

  This class defines degrees of freedom sets in the case where the
  polynomial approx  can varie according to element and unknown.

  \author Jean_Baptiste Apoung K.
*/
class DegreeOfFreedomDGMSet
{

public:
  
typedef 
 struct collector{
   size_t __numberOfVariables;
   size_t __numberOfVertices;
   size_t __numberOfCells;

   collector(const size_t& NumberOfVar,
	     const size_t& NumberOfVer,
	     const size_t& NumberOfCe):
     __numberOfVariables(NumberOfVar),
     __numberOfVertices(NumberOfVer),
     __numberOfCells(NumberOfCe)
{
  __collector.resize(__numberOfVariables);
  for(size_t i=0;i<__numberOfVariables;i++){
    __collector[i].resize(__numberOfCells);

for(size_t k=0;k<__numberOfCells;k++)
  __collector[i][k]=4;
  }
}


   collector(const collector& co):
     __numberOfVariables(co.__numberOfVariables),
     __numberOfVertices(co.__numberOfVertices),
     __numberOfCells(co.__numberOfCells)
     {
 __collector.resize(__numberOfVariables);
  for(size_t i=0;i<__numberOfVariables;i++){
    __collector[i].resize(__numberOfCells);

for(size_t k=0;k<__numberOfCells;k++)
  __collector[i][k]=co(i,k);
  }

}

   collector& operator =(const collector& co){
     if(this!=&co){
       __numberOfVariables=co.__numberOfVariables;
       __numberOfVertices=co.__numberOfVertices;
       __numberOfCells=co.__numberOfCells;

 __collector.resize(__numberOfVariables);
  for(size_t i=0;i<__numberOfVariables;i++){
    __collector[i].resize(__numberOfCells);

for(size_t k=0;k<__numberOfCells;k++)
  __collector[i][k]=co(i,k);
  }

}
     return *this;


} 



   size_t operator()(const size_t& variableNumber,
		      const size_t& cellNumber)const{
     return __collector.at(variableNumber).at(cellNumber);
}

  size_t& operator()(const size_t& variableNumber,
		      const size_t& cellNumber){
     return __collector[variableNumber][cellNumber];
}


 void setUniform(const size_t& numberOfDFinEachElement=4){
     for(size_t i=0;i<__numberOfVariables;i++)
for(size_t k=0;k<__numberOfCells;k++)
  __collector[i][k]=numberOfDFinEachElement;


}

size_t size()const{
 size_t result=0;
    for(size_t k=0;k<__numberOfVariables;k++)
    for(size_t l=0;l<__numberOfCells;l++)
    result += this->operator()(k,l);
    return result;
   }

   std::vector< std::vector<size_t> > __collector;

}Correspondance;

  /**
   *One can view Correspondance this way:
   * Correspondace[k] (0<= k<__numberOfVariables)
   *  is a vector of size
   * the total number of elements in the mesh
   * with each entry (Correspondance[k][i])
   * consisting in the number of degree of freedom
   * of the k-ieth component in in i-eth element
   */
private:
  /* 
  I dont want to modify de degree of freedom set.
  */
const Correspondance&  __correspondance;
public:

  const size_t& numberOfVariables() const
  {
    return __correspondance.__numberOfVariables;
  }

  const size_t& numberOfVertices() const
  {
    return __correspondance.__numberOfVertices;
  }

 const size_t& numberOfCells() const
  {
    return __correspondance.__numberOfCells;
  }


  size_t size() const
  {
      return __correspondance.size();
  }




  size_t numberOfDF(const size_t& variableNumber,
		    const size_t& elementNumber)const{
    return __correspondance(variableNumber,elementNumber);
}




  size_t operator()(const size_t& variableNumber,
		    const size_t& vertexNumber,
		    const size_t& elementNumber) const
  {
    size_t result=vertexNumber;
    for(size_t i=0;i<elementNumber ;i++){
      for(size_t j=0;j<=variableNumber;j++)
	result +=__correspondance(j,i);
    }
      
   for(size_t j=0;j<variableNumber;j++)
	result +=__correspondance(j,elementNumber);
   

  return result;
  
}



DegreeOfFreedomDGMSet(const Correspondance& correspondance)
    : __correspondance(correspondance)
  {
    ;
  }


  ~DegreeOfFreedomDGMSet()
  {
    ;
  }
private:

  DegreeOfFreedomDGMSet(const DegreeOfFreedomDGMSet&);
  DegreeOfFreedomDGMSet& operator=(const DegreeOfFreedomDGMSet&);
};




#endif // DEGREE_OF_FREEDOM_SET_HPP

