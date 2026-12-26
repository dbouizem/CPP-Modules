#include "RobotomyRequestForm.hpp"
#include <cstdlib>
#include <iostream>

RobotomyRequestForm::RobotomyRequestForm()
	: AForm("RobotomyRequestForm", 72, 45),
	_target("Default")
{}

RobotomyRequestForm::RobotomyRequestForm(const std::string &target)
	: AForm("RobotomyRequestForm", 72, 45),
	_target(target)
{}

RobotomyRequestForm::RobotomyRequestForm(
	const RobotomyRequestForm &other)
	: AForm(other), _target(other._target)
{}

RobotomyRequestForm &RobotomyRequestForm::operator=(
	const RobotomyRequestForm &other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

RobotomyRequestForm::~RobotomyRequestForm()
{}

void RobotomyRequestForm::performAction() const
{
	std::cout << "Brrrrrr... Drrrrrr..." << std::endl;

	if (std::rand() % 2 == 1)
		std::cout << _target
				<< " has been robotomized successfully."
				<< std::endl;
	else
		std::cout << "Robotomy failed for "
				<< _target << "." << std::endl;
}
