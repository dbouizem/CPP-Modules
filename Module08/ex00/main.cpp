#include "easyfind.hpp"
#include <deque>
#include <iostream>
#include <iterator>
#include <list>
#include <vector>

template <typename T>
void testEasyfind(const char *name, T &numbers, int target)
{
	std::cout << name << " - searching for " << target << " -> ";
	try
	{
		typename T::iterator it = easyfind(numbers, target);
		std::cout << "Found " << *it << " at index "
			<< std::distance(numbers.begin(), it) << std::endl;
	}
	catch (const std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}
}

int main(void)
{
	int values[] = {10, 20, 30, 40, 30, 50};
	std::vector<int> v(values, values + 6);
	std::list<int> l(values, values + 6);
	std::deque<int> d(values, values + 6);

	testEasyfind("Vector", v, 30);
	testEasyfind("List", l, 10);
	testEasyfind("Deque", d, 50);
	testEasyfind("Vector", v, 99);

	l.clear();
	testEasyfind("Empty list", l, 10);
	return 0;
}
