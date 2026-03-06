/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:52:01 by djang             #+#    #+#             */
/*   Updated: 2025/10/28 17:52:03 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ITER_HPP
# define ITER_HPP

# include <cstddef>
# include <iostream>

template <typename T>
void	iter(T *array, size_t length, void (*f)(T const&))
{
	for (size_t i = 0; i < length; ++i)
	{
		f(array[i]);
	}
}

template <typename T>
void	printValue(T const& x)
{
	std::cout << x << " ";
}


#endif