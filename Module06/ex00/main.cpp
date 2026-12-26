#include "ScalarConverter.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// Capture les quatre lignes sans laisser le formatage influencer le test suivant.
static std::string capture(const std::string &literal)
{
	std::ostringstream output;
	std::streambuf *original = std::cout.rdbuf(output.rdbuf());
	try
	{
		ScalarConverter::convert(literal);
	}
	catch (...)
	{
		std::cout.rdbuf(original);
		throw;
	}
	std::cout.rdbuf(original);
	return output.str();
}

static int tests = 0;
static int failures = 0;

static void check(const std::string &literal, const std::string &c,
	const std::string &i, const std::string &f, const std::string &d)
{
	++tests;
	std::string expected = "char: " + c + "\nint: " + i
		+ "\nfloat: " + f + "\ndouble: " + d + "\n";
	std::string actual;
	try
	{
		actual = capture(literal);
	}
	catch (const std::exception &e)
	{
		actual = std::string(e.what()) + "\n";
	}
	bool ok = actual == expected;
	std::cout << (ok ? "[OK] " : "[ECHEC] ") << '"' << literal << "\"\n" << actual;
	if (!ok)
	{
		++failures;
		std::cout << "Attendu\n" << expected;
	}
}

static void checkInvalid(const std::string &literal)
{
	++tests;
	try
	{
		capture(literal);
	}
	catch (const std::invalid_argument &)
	{
		std::cout << "[OK] Entrée refusée \"" << literal << "\"\n";
		return;
	}
	++failures;
	std::cout << "[ECHEC] Entrée acceptée \"" << literal << "\"\n";
}

static int runTests()
{
	const std::string no = "impossible";
	const std::string hidden = "Non displayable";

	std::cout << "\n--- CHAR ---\n";
	check("a", "'a'", "97", "97.0f", "97.0");
	check("*", "'*'", "42", "42.0f", "42.0");
	check(" ", "' '", "32", "32.0f", "32.0");
	check("~", "'~'", "126", "126.0f", "126.0");

	std::cout << "\n--- INT ---\n";
	check("0", hidden, "0", "0.0f", "0.0");
	check("+65", "'A'", "65", "65.0f", "65.0");
	check("-42", hidden, "-42", "-42.0f", "-42.0");
	check("127", hidden, "127", "127.0f", "127.0");
	check("128", no, "128", "128.0f", "128.0");
	check("-128", hidden, "-128", "-128.0f", "-128.0");
	check("-129", no, "-129", "-129.0f", "-129.0");
	check("2147483647", no, "2147483647", "2147483648.0f", "2147483647.0");
	check("-2147483648", no, "-2147483648", "-2147483648.0f", "-2147483648.0");

	// Même série pour les deux types flottants.
	for (int k = 0; k < 2; ++k)
	{
		std::string suffix = k == 0 ? "f" : "";
		std::cout << (k == 0 ? "\n--- FLOAT ---\n" : "\n--- DOUBLE ---\n");
		check("42.0" + suffix, "'*'", "42", "42.0f", "42.0");
		check("65.5" + suffix, "'A'", "65", "65.5f", "65.5");
		check("-4.2" + suffix, hidden, "-4", "-4.2f", "-4.2");
		check("127.9" + suffix, hidden, "127", "127.9f", "127.9");
		check("-128.9" + suffix, hidden, "-128", "-128.9f", "-128.9");
		check("128.0" + suffix, no, "128", "128.0f", "128.0");
		check("-129.0" + suffix, no, "-129", "-129.0f", "-129.0");
		check("2147483648.0" + suffix, no, no, "2147483648.0f", "2147483648.0");
		check("-2147483648.0" + suffix, no, "-2147483648", "-2147483648.0f", "-2147483648.0");
		check("-2147483904.0" + suffix, no, no, "-2147483904.0f", "-2147483904.0");
		check("nan" + suffix, no, no, "nanf", "nan");
		check("+inf" + suffix, no, no, "+inff", "+inf");
		check("-inf" + suffix, no, no, "-inff", "-inf");
	}

	std::cout << "\n--- DOUBLE : troncature et dépassement du float ---\n";
	check("1.000001f", hidden, "1", "1.000001f", "1.000001");
	check("123456.75f", no, "123456", "123456.75f", "123456.75");
	check("1.000000000000001", hidden, "1", "1.0f", "1.000000000000001");
	check("42.2f", "'*'", "42", "42.2f", "42.2");
	check("2147483647.9", no, "2147483647", "2147483648.0f", "2147483647.9");
	check("-2147483648.9", no, "-2147483648", "-2147483648.0f", "-2147483648.9");
	// 2 puissance 128 est exactement représentable en double.
	std::string large = "340282366920938463463374607431768211456.0";
	check(large, no, no, no, large);
	check("-" + large, no, no, no, "-" + large);

	// Convention actuelle du projet si le type initial déborde.
	std::cout << "\n--- Dépassement du type initial ---\n";
	check("2147483648", no, no, no, no);
	check("-2147483649", no, no, no, no);
	check(std::string(30, '9'), no, no, no, no);
	check(large + "f", no, no, no, no);
	check(std::string(310, '9') + ".0", no, no, no, no);
	std::cout << "\n--- Valeurs arrondies à zéro dès la lecture ---\n";
	check("0." + std::string(49, '0') + "1f", hidden, "0", "0.0f", "0.0");
	check("0." + std::string(329, '0') + "1", hidden, "0", "0.0f", "0.0");

	std::cout << "\n--- Entrées invalides ---\n";
	checkInvalid("");
	checkInvalid("hello");
	checkInvalid("42abc");
	checkInvalid("4.2.1");
	checkInvalid("--42");
	checkInvalid("42.0ff");

	std::cout << "\n" << tests - failures << "/" << tests << " tests réussis\n";
	return failures != 0;
}

int main(int ac, char **av)
{
	try
	{
		if (ac != 2)
			throw std::runtime_error("Usage: ./convert <literal> ou ./convert --test");
		if (std::string(av[1]) == "--test")
			return runTests();
		ScalarConverter::convert(av[1]);
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << '\n';
		return 1;
	}
	return 0;
}
