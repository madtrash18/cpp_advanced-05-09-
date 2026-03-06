/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/28 17:52:29 by djang             #+#    #+#             */
/*   Updated: 2025/10/28 17:52:32 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "iter.hpp"
# include <iostream>
# include <string>

int	main()
{
	int	arr[5] = {1, 2, 3, 4, 5};
	::iter(arr, 5, printValue);
	std::cout << std::endl;

	std::string string_arr[3] = {"42", "djang", "C++07"};
	::iter(string_arr, 3, printValue);
	std::cout << std::endl;

	char	carr[4] = {'a', 'b', 'c', 'd'};
	::iter(carr, 4, printValue);
	std::cout << std::endl;

	return 0;
}
