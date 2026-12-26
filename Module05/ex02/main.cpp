#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

static void testShrubbery()
{
	ShrubberyCreationForm tree("garden");
	const Bureaucrat alice("Alice", 1);
	const Bureaucrat bob("Bob", 145);
	const Bureaucrat lola("Lola", 137);
	const Bureaucrat sam("Sam", 10);

	std::cout << tree << std::endl;
	alice.executeForm(tree);	// 1. Formulaire non signé.

	bob.signForm(tree);
	std::cout << tree << std::endl;
	bob.executeForm(tree);		// 2. Peut signer, mais pas exécuter.
	lola.executeForm(tree);		// 3. Crée garden_shrubbery au grade requis.
	sam.executeForm(tree);		// 4. Réécrit le fichier avec un meilleur grade.
}

static void testRobotomy()
{
	RobotomyRequestForm robot("Bender");
	const Bureaucrat bob("Bob", 72);
	const Bureaucrat sam("Sam", 46);
	const Bureaucrat lola("Lola", 45);

	std::cout << robot << std::endl;
	lola.executeForm(robot);	// Formulaire non signé.
	bob.signForm(robot);		// Grade exact pour signer.
	sam.executeForm(robot);		// Un grade trop bas pour exécuter.

	for (int i = 1; i <= 10; ++i)
	{
		std::cout << "Attempt " << i << " - ";
		lola.executeForm(robot);
	}
}

static void testPresidentialPardon()
{
	PresidentialPardonForm pardon("Bender");
	const Bureaucrat bob("Bob", 25);
	const Bureaucrat sam("Sam", 6);
	const Bureaucrat lola("Lola", 5);

	std::cout << pardon << std::endl;
	lola.executeForm(pardon);	// Refus : le formulaire n'est pas signé.
	bob.signForm(pardon);		// Grade exact pour signer.
	std::cout << pardon << std::endl;
	sam.executeForm(pardon);	// Refus : 6 > 5.
	lola.executeForm(pardon);	// Grade exact pour exécuter.
}

int main()
{
	std::srand(std::time(NULL));
	std::cout << "=== Shrubbery ===" << std::endl;
	testShrubbery();
	std::cout << "\n=== Robotomy ===" << std::endl;
	testRobotomy();
	std::cout << "\n=== Presidential pardon ===" << std::endl;
	testPresidentialPardon();
	return 0;
}
