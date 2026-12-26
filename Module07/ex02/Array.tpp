#include "Array.hpp"

template <typename T>
Array<T>::Array() : _data(0), _size(0)
{}

/*
new int[4];    // Valeurs indéterminées
new int[4]();  // Valeurs initialisées à zéro
*/
template <typename T>
Array<T>::Array(unsigned int n) : _data(n ? new T[n]() : 0), _size(n)
{}

template <typename T>
Array<T>::Array(const Array &other)
	: _data(other._size ? new T[other._size]() : 0),
	_size(other._size)
{
	try
	{
		for (unsigned int i = 0; i < _size; ++i)
			_data[i] = other._data[i];
	}
	catch (...)
	{
		delete[] _data;
		throw;
	}
}

template <typename T>
Array<T> &Array<T>::operator=(const Array &other)
{
	if (this != &other)
	{
		Array<T> tmp(other);

		T *oldData = _data;
		_data = tmp._data;
		tmp._data = oldData;

		unsigned int oldSize = _size;
		_size = tmp._size;
		tmp._size = oldSize;
	}
	return *this;
}

template <typename T>
Array<T>::~Array()
{
	delete[] _data;
}

template <typename T>
unsigned int Array<T>::size() const
{
	return _size;
}

template <typename T>
T &Array<T>::operator[](std::size_t index)
{
	if (index >= _size)
		throw std::out_of_range("Index out of bounds");
	return _data[index];
}

template <typename T>
const T &Array<T>::operator[](std::size_t index) const
{
	if (index >= _size)
		throw std::out_of_range("Index out of bounds");
	return _data[index];
}
