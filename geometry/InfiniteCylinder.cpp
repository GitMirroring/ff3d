#include <InfiniteCylinder.hpp>
#include <Cylinder.hpp>

InfiniteCylinder::
InfiniteCylinder(const Cylinder& c)
  : Shape(InfiniteCylinder::infiniteCylinder),
    __center(c.__center),
    __unaryVector(c.__unaryVector),
    __radius2(c.__radius2)
{
  this->setTransformationsList(c.transformationsList());
}

InfiniteCylinder::
InfiniteCylinder(const InfiniteCylinder& c)
  : Shape(c),
    __center(c.__center),
    __unaryVector(c.__unaryVector),
    __radius2(c.__radius2)
{
  ;
}

