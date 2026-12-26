#include "Bureaucrat.hpp"
#include <cassert>
#include <iostream>

static void testConstructionAndCopy()
{
	std::cout << "\n=== 1. Construction, getters and copy ===" << std::endl;
	Bureaucrat defaultBureaucrat;
	const Bureaucrat bob("Bob", 42);
	Bureaucrat copy(bob);
	Bureaucrat alice("Alice", 100);

	alice = bob;
	std::cout << defaultBureaucrat << std::endl;
	std::cout << bob << std::endl;
	std::cout << "Copy: " << copy << std::endl;
	std::cout << "After assignment: " << alice << std::endl;

	assert(defaultBureaucrat.getName() == "Default");
	assert(defaultBureaucrat.getGrade() == 150);
	assert(bob.getName() == "Bob" && bob.getGrade() == 42);
	assert(copy.getName() == "Bob" && copy.getGrade() == 42);
	// Le nom d'Alice reste constant, seul son grade est copie.
	assert(alice.getName() == "Alice" && alice.getGrade() == 42);
}

static void testInvalidGrade(int grade)
{
	std::cout << "\n=== 2. Invalid construction: grade " << grade
		<< " ===" << std::endl;
	bool caught = false;
	try
	{
		Bureaucrat invalid("Invalid", grade);
	}
	catch (const std::exception &e)
	{
		caught = true;
		std::cout << "Error: " << e.what() << std::endl;
	}
	assert(caught);
}

static void testPromotion()
{
	std::cout << "\n=== 3. Promotion: 2 -> 1 -> exception ===" << std::endl;
	Bureaucrat bob("Bob", 2);
	bool caught = false;

	std::cout << "Before: " << bob << std::endl;
	try
	{
		bob.incrementGrade();
		std::cout << "After promotion: " << bob << std::endl;
		bob.incrementGrade(); // Impossible de passer au-dessus du grade 1.
	}
	catch (const std::exception &e)
	{
		caught = true;
		std::cout << "Error: " << e.what() << std::endl;
	}
	std::cout << "After error: " << bob << std::endl;
	assert(caught && bob.getGrade() == 1);
}

static void testDemotion()
{
	std::cout << "\n=== 4. Demotion: 149 -> 150 -> exception ===" << std::endl;
	Bureaucrat alice("Alice", 149);
	bool caught = false;

	std::cout << "Before: " << alice << std::endl;
	try
	{
		alice.decrementGrade();
		std::cout << "After demotion: " << alice << std::endl;
		alice.decrementGrade(); // Impossible de depasser le grade 150.
	}
	catch (const std::exception &e)
	{
		caught = true;
		std::cout << "Error: " << e.what() << std::endl;
	}
	std::cout << "After error: " << alice << std::endl;
	assert(caught && alice.getGrade() == 150);
}

int main()
{
	testConstructionAndCopy();
	testInvalidGrade(0);
	testInvalidGrade(151);
	testPromotion();
	testDemotion();
	std::cout << "\nAll tests passed!" << std::endl;
	return 0;
}
