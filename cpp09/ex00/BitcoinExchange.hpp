/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 19:01:40 by djang             #+#    #+#             */
/*   Updated: 2025/11/02 19:01:42 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>

class BitcoinExchange
{
private:
	std::map<std::string, float>	_exchangeRates;

	bool	_isValidDate(const std::string &data) const;
	bool	_isValidValue(const std::string &valueStr, float &value) const;
	float	_getClosestRate(const std::string &data) const;
	std::string	_trim(const std::string &str) const;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	bool	loadDatabase(const std::string &filename);
	void	processInput(const std::string &filename);

};




#endif
