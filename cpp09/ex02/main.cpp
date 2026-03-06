/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 23:46:08 by djang             #+#    #+#             */
/*   Updated: 2025/11/03 23:46:09 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "PmergeMe.hpp"
# include <iostream>
# include <sstream>
# include <sys/time.h>
# include <cstdlib>


double	getTimeInMicroseconds()
{
	struct timeval	tv;
	gettimeofday(&tv, NULL);

	return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

bool	parseInput(int argc, char **argv, std::vector<int> &vec, std::deque<int> &deq)
{
	for (int i = 1; i < argc; ++i)
	{
		std::stringstream	ss(argv[i]);
		int	num;

		if (!(ss >> num) || num < 0)
		{
			std::cerr << "Error" << std::endl;
			return false;
		}

		char	remaining;
		if (ss >> remaining)
		{
			std::cerr << "Error" << std::endl;
			return false;
		}

		vec.push_back(num);
		deq.push_back(num);
	}

	return true;
}

void	PrintContainer(const std::string &label, const std::vector<int> &vec)
{
	std::cout << label;
	for (size_t i = 0; i < vec.size(); ++i)
	{
		std::cout << vec[i];
		if (i + 1 < vec.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

int	main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cerr << "Error" << std::endl;
		return 1;

	}

	std::vector<int>	vec;
	std::deque<int>	deq;
	if (!parseInput(argc, argv, vec, deq))
	{
		return 1;
	}

	PrintContainer("Before: ", vec);

	PmergeMe	sorter;


	double	startVec = getTimeInMicroseconds();
	sorter.sortWithVector(vec);
	double	endVec = getTimeInMicroseconds();
	double	timeVec = endVec - startVec;


	double	startDeq = getTimeInMicroseconds();
	sorter.sortWithDeque(deq);
	double	endDeq = getTimeInMicroseconds();
	double	timeDeq = endDeq - startDeq;

	PrintContainer("After: ", vec);

	std::cout << "Time to process a range of " << vec.size() 
		<< " elements with std::vector : "
		<< timeVec << " us" << std::endl;


	std::cout << "Time to process a range of " << deq.size() 
		<< " elements with std::deque : "
		<< timeDeq << " us" << std::endl;

	return 0;
}