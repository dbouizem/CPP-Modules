#include "MutantStack.hpp"
#include <iostream>
#include <list>

void testMutantStack(void)
{
	MutantStack<int> mstack;

	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;

	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	mstack.push(0);

	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
}

void testList(void)
{
	std::list<int> numbers;

	numbers.push_back(5);
	numbers.push_back(17);
	std::cout << numbers.back() << std::endl;
	numbers.pop_back();
	std::cout << numbers.size() << std::endl;

	numbers.push_back(3);
	numbers.push_back(5);
	numbers.push_back(737);
	numbers.push_back(0);

	std::list<int>::iterator it = numbers.begin();
	std::list<int>::iterator ite = numbers.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
}

int main(void)
{
	std::cout << "=== MutantStack ===" << std::endl;
	testMutantStack();
	std::cout << "=== std::list ===" << std::endl;
	testList();
	return 0;
}
