/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 21:07:50 by djang             #+#    #+#             */
/*   Updated: 2025/10/28 21:07:52 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
# define ARRAY_HPP

# include <exception>
# include <iostream>
# include <cstdlib>

template <typename T>
class Array
{
private:
    T				*_elements;
	unsigned int	_size;

public:
    Array();
	Array(unsigned int n);
	Array(Array const &src);
	Array &operator=(Array const &rhs);
    ~Array();

	T &operator[](unsigned int index);
	T const &operator[](unsigned int index) const;
	unsigned int size() const;

	class OutOfBoundsException : public std::exception
	{
	public:
		virtual const char* what() const throw()
		{
			return "Error: Index out of bounds";
		}
	};
};

# include "Array.tpp"

#endif