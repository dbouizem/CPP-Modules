#include "whatever.hpp"
#include <iostream>
#include <string>

int main()
{
	int a = 2;
	int b = 3;

	::swap(a, b);
	std::cout << "a = " << a << ", b = " << b << std::endl;
	std::cout << "min(a, b) = " << ::min(a, b) << std::endl;
	std::cout << "max(a, b) = " << ::max(a, b) << std::endl;

	std::string c = "Koki1";
	std::string d = "Koki2";

	::swap(c, d);
	std::cout << "c = " << c << ", d = " << d << std::endl;
	std::cout << "min(c, d) = " << ::min(c, d) << std::endl;
	std::cout << "max(c, d) = " << ::max(c, d) << std::endl;

	// À égalité, les deux fonctions doivent renvoyer le deuxième objet.
	a = b;
	const int &minimum = ::min(a, b);
	const int &maximum = ::max(a, b);
	if (&minimum != &b || &maximum != &b)
	{
		std::cout << "Error: expected the second argument for equal values." << std::endl;
		return 1;
	}
	return 0;
}
