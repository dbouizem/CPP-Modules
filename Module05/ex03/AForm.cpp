#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm()
	: _name("Default"), _isSigned(false), _gradeToSign(150), _gradeToExecute(150)
{}

AForm::AForm(const std::string &name,
		const int gradeToSign,
		const int gradeToExecute)
	:	_name(name),
		_isSigned(false),
		_gradeToSign(gradeToSign),
		_gradeToExecute(gradeToExecute)
{
	if (gradeToSign < 1 || gradeToExecute < 1)
		throw GradeTooHighException();
	if (gradeToSign > 150 || gradeToExecute > 150)
		throw GradeTooLowException();
}

AForm::AForm(const AForm &other)
	:	_name(other._name),
		_isSigned(other._isSigned),
		_gradeToSign(other._gradeToSign),
		_gradeToExecute(other._gradeToExecute)
{}

AForm &AForm::operator=(const AForm &other)
{
	if (this != &other)
		_isSigned = other._isSigned;
	return *this;
}

AForm::~AForm()
{}

const std::string &AForm::getName() const
{
	return _name;
}

bool AForm::getIsSigned() const
{
	return _isSigned;
}

int AForm::getGradeToSign() const
{
	return _gradeToSign;
}

int AForm::getGradeToExecute() const
{
	return _gradeToExecute;
}

//AForm::beSigned() : vérifier si le bureaucrate a le droit de signer.
void AForm::beSigned(const Bureaucrat &bureaucrat)
{
	if (bureaucrat.getGrade() > _gradeToSign)
		throw GradeTooLowException();
	_isSigned = true;
}

void AForm::execute(const Bureaucrat &executor) const
{
	if (!_isSigned)
		throw NotSignedException();
	if (executor.getGrade() > _gradeToExecute)
		throw GradeTooLowException();
//Pourquoi appeler performAction() alors qu'elle n'a pas encore d'implémentation ?
//C'est le polymorphisme du Module04. Chaque classe enfant fournira sa propre version de cette méthode
	performAction();
}

const char *AForm::GradeTooHighException::what() const throw()
{
	return "Form grade too high: minimum grade is 1.";
}

const char *AForm::GradeTooLowException::what() const throw()
{
	return "Form grade too low: maximum grade is 150.";
}

const char *AForm::NotSignedException::what() const throw()
{
	return "Form is not signed.";
}


std::ostream &operator<<(std::ostream &out, const AForm &form)
{
	out << "Form: " << form.getName()
		<< ", signed: " << (form.getIsSigned() ? "yes" : "no")
		<< ", sign grade: " << form.getGradeToSign()
		<< ", execute grade: " << form.getGradeToExecute();
	return out;
}
