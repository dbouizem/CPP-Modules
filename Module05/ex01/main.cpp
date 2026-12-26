#include "Form.hpp"
#include "Bureaucrat.hpp"
#include <iostream>

static void testInvalidGrades(int signGrade, int executeGrade)
{
	std::cout << "(" << signGrade << ", " << executeGrade << ") -> ";
	try
	{
		Form invalid("Invalid", signGrade, executeGrade);
		std::cout << "ERROR: invalid grades accepted!" << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}
}

static void testSignature(const std::string &name, int grade)
{
	const Bureaucrat signer(name, grade);
	Form contract("Contract", 50, 25);

	std::cout << "\n" << signer << std::endl;
	signer.signForm(contract);
	std::cout << contract << std::endl;
}

int main()
{
	const Form contract("Contract", 1, 150);
	const Form permit("Permit", 150, 1);

	std::cout << contract << std::endl;
	std::cout << permit << std::endl;

	std::cout << "\nExpected: grade too high" << std::endl;
	testInvalidGrades(0, 50);
	testInvalidGrades(50, 0);

	std::cout << "\nExpected: grade too low" << std::endl;
	testInvalidGrades(151, 50);
	testInvalidGrades(50, 151);

	std::cout << "\nSignature tests (required grade: 50)" << std::endl;
	testSignature("Bob", 30);	// Autorisée
	testSignature("Alice", 70);	// Refusée
	testSignature("Lola", 50);	// Autorisée à grade égal

	return 0;
}
