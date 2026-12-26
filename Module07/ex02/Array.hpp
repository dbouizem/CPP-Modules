#ifndef ARRAY_HPP
# define ARRAY_HPP

#include <cstddef>
#include <stdexcept>

template <typename T>
class Array
{
private:
	T				*_data;
	unsigned int	_size;
public:
	Array();
	Array(unsigned int n);
	Array(const Array &other);
	Array &operator=(const Array &other);
	~Array();

	unsigned int size() const;
	T &operator[](std::size_t index);
	const T &operator[](std::size_t index) const;
};

#include "Array.tpp"

#endif
