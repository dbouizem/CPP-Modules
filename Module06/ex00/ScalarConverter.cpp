#include "ScalarConverter.hpp"
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <cfloat>
#include <sstream>

enum Type
{
	CHAR,
	INT,
	FLOAT,
	DOUBLE,
	INVALID
};

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter()
{}

static bool handleSpecial(const std::string &str)
{
	std::string special;

	if (str == "nan" || str == "nanf")
		special = "nan";
	else if (str == "+inf" || str == "+inff")
		special = "+inf";
	else if (str == "-inf" || str == "-inff")
		special = "-inf";
	else
		return false;

	std::cout << "char: impossible\n";
	std::cout << "int: impossible\n";
	std::cout << "float: " << special << "f\n";
	std::cout << "double: " << special << "\n";
	return true;
}

static Type detectType(const std::string &str)
{
	if (str.empty())
		return INVALID;

	unsigned char first = str[0];
	if (str.size() == 1 && std::isprint(first) && !std::isdigit(first))
		return CHAR;

	std::size_t i = 0;
	if (str[i] == '+' || str[i] == '-')
		++i;

	bool hasDigit = false;
	bool hasDot = false;

	for (; i < str.size(); ++i)
	{
		if (str[i] >= '0' && str[i] <= '9')
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else if (str[i] == 'f' && i == str.size() - 1 && hasDot && hasDigit)
			return FLOAT;
		else
			return INVALID;
	}

	if (!hasDigit)
		return INVALID;
	if (hasDot)
		return DOUBLE;
	return INT;
}

static void printImpossible()
{
	std::cout << "char: impossible\nint: impossible\n"
		"float: impossible\ndouble: impossible\n";
}

// Les bornes tiennent compte de la troncature vers zéro avant le cast.
static void printChar(double value)
{
	if (value <= CHAR_MIN - 1.0 || value >= CHAR_MAX + 1.0)
	{
		std::cout << "char: impossible\n";
		return;
	}
	char c = static_cast<char>(value);
	if (std::isprint(static_cast<unsigned char>(c)))
		std::cout << "char: '" << c << "'\n";
	else
		std::cout << "char: Non displayable\n";
}

static void printInt(double value)
{
	if (value <= INT_MIN - 1.0 || value >= INT_MAX + 1.0)
		std::cout << "int: impossible\n";
	else
		std::cout << "int: " << static_cast<int>(value) << "\n";
}

static std::string formatNumber(double value, bool fromFloat)
{
	std::ostringstream output;
	if (std::floor(value) == value)
	{
		output << std::fixed << std::setprecision(1) << value;
		return output.str();
	}

	// Garder assez de chiffres pour retrouver la valeur à la relecture.
	const int maxPrecision = fromFloat ? 9 : 17;
	for (int precision = fromFloat ? FLT_DIG : DBL_DIG; ; ++precision)
	{
		output.str("");
		output << std::setprecision(precision) << value;
		const std::string number = output.str();
		double parsed = fromFloat ? ::strtof(number.c_str(), NULL)
			: std::strtod(number.c_str(), NULL);
		if (parsed == value || precision >= maxPrecision)
			return number;
	}
}

static void convertChar(const std::string &str)
{
	char c = str[0];
	std::cout << "char: '" << c << "'\n";
	std::cout << "int: " << static_cast<int>(c) << "\n";
	std::cout << "float: " << formatNumber(static_cast<float>(c), true) << "f\n";
	std::cout << "double: " << formatNumber(static_cast<double>(c), false) << "\n";
}

static void convertInt(const std::string &str)
{
	errno = 0;
	long value = std::strtol(str.c_str(), NULL, 10);
	if (errno == ERANGE || value < INT_MIN || value > INT_MAX)
		return printImpossible();

	int i = static_cast<int>(value);
	printChar(i);
	std::cout << "int: " << i << "\n";
	std::cout << "float: " << formatNumber(static_cast<float>(i), true) << "f\n";
	std::cout << "double: " << formatNumber(static_cast<double>(i), false) << "\n";
}

static void convertFloat(const std::string &str)
{
	errno = 0;
	float value = ::strtof(str.c_str(), NULL);
	if (errno == ERANGE && (value > FLT_MAX || value < -FLT_MAX))
		return printImpossible();

	printChar(value);
	printInt(value);
	std::cout << "float: " << formatNumber(value, true) << "f\n";
	std::cout << "double: " << formatNumber(static_cast<double>(value), true) << "\n";
}

static void convertDouble(const std::string &str)
{
	errno = 0;
	double value = std::strtod(str.c_str(), NULL);
	if (errno == ERANGE && (value > DBL_MAX || value < -DBL_MAX))
		return printImpossible();

	printChar(value);
	printInt(value);
	if (value < -FLT_MAX || value > FLT_MAX)
		std::cout << "float: impossible\n";
	else
		std::cout << "float: " << formatNumber(static_cast<float>(value), true) << "f\n";
	std::cout << "double: " << formatNumber(value, false) << "\n";
}

void ScalarConverter::convert(const std::string &literal)
{
	if (handleSpecial(literal))
		return;

	Type type = detectType(literal);

	switch (type)
	{
	case CHAR:
		convertChar(literal);
		break;
	case INT:
		convertInt(literal);
		break;
	case FLOAT:
		convertFloat(literal);
		break;
	case DOUBLE:
		convertDouble(literal);
		break;
	case INVALID:
		throw std::invalid_argument("Invalid literal");
	}
}
