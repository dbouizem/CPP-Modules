#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <stdexcept>

/*
- <fstream> permet de manipuler des fichiers.
- <stdexcept> fournit notamment l'exception std::runtime_error.
*/

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreationForm", 145, 137),
		_target("home")
{}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("ShrubberyCreationForm", 145, 137),
		_target(target)
{}

ShrubberyCreationForm::ShrubberyCreationForm(
	const ShrubberyCreationForm &other)
	: AForm(other), _target(other._target)
{}

ShrubberyCreationForm &ShrubberyCreationForm::operator=(
	const ShrubberyCreationForm &other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{}

void ShrubberyCreationForm::performAction() const
{
	const std::string filename = _target + "_shrubbery";
	std::ofstream file(filename.c_str());

	if (!file)
		throw std::runtime_error("Cannot open " + filename);
	file << "   *       *\n"
		<< "  ***     ***\n"
		<< " *****   *****\n"
		<< "******* *******\n"
		<< "   |       |\n";
	file.close();
	if (!file)
		throw std::runtime_error("Cannot write to " + filename);
}
