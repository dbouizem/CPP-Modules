#include "iter.hpp"
#include <iostream>
#include <string>

template <typename T>
void print(const T &value)
{
	std::cout << value << " ";
}

void increment(int &val)
{
	val++;
}

int main(void)
{
	int tab[] = {1, 2, 3, 4};
	const int numbers[] = {10, 20, 30};
	const std::string names[] = {"Bob", "Diana", "Koki"};

	std::cout << "Before: ";
	iter(tab, 4, print<int>);
	std::cout << std::endl;

	iter(tab, 4, increment);

	std::cout << "After: ";
	iter(tab, 4, print<int>);
	std::cout << std::endl;

	std::cout << "Const array: ";
	iter(numbers, 3, print<int>);
	std::cout << std::endl;

	std::cout << "Names: ";
	iter(names, 3, print<std::string>);
	std::cout << std::endl;

	return 0;
}
