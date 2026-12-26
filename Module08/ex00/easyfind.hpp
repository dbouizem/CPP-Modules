#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <stdexcept>

template <typename T>
typename T::iterator easyfind(T &numbers, int target)
{
	typename T::iterator it;

	it = std::find(numbers.begin(), numbers.end(), target);

	if (it == numbers.end())
		throw std::runtime_error("Value not found");

	return it;
}

#endif
