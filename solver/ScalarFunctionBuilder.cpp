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

#include <ScalarFunctionBuilder.hpp>

#include <ScalarFunctionCFunction.hpp>

#include <ScalarFunctionUnaryMinus.hpp>
#include <ScalarFunctionNot.hpp>

#include <ScalarFunctionSum.hpp>
#include <ScalarFunctionDifference.hpp>
#include <ScalarFunctionProduct.hpp>
#include <ScalarFunctionDivision.hpp>
#include <ScalarFunctionPower.hpp>

#include <ScalarFunctionMin.hpp>
#include <ScalarFunctionMax.hpp>

#include <ScalarFunctionGreaterThan.hpp>
#include <ScalarFunctionGreaterEqual.hpp>
#include <ScalarFunctionLowerThan.hpp>
#include <ScalarFunctionLowerEqual.hpp>

#include <ScalarFunctionNotEqual.hpp>
#include <ScalarFunctionEqual.hpp>

#include <ScalarFunctionAnd.hpp>
#include <ScalarFunctionOr.hpp>
#include <ScalarFunctionXor.hpp>

class ScalarFunctionBuilder::Simplifier
{
public:

  const ScalarFunctionBase*
  simplify(const BinaryOperation& binaryOperation,
	   const ScalarFunctionBase& f,
	   const ScalarFunctionBase& g) const
  {
    if (not(f.canBeSimplified() and g.canBeSimplified())) {
      return 0;
    }

    fferr(0) << __FILE__ << ':' << __LINE__ << ": Not implemented\n";
    std::exit(1);

    std::cout  << f << " and " << g << " can be simplified\n";

    return 0;
  }

  Simplifier()
  {
    ;
  }

  ~Simplifier()
  {
    ;
  }
};

void ScalarFunctionBuilder::
setFunction(ConstReferenceCounting<ScalarFunctionBase> f)
{
  assert(__builtFunction == 0);
  __builtFunction = f;
}

void ScalarFunctionBuilder::
setBinaryOperation(const BinaryOperation binaryOperation,
		   ConstReferenceCounting<ScalarFunctionBase> f)
{
  assert(__builtFunction != 0);

  Simplifier simplifier;

  const ScalarFunctionBase* simplifiedFunction
    = simplifier.simplify(binaryOperation,
			  *__builtFunction,
			  *f);
  if (simplifiedFunction) {
    __builtFunction = simplifiedFunction;
  } else {
    switch (binaryOperation.type()) {
    case BinaryOperation::sum: {
      __builtFunction = new ScalarFunctionSum(__builtFunction, f);
      break;
    }
    case BinaryOperation::difference: {
      __builtFunction = new ScalarFunctionDifference(__builtFunction, f);
      break;
    }
    case BinaryOperation::product: {
      __builtFunction = new ScalarFunctionProduct(__builtFunction, f);
      break;
    }
    case BinaryOperation::division: {
      __builtFunction = new ScalarFunctionDivision(__builtFunction, f);
      break;
    }
    case BinaryOperation::power: {
      __builtFunction = new ScalarFunctionPower(__builtFunction, f);
      break;
    }

    case BinaryOperation::min: {
      __builtFunction = new ScalarFunctionMin(__builtFunction, f);
      break;
    }
    case BinaryOperation::max: {
      __builtFunction = new ScalarFunctionMax(__builtFunction, f);
      break;
    }

      // Boolean operations
    case BinaryOperation::gt: {
      __builtFunction = new ScalarFunctionGreaterThan(__builtFunction, f);
      break;
    }
    case BinaryOperation::ge: {
      __builtFunction = new ScalarFunctionGreaterEqual(__builtFunction, f);
      break;
    }
    case BinaryOperation::lt: {
      __builtFunction = new ScalarFunctionLowerThan(__builtFunction, f);
      break;
    }
    case BinaryOperation::le: {
      __builtFunction = new ScalarFunctionLowerEqual(__builtFunction, f);
      break;
    }
    case BinaryOperation::eq: {
      __builtFunction = new ScalarFunctionEqual(__builtFunction, f);
      break;
    }
    case BinaryOperation::ne: {
      __builtFunction = new ScalarFunctionNotEqual(__builtFunction, f);
      break;
    }

    case BinaryOperation::and_: {
      __builtFunction = new ScalarFunctionAnd(__builtFunction, f);
      break;
    }
    case BinaryOperation::or_: {
      __builtFunction = new ScalarFunctionOr(__builtFunction, f);
      break;
    }
    case BinaryOperation::xor_: {
      __builtFunction = new ScalarFunctionXor(__builtFunction, f);
      break;
    }

    default: {
      throw ErrorHandler(__FILE__,__LINE__,
			 "Not implemented binary operation",
			 ErrorHandler::unexpected);
    }
    }
  }
}

void ScalarFunctionBuilder::
setUnaryMinus()
{
  assert(__builtFunction != 0);
  __builtFunction = new ScalarFunctionUnaryMinus(__builtFunction);
}

void ScalarFunctionBuilder::
setNot()
{
  assert(__builtFunction != 0);
  __builtFunction = new ScalarFunctionNot(__builtFunction);
}


void ScalarFunctionBuilder::
setCFunction(const std::string& cfunction)
{
  assert(__builtFunction != 0);
  __builtFunction = new ScalarFunctionCFunction(cfunction, __builtFunction);
}
