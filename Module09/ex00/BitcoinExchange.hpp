#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
private:
	typedef std::map<std::string, double> Rates;
	Rates _rates;

	static bool isLeapYear(int year);
	static bool isValidDate(const std::string &date);
	static double parseAmount(const std::string &text);

	double getRate(const std::string &date) const;
	void processLine(const std::string &line) const;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void loadRates(const std::string &filename);
	void processFile(const std::string &filename) const;
};

#endif
