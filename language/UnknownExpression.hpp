#ifndef UNKNOWN_EXPRESSION_HPP
#define UNKNOWN_EXPRESSION_HPP

#include <Expression.hpp>
#include <DiscretizationType.hpp>

#include <FunctionExpressionConstant.hpp>
#include <VariableList.hpp>
extern VariableList variableList;


class UnknownExpression
  : public Expression
{
public:
  enum Type {
    declaration,
    existingFunction
  };

private:
  virtual void __preExecute() = 0;

  std::ostream& put(std::ostream& os) const
  {
    os << __name << ':' << DiscretizationType::name(__discretizationType);
    return os;
  }

protected:
  const Type __type;

  const std::string __name;
  const DiscretizationType::Type __discretizationType;

public:
  const std::string& name() const
  {
    return __name;
  }

  const DiscretizationType::Type& discretizationType() const
  {
    return __discretizationType;
  }

  void execute()
  {
    this->__preExecute();
  }

  UnknownExpression(const Type& type,
		    const std::string& name,
		    const DiscretizationType::Type& discretization)
    : Expression(Expression::unknown),
      __type(type),
      __name(name),
      __discretizationType(discretization)
  {
    ;
  }

  virtual ~UnknownExpression()
  {
    ;
  }
};


class UnknownExpressionDeclaration
  : public UnknownExpression
{
private:

  void __preExecute()
  {
    ReferenceCounting<RealExpression> value
      = new RealExpressionValue(0);
    ReferenceCounting<FunctionExpression> function
      = new FunctionExpressionConstant(value);

    function->execute();

    ReferenceCounting<Variable> variable
      = new FunctionVariable(__name, function);

    variableList.add(variable);
  }

public:
  UnknownExpressionDeclaration(const std::string& name,
			       const DiscretizationType::Type& type
			       = DiscretizationType::LagrangianFEM1)
    : UnknownExpression(UnknownExpression::declaration, name, type)
  {
    ;
  }

  ~UnknownExpressionDeclaration()
  {
    ;
  }
};

class UnknownExpressionFunction
  : public UnknownExpression
{
private:
  void __preExecute()
  {
    ;
  }

public:
  UnknownExpressionFunction(const std::string& name,
			    const DiscretizationType::Type& type
			    = DiscretizationType::LagrangianFEM1)
    : UnknownExpression(UnknownExpression::declaration, name, type)
  {
    ;
  }

  ~UnknownExpressionFunction()
  {
    ;
  }
};

#endif // UNKNOWN_EXPRESSION_HPP
