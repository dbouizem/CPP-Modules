#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "Intern.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

static void testForm(const Intern &intern, const std::string &name,
					const std::string &target)
{
	const Bureaucrat bob("Bob", 1);

	std::cout << "\n=== " << name << " (" << target << ") ===" << std::endl;
	AForm *form = intern.makeForm(name, target);
	if (!form)
		return;

	std::cout << *form << std::endl;
	bob.signForm(*form);
	bob.executeForm(*form);
	delete form;
}

int main()
{
	std::srand(std::time(NULL));
	const Intern intern;

	testForm(intern, "shrubbery creation", "garden");
	testForm(intern, "robotomy request", "Bender");
	testForm(intern, "presidential pardon", "Arthur");
	testForm(intern, "unknown form", "Bender");
	return 0;
}
