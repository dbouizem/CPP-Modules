#include "Array.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

const int MAX_VAL = 750;

static bool expectOutOfRange(Array<int> &numbers, int index)
{
	std::cout << "numbers[" << index << "] -> ";
	try
	{
		numbers[index] = 0;
	}
	catch (const std::out_of_range &e)
	{
		std::cout << e.what() << " (expected)" << std::endl;
		return true;
	}
	std::cout << "Error: no exception was thrown." << std::endl;
	return false;
}

int main()
{
	Array<int> numbers(MAX_VAL);
	int mirror[MAX_VAL];

	std::srand(std::time(NULL));
	for (int i = 0; i < MAX_VAL; ++i)
	{
		mirror[i] = std::rand();
		numbers[i] = mirror[i];
	}
	std::cout << "Array size: " << numbers.size() << std::endl;

	std::cout << "\n--- Deep copy ---" << std::endl;
	{
		Array<int> copy(numbers);
		Array<int> assigned;
		assigned = numbers;

		if (copy.size() != MAX_VAL || assigned.size() != MAX_VAL)
		{
			std::cout << "Error: incorrect copy size." << std::endl;
			return 1;
		}
		for (int i = 0; i < MAX_VAL; ++i)
		{
			if (copy[i] != mirror[i] || assigned[i] != mirror[i])
			{
				std::cout << "Error: incorrect copy at index " << i << std::endl;
				return 1;
			}
		}

		// rand() produit des valeurs positives ou nulles.
		copy[0] = -1;
		assigned[0] = -2;
		std::cout << "Original: " << numbers[0] << std::endl;
		std::cout << "Copy constructor: " << copy[0] << std::endl;
		std::cout << "Assignment: " << assigned[0] << std::endl;
		if (copy[0] != -1 || assigned[0] != -2 || numbers[0] != mirror[0])
		{
			std::cout << "Error: arrays share their data." << std::endl;
			return 1;
		}
	}

	// Les deux copies sont détruites. L'original doit rester intact.
	for (int i = 0; i < MAX_VAL; ++i)
	{
		if (mirror[i] != numbers[i])
		{
			std::cout << "Error: original changed at index " << i << std::endl;
			return 1;
		}
	}
	std::cout << "All " << MAX_VAL << " original values are unchanged." << std::endl;

	std::cout << "\n--- Bounds ---" << std::endl;
	std::cout << "Valid indices: 0 to " << numbers.size() - 1 << std::endl;
	if (!expectOutOfRange(numbers, -2) || !expectOutOfRange(numbers, MAX_VAL))
		return 1;

	numbers[0] = 42;
	std::cout << "After exceptions: numbers[0] = " << numbers[0] << std::endl;
	return 0;
}
