#include "Span.hpp"
#include <iostream>
#include <vector>

void printSpans(const Span &sp)
{
	try
	{
		std::cout << sp.shortestSpan() << std::endl;
	}
	catch (const std::runtime_error &e)
	{
		std::cout << "shortestSpan: " << e.what() << std::endl;
	}
	try
	{
		std::cout << sp.longestSpan() << std::endl;
	}
	catch (const std::runtime_error &e)
	{
		std::cout << "longestSpan: " << e.what() << std::endl;
	}
}

int main(void)
{
	Span sp(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	printSpans(sp);

	try
	{
		sp.addNumber(42);
	}
	catch (const std::runtime_error &e)
	{
		std::cout << e.what() << std::endl;
	}

	Span small(1);
	std::cout << "Empty span" << std::endl;
	printSpans(small);
	small.addNumber(6);
	std::cout << "One number" << std::endl;
	printSpans(small);

	Span large(10000);
	std::vector<int> numbers;
	for (int i = 0; i < 10000; ++i)
		numbers.push_back(i);
	large.addRange(numbers.begin(), numbers.end());
	std::cout << "10000 numbers" << std::endl;
	printSpans(large);
	return 0;
}
