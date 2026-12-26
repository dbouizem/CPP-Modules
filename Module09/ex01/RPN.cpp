#include "RPN.hpp"
#include <stdexcept>
#include <climits>
#include <sstream>

RPN::RPN() : _numbers()
{}

RPN::RPN(const RPN &other) : _numbers(other._numbers)
{}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_numbers = other._numbers;
	return *this;
}
RPN::~RPN()
{}

bool RPN::isDigit(const std::string &token)
{
	return token.size() == 1
		&& token[0] >= '0'
		&& token[0] <= '9';
}

bool RPN::isOperator(const std::string &token)
{
	return token == "+" || token == "-"
		|| token == "*" || token == "/";
}

void RPN::applyOperator(char op)
{
	if (_numbers.size() < 2)
		throw std::runtime_error("Error");

	long right = _numbers.top();
	_numbers.pop();

	long left = _numbers.top();
	_numbers.pop();

	long result;

	if (op == '+')
		result = left + right;
	else if (op == '-')
		result = left - right;
	else if (op == '*')
		result = left * right;
	else if (op == '/' && right != 0)
		result = left / right;
	else
		throw std::runtime_error("Error");

	if (result < INT_MIN || result > INT_MAX)
		throw std::runtime_error("Error");

	_numbers.push(static_cast<int>(result));
}

int RPN::evaluate(const std::string &expression)
{
	_numbers = Stack();

	std::istringstream input(expression);
	std::string token;

	while (input >> token)
	{
		if (isDigit(token))
			_numbers.push(token[0] - '0');
		else if (isOperator(token))
			applyOperator(token[0]);
		else
			throw std::runtime_error("Error");
	}

	if (_numbers.size() != 1)
		throw std::runtime_error("Error");

	return _numbers.top();
}
