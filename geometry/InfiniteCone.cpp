#include <InfiniteCone.hpp>
#include <Cone.hpp>

const  InfiniteCone&
InfiniteCone::operator=(const InfiniteCone& i)
{
  __center1 = i.__center1;
  __center2 = i.__center2;
  __axisVector = i.__axisVector;
  __height = i.__height;
  __radius1 = i.__radius1;
  __radius2 = i.__radius2;

  this->setTransformationsList(i.transformationsList());
  return *this;
}

InfiniteCone::
InfiniteCone(const Cone& c)
  : Shape(Shape::infiniteCone),
    __center1(c.__center1),
    __center2(c.__center2),
    __axisVector(c.__axisVector),
    __height(c.__height),
    __radius1(c.__radius1),
    __radius2(c.__radius2)
{
  this->setTransformationsList(c.transformationsList());
}

InfiniteCone::
InfiniteCone(const InfiniteCone& c)
  : Shape(c),
    __center1(c.__center1),
    __center2(c.__center2),
    __axisVector(c.__axisVector),
    __height(c.__height),
    __radius1(c.__radius1),
    __radius2(c.__radius2)
{
  ;
}
