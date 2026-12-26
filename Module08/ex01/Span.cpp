#include "Span.hpp"

Span::Span() : _maxSize(0), _numbers()
{}

Span::Span(unsigned int maxSize) : _maxSize(maxSize), _numbers()
{}

Span::Span(const Span &other)
	: _maxSize(other._maxSize), _numbers(other._numbers)
{}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		_numbers = other._numbers;
		_maxSize = other._maxSize;
	}
	return *this;
}

Span::~Span()
{}

void Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
		throw std::runtime_error("Span is full");

	_numbers.push_back(number);
}

unsigned int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers");

	int minValue = *std::min_element(_numbers.begin(), _numbers.end());
	int maxValue = *std::max_element(_numbers.begin(), _numbers.end());

	return static_cast<unsigned int>(maxValue)
		- static_cast<unsigned int>(minValue);
}

unsigned int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw std::runtime_error("Not enough numbers");

	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	unsigned int shortest = static_cast<unsigned int>(sorted[1])
						- static_cast<unsigned int>(sorted[0]);

	for (std::size_t i = 2; i < sorted.size(); ++i)
	{
		unsigned int gap = static_cast<unsigned int>(sorted[i])
						- static_cast<unsigned int>(sorted[i - 1]);

		if (gap < shortest)
			shortest = gap;
	}
	return shortest;
}
