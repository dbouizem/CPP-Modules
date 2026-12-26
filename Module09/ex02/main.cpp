#include "PmergeMe.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <time.h>

static timespec now()
{
	timespec t;

	if (clock_gettime(CLOCK_MONOTONIC, &t) != 0)
		throw std::runtime_error("Error");
	return t;
}

static double elapsedUs(const timespec &start, const timespec &end)
{
	return (end.tv_sec - start.tv_sec) * 1000000.0
		+ (end.tv_nsec - start.tv_nsec) / 1000.0;
}

int main(int argc, char **argv)
{
	try
	{
		PmergeMe sorter;

		timespec start = now();
		sorter.sortVector(argc, argv);
		double vectorTime = elapsedUs(start, now());

		start = now();
		sorter.sortDeque(argc, argv);
		double dequeTime = elapsedUs(start, now());

		const std::vector<int> &v = sorter.getVector();
		const std::deque<int> &d = sorter.getDeque();
		if (v.size() != d.size() || !std::equal(v.begin(), v.end(), d.begin()))
			throw std::runtime_error("Error");

		std::cout << "Before:";
		for (int i = 1; i < argc; ++i)
			std::cout << " " << argv[i];
		std::cout << "\nAfter:";
		for (std::size_t i = 0; i < v.size(); ++i)
			std::cout << " " << v[i];
		std::cout << "\n";

		std::cout << std::fixed << std::setprecision(3);
		std::cout << "Time to process a range of " << v.size()
			<< " elements with std::vector : " << vectorTime << " us\n";
		std::cout << "Time to process a range of " << d.size()
			<< " elements with std::deque : " << dequeTime << " us\n";
	}
	catch (const std::exception &e)
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}
