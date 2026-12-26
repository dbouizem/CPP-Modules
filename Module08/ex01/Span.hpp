#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <algorithm>
#include <stdexcept>
#include <iterator>

class Span
{
private:
	unsigned int		_maxSize;
	std::vector<int>	_numbers;

public:
	Span();
	explicit Span(unsigned int maxSize);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void addNumber(int number);
	unsigned int shortestSpan() const;
	unsigned int longestSpan() const;

	template <typename T>
	void addRange(T first, T last)
	{
		std::size_t count = std::distance(first, last);

		if (count > _maxSize - _numbers.size())
			throw std::runtime_error("Not enough space in Span");

		_numbers.insert(_numbers.end(), first, last);
	}
};

#endif
