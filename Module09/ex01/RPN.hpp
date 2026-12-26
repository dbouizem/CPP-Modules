#ifndef RPN_HPP
#define RPN_HPP

#include <list>
#include <stack>
#include <string>

class RPN
{
private:
	typedef std::stack<int, std::list<int> > Stack;
	Stack _numbers;

	static bool isDigit(const std::string &token);
	static bool isOperator(const std::string &token);
	void applyOperator(char op);

public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int evaluate(const std::string &expression);
};

#endif
