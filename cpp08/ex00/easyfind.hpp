/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   easyfind.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 20:08:59 by djang             #+#    #+#             */
/*   Updated: 2025/10/30 20:09:01 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EASYFIND_HPP
# define EASYFIND_HPP

# include <algorithm>
# include <exception>

class NotFoundException : public std::exception
{
public:
	virtual const char* what() const throw()
	{
		return "Error: Element not found in container";
	}	
};


template <typename T>
typename T::iterator easyfind(T &container, int value)
{
	typename T::iterator result = std::find(container.begin(), container.end(), value);

	if (result == container.end())
	{
		throw NotFoundException();
	}

	return result;
}

template <typename T>
typename T::const_iterator easyfind(const T &container, int value)
{
	typename T::const_iterator result = std::find(container.begin(), container.end(), value);

	if (result == container.end())
	{
		throw NotFoundException();
	}

	return result;
}

#endif
