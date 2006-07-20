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

#include <FunctionExpressionRead.hpp>

#include <MeshExpression.hpp>
#include <StringExpression.hpp>

#include <ScalarFunctionBase.hpp>

#include <ScalarFunctionReaderBuilder.hpp>
#include <FileDescriptor.hpp>

#include <FEMFunctionBuilder.hpp>
#include <DiscretizationType.hpp>
#include <Mesh.hpp>

#include <fstream>

void FunctionExpressionRead::execute()
{
  __mesh->execute();
  __fileName->execute();

  const std::string& filename = __fileName->value();
  const Mesh& mesh = *__mesh->mesh();
  const FileDescriptor& fileDescriptor = *__fileDescriptor;

  ScalarFunctionReaderBuilder readerBuilder(filename, mesh, fileDescriptor);
  ReferenceCounting<ScalarFunctionReaderBase> reader
    = readerBuilder.getReader();

  __scalarFunction = reader->getFunction();

//   std::ifstream fin(filename.c_str());
//   if (not(fin)) {
//     throw ErrorHandler(__FILE__,__LINE__,
// 		       "error: cannot open file '"+filename+"'",
// 		       ErrorHandler::normal);
//   }

//   switch (__fileDescriptor->format()) {
//   case FileDescriptor::raw: {
//     const Mesh& M = (*(*__mesh).mesh());

//     const size_t numberOfVertices =  M.numberOfVertices();
    
//     Vector<real_t> v(numberOfVertices);

//     for (size_t i=0; i<numberOfVertices; ++i) {
//       fin >> v[i];
//     }
//     if (fin.bad()) {
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "Cannot read all datas in file '"+filename+"'",
// 			 ErrorHandler::normal);
//     }
//     FEMFunctionBuilder builder;
//     DiscretizationType d(DiscretizationType::LagrangianFEM1);
//     //    __femFunction = new FunctionExpressionFEM(__mesh, builder.build(d, M, v));
//     break;
//   }
//   case FileDescriptor::medit: {
//     size_t a, b, c, numberOfVertices;
//     fin >> a >> b >> numberOfVertices >> c;
//     const Mesh& M = (*(*__mesh).mesh());

//     if ((a!=3)or(b!=1)or(c!=2)) {
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "Unknown file descriptor while reading file '"+filename+"'",
// 			 ErrorHandler::normal);
//     }

//     if (numberOfVertices != M.numberOfVertices()) {
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "Number of vertices does not match mesh while reading '"
// 			 +filename+"'",
// 			 ErrorHandler::normal);
//     }

//     Vector<real_t> v(numberOfVertices);
//     for (size_t i=0; i<numberOfVertices; ++i) {
//       fin >> v[i];
//     }

//     if (fin.bad()) {
//       throw ErrorHandler(__FILE__,__LINE__,
// 			 "cannot read all datas in file '"+filename+"'",
// 			 ErrorHandler::normal);
//     }
//     FEMFunctionBuilder builder;
//     DiscretizationType d(DiscretizationType::LagrangianFEM1);
//     //    __femFunction = new FunctionExpressionFEM(__mesh, builder.build(d,M,v));
//     break;
//   }
//   default: {
//     throw ErrorHandler(__FILE__,__LINE__,
// 		       "unknown file type",
// 		       ErrorHandler::normal);
//   }
//   }
}

FunctionExpressionRead::
FunctionExpressionRead(ReferenceCounting<FileDescriptor> descriptor,
		       ReferenceCounting<StringExpression> fileName,
		       ReferenceCounting<MeshExpression> mesh)
  : FunctionExpression(FunctionExpression::read),
    __fileDescriptor(descriptor),
    __fileName(fileName),
    __mesh(mesh)
{
  ;
}

FunctionExpressionRead::
FunctionExpressionRead(const FunctionExpressionRead& f)
  : FunctionExpression(f),
    __fileDescriptor(f.__fileDescriptor),
    __fileName(f.__fileName),
    __mesh(f.__mesh)
{
  ;
}

FunctionExpressionRead::~FunctionExpressionRead()
{
  ;
}
