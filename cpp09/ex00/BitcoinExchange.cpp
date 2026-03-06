/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 19:01:44 by djang             #+#    #+#             */
/*   Updated: 2025/11/02 19:01:46 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "BitcoinExchange.hpp"
# include <iostream>
# include <fstream>
# include <sstream>
# include <algorithm>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	_exchangeRates = other._exchangeRates;
}

BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
	{
		_exchangeRates = other._exchangeRates;
	}

	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

bool	BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream	file(filename.c_str());

	if (!file.is_open())
	{
		std::cerr << "Error: could not open database file." << std::endl;
		return false;
	}

	std::string	line;

	if (!std::getline(file, line))
	{
		std::cerr << "Error: empty database file." << std::endl;
		file.close();
		return false;
	}

	while (std::getline(file, line))
	{
		size_t	commaPos = line.find(',');

		if (commaPos == std::string::npos)
		{
			continue;
		}

		std::string	data = line.substr(0, commaPos);
		std::string	rateStr = line.substr(commaPos + 1);

		std::stringstream	ss(rateStr);
		float	rate;

		if (ss >> rate)
		{
			_exchangeRates[data] = rate;
		}
	}
	
	file.close();
	return true;

}

void	BitcoinExchange::processInput(const std::string &filename)
{
	std::ifstream	file(filename.c_str());

	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return ;
	}

	std::string	line;
	bool	firstLine = true;

	while (std::getline(file, line))
	{
		if (firstLine)
		{
			firstLine = false;
			continue;
		}

		size_t	pipePos = line.find('|');

		if (pipePos == std::string::npos)
		{
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string	dateStr = line.substr(0, pipePos);
		std::string	valueStr = line.substr(pipePos + 1);

		dateStr = _trim(dateStr);
		valueStr = _trim(valueStr);

		if (!_isValidDate(dateStr))
		{
			std::cerr << "Error: bad input => " << dateStr << std::endl;
			continue;
		}

		float	value;
		if (!_isValidValue(valueStr, value))
		{
			continue;
		}

		float	rate = _getClosestRate(dateStr);
		float	result = value * rate;

		std::cout << dateStr << " => " << value << " = " << result << std::endl;

	}

	file.close();

}

std::string	BitcoinExchange::_trim(const std::string &str) const
{
	size_t	first = str.find_first_not_of(" \t\n\r");
	if (first == std::string::npos)
	{
		return "";
	}

	size_t	last = str.find_last_not_of(" \t\n\r");

	return str.substr(first, last - first + 1);
}

bool	BitcoinExchange::_isValidDate(const std::string &date) const
{
	if (date.length() != 10)
	{
		return false;
	}

	if (date[4] != '-' || date[7] != '-')
	{
		return false;
	}

	std::string	yearStr = date.substr(0, 4);
	std::string	monthStr = date.substr(5, 2);
	std::string	dayStr = date.substr(8, 2);

	for (size_t i = 0; i < yearStr.length(); ++i)
	{
		if (!std::isdigit(yearStr[i]))
			return false;
	}

	for (size_t i = 0; i < monthStr.length(); ++i)
	{
		if (!std::isdigit(monthStr[i]))
			return false;
	}

	for (size_t i = 0; i < dayStr.length(); ++i)
	{
		if (!std::isdigit(dayStr[i]))
			return false;
	}

	std::stringstream	ssYear(yearStr), ssMonth(monthStr), ssDay(dayStr);
	int	year, month, day;

	if (!(ssYear >> year) || !(ssMonth >> month) || !(ssDay >> day))
	{
		return false;
	}

	if (year < 1000 || year > 9999)
		return false;
	if (month < 1 || month > 12)
		return false;
	if (day < 1 || day > 31)
		return false;

	if (month == 2 && day > 29)
		return false;
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30)
	{
		return false;
	}

	return true;
}

bool	BitcoinExchange::_isValidValue(const std::string & valueStr, float &value) const
{
	if (valueStr.empty())
	{
		std::cerr << "Error: bad input." << std::endl;
		return false;
	}

	std::stringstream	ss(valueStr);

	if (!(ss >> value))
	{
		std::cerr << "Error: bad input." << std::endl;
		return false;
	}

	char	remaining;
	if (ss >> remaining)
	{
		std::cerr << "Error: bad input." << std::endl;
		return false;
	}

	if (value < 0)
	{
		std::cerr << "Error: not a positive number." << std::endl;
		return false;
	}

	if (value > 1000)
	{
		std::cerr << "Error: too large a number." << std::endl;
		return false;
	}

	return true;
}


float	BitcoinExchange::_getClosestRate(const std::string &date) const
{
	std::map<std::string, float>::const_iterator	it = _exchangeRates.lower_bound(date);

	if (it != _exchangeRates.end() && it->first == date)
	{
		return it->second;
	}

	if (it == _exchangeRates.begin())
	{
		return _exchangeRates.begin()->second;
	}

	--it;
	return it->second;
}



