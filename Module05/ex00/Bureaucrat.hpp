#ifndef BUREAUCRAT_HPP
# define BUREAUCRAT_HPP

# include <ostream>
# include <string>
# include <exception>

class Bureaucrat
{
private:
	const std::string	_name;
	int					_grade;
//forme canonique
public:
	Bureaucrat();//constructure par defaut
	Bureaucrat(const std::string &name, int grade);//constructeure parametre
	Bureaucrat(const Bureaucrat &other);//constructure de copie
	Bureaucrat &operator=(const Bureaucrat &other);//operator d'affectation
	~Bureaucrat();//destructeur

	const std::string	&getName() const;
	int		getGrade() const;

	void	incrementGrade();
	void	decrementGrade();

/*
: public std::exception : nos exceptions héritent de la classe standard. On pourra donc les intercepter avec catch (const std::exception &e).
what() : retourne un message qui décrit l’erreur.
const char * : le type du message retourné, une chaîne de caractères.
const après what() : cette fonction ne modifie pas l’exception.
throw() : en C++98, indique que cette fonction ne doit lancer aucune exception.
virtual : permet d’appeler notre version de what() même en passant par une référence à std::exception.
*/

	class GradeTooHighException : public std::exception
	{
	public:
		virtual const char *what() const throw();
	};

	class GradeTooLowException : public std::exception
	{
	public:
		virtual const char *what() const throw();
	};
};

std::ostream &operator<<(std::ostream &out, const Bureaucrat &bureaucrat);

#endif
