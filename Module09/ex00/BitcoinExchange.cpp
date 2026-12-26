#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

BitcoinExchange::BitcoinExchange() : _rates()
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
	: _rates(other._rates)
{}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return *this;
}

BitcoinExchange::~BitcoinExchange()
{}

bool BitcoinExchange::isLeapYear(int year)
{
	return year % 400 == 0
		|| (year % 4 == 0 && year % 100 != 0);
}

bool BitcoinExchange::isValidDate(const std::string &date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;

	for (std::size_t i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (date[i] < '0' || date[i] > '9')
			return false;
	}

	std::istringstream input(date);
	int year, month, day;
	char dash;

	if (!(input >> year >> dash >> month >> dash >> day))
		return false;

	if (year < 1 || month < 1 || month > 12)
		return false;

	int days[] = {31, 28, 31, 30, 31, 30,
				31, 31, 30, 31, 30, 31};

	if (isLeapYear(year))
		days[1] = 29;

	return day >= 1 && day <= days[month - 1];
}

void BitcoinExchange::loadRates(const std::string &filename)
{
	std::ifstream file(filename.c_str());

	if (!file)
		throw std::runtime_error("Error: could not open file.");

	std::string line;

	if (!std::getline(file, line) || line != "date,exchange_rate")
		throw std::runtime_error("Error: invalid CSV header.");

	Rates rates;

	while (std::getline(file, line))
	{
		std::istringstream row(line);
		std::string date;
		double rate;
		char extra;

		if (!std::getline(row, date, ',') || !isValidDate(date)
			|| !(row >> rate) || (row >> extra) || rate < 0)
			throw std::runtime_error("Error: invalid CSV row.");

		rates[date] = rate;
	}

	if (file.bad() || rates.empty())
		throw std::runtime_error("Error: could not load rates.");

	_rates.swap(rates);
}

double BitcoinExchange::parseAmount(const std::string &text)
{
	std::istringstream input(text);
	double amount;
	char extra;

	if (!(input >> amount) || (input >> extra))
		throw std::invalid_argument("Error: bad input => " + text);

	if (amount < 0)
		throw std::runtime_error("Error: not a positive number.");

	if (amount > 1000)
		throw std::runtime_error("Error: too large a number.");

	return amount;
}

double BitcoinExchange::getRate(const std::string &date) const
{
	Rates::const_iterator it = _rates.upper_bound(date);

	if (it == _rates.begin())
		throw std::runtime_error("Error: no rate available for " + date);

	--it;
	return it->second;
}

void BitcoinExchange::processLine(const std::string &line) const
{
	std::size_t pos = line.find(" | ");

	if (pos == std::string::npos)
		throw std::invalid_argument("Error: bad input => " + line);

	std::string date = line.substr(0, pos);
	std::string text = line.substr(pos + 3);

	if (!isValidDate(date))
		throw std::invalid_argument("Error: bad input => " + line);

	double amount = parseAmount(text);
	double rate = getRate(date);

	std::cout << date << " => " << amount
			<< " = " << amount * rate << std::endl;
}

void BitcoinExchange::processFile(const std::string &filename) const
{
	std::ifstream file(filename.c_str());

	if (!file)
		throw std::runtime_error("Error: could not open file.");

	std::string line;

	if (!std::getline(file, line) || line != "date | value")
		throw std::runtime_error("Error: invalid input header.");

	while (std::getline(file, line))
	{
		try
		{
			processLine(line);
		}
		catch (const std::exception &e)
		{
			std::cerr << e.what() << std::endl;
		}
	}

	if (file.bad())
		throw std::runtime_error("Error: could not read file.");
}
