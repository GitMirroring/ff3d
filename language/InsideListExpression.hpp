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

#ifndef INSIDELISTEXPRESSION_HPP
#define INSIDELISTEXPRESSION_HPP

/**
 * @file   InsideListExpression.hpp
 * @author Stephane Del Pino & Cecile Dobrzynski
 * @date   Fri Nov 15 15:21:58 2002
 * 
 * @brief  nodes and leaves of the domain tree
 * 
 * 
 */

#include <Expression.hpp>
#include <InsideExpression.hpp>

class Object;
class Scene;

class InsideListExpression
  : public Expression
{
public:
  enum NodeType {
    NodeAnd,
    NodeOr,
    NodeNot,
    NodeLeaf
  };

private:
  const NodeType __type;	/**< node type */

public:
  /** 
   * Evaluates the domain shape
   * 
   * 
   * @return a shape.
   */  
  virtual ReferenceCounting<Object> objects(const Scene& S) = 0;

  /** 
   * node constructor
   * 
   * @param type
   * 
   */
  InsideListExpression(const InsideListExpression::NodeType type)
    : Expression(Expression::insideListExpression),
      __type(type)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param ie 
   * 
   */
  InsideListExpression(const InsideListExpression& ie)
    : Expression(ie),
      __type(ie.__type)
  {
    ;
  }

  /** 
   * Destructor
   * 
   * 
   */
  virtual ~InsideListExpression()
  {
    ;
  }
};


class InsideListExpressionAnd
  : public InsideListExpression
{
private:

  ReferenceCounting<InsideListExpression> __node1;

  ReferenceCounting<InsideListExpression> __node2;

  /** 
   * Overloading of Expression::put()
   * 
   * @param os 
   * 
   */
  std::ostream& put(std::ostream& os) const
  {
    os << '(' << *__node1 << " and " << *__node2 << ')';
    return os;
  }

public:

  ReferenceCounting<Object> objects(const Scene& S);

  /** 
   * Overloading of Expression::execute()
   * 
   */
  void execute()
  {
    (*__node1).execute();
    (*__node2).execute();
  }

  /** 
   * Constructor
   * 
   * @param node1 
   * @param node2 
   * 
   */
  InsideListExpressionAnd(ReferenceCounting<InsideListExpression> node1,
			  ReferenceCounting<InsideListExpression> node2)
    : InsideListExpression(InsideListExpression::NodeAnd),
      __node1(node1),
      __node2(node2)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param I 
   * 
   */
  InsideListExpressionAnd(const InsideListExpressionAnd& I)
    : InsideListExpression(I),
      __node1(I.__node1),
      __node2(I.__node2)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~InsideListExpressionAnd()
  {
    ;
  }
};


class InsideListExpressionOr
  : public InsideListExpression
{
private:

  ReferenceCounting<InsideListExpression> __node1;

  ReferenceCounting<InsideListExpression> __node2;

  /** 
   * Overloading of Expression::put()
   * 
   * @param os 
   * 
   */
  std::ostream& put(std::ostream& os) const
  {
    os << '(' << *__node1 << " or " << *__node2 << ')';
    return os;
  }

public:
  ReferenceCounting<Object> objects(const Scene& S);

  /** 
   * Overloading of Expression::execute()
   * 
   */
  void execute()
  {
    (*__node1).execute();
    (*__node2).execute();
  }

  /** 
   * Constructor
   * 
   * @param node1 
   * @param node2 
   * 
   */
  InsideListExpressionOr(ReferenceCounting<InsideListExpression> node1,
			  ReferenceCounting<InsideListExpression> node2)
    : InsideListExpression(InsideListExpression::NodeOr),
      __node1(node1),
      __node2(node2)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param I 
   * 
   */
  InsideListExpressionOr(const InsideListExpressionOr& I)
    : InsideListExpression(I),
      __node1(I.__node1),
      __node2(I.__node2)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~InsideListExpressionOr()
  {
    ;
  }
};



class InsideListExpressionNot
  : public InsideListExpression
{
private:

  ReferenceCounting<InsideListExpression> __node;

  /** 
   * Overloading of Expression::put()
   * 
   * @param os 
   * 
   */
  std::ostream& put(std::ostream& os) const
  {
    os << '!' << *__node;
    return os;
  }

public:

  ReferenceCounting<Object> objects(const Scene& S);

  /** 
   * Overloading of Expression::execute()
   * 
   */
  void execute()
  {
    (*__node).execute();
  }

  /** 
   * Constructor
   * 
   * @param node
   * 
   */
  InsideListExpressionNot(ReferenceCounting<InsideListExpression> node)
    : InsideListExpression(InsideListExpression::NodeNot),
      __node(node)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param I 
   * 
   */
  InsideListExpressionNot(const InsideListExpressionNot& I)
    : InsideListExpression(I),
      __node(I.__node)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~InsideListExpressionNot()
  {
    ;
  }
};


class InsideListExpressionLeaf
  : public InsideListExpression
{
private:

  ReferenceCounting<InsideExpression> __leaf;

  /** 
   * Overloading of Expression::put()
   * 
   * @param os 
   * 
   */
  std::ostream& put(std::ostream& os) const
  {
    os << *__leaf;
    return os;
  }

public:
  ReferenceCounting<Object> objects(const Scene& S);

  /** 
   * Overloading of Expression::execute()
   * 
   */
  void execute()
  {
    (*__leaf).execute();
  }

  /** 
   * Constructor
   * 
   * @param leaf
   * 
   */
  InsideListExpressionLeaf(ReferenceCounting<InsideExpression> leaf)
    : InsideListExpression(InsideListExpression::NodeLeaf),
      __leaf(leaf)
  {
    ;
  }

  /** 
   * Copy constructor
   * 
   * @param I 
   * 
   */
  InsideListExpressionLeaf(const InsideListExpressionLeaf& I)
    : InsideListExpression(I),
      __leaf(I.__leaf)
  {
    ;
  }

  /** 
   * Destructor
   * 
   */
  ~InsideListExpressionLeaf()
  {
    ;
  }
};


#endif // INSIDELISTEXPRESSION_HPP
