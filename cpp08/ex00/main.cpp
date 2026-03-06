/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 20:08:45 by djang             #+#    #+#             */
/*   Updated: 2025/10/30 20:08:46 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <vector>
# include <list>
# include <deque>
# include "easyfind.hpp"

void	printTestHeader(const std::string &testName)
{
	std::cout << "\n=============================================" << std::endl;
	std::cout << testName << std::endl;
	std::cout << "=============================================" << std::endl;
}

int	main()
{
	std::cout << "=== Ex00 : Easy find ===" << std::endl;

	printTestHeader("Test 1: std::vector - Found");
	{
		std::vector<int>	vec;
		vec.push_back(1);
		vec.push_back(2);
		vec.push_back(3);
		vec.push_back(4);
		vec.push_back(5);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 3);
			std::cout << "Found value: " << *it << std::endl;

			int	index = it - vec.begin();
			std::cout << "Position: index " << index <<std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 2: std::vector - Not Found");
	{
		std::vector<int>	vec;
		vec.push_back(1);
		vec.push_back(2);
		vec.push_back(3);
		vec.push_back(4);
		vec.push_back(5);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 99);
			std::cout << "Found value: " << *it << " (Maybe Wrong)" << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << "Exception caught: "  << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 3: std::list - Found");
	{
		std::list<int>	lst;
		lst.push_back(10);
		lst.push_back(20);
		lst.push_back(30);
		lst.push_back(40);

		try
		{
			std::list<int>::iterator	it = easyfind(lst, 20);
			std::cout << "Found value: " << *it << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 4: std::list - Not Found");
	{
		std::list<int>	lst;
		lst.push_back(10);
		lst.push_back(20);
		lst.push_back(30);

		try
		{
			std::list<int>::iterator	it = easyfind(lst, 15);
			std::cout << "Found value: " << *it << " (Maybe Wrong)" << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 5: std::deque - First Element");
	{
		std::deque<int>	deq;
		deq.push_back(100);
		deq.push_back(200);
		deq.push_back(300);

		try
		{
			std::deque<int>::iterator	it = easyfind(deq, 100);
			std::cout << "Found value at first position: " << *it << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 6: std::deque - Last Element");
	{
		std::deque<int>	deq;
		deq.push_back(100);
		deq.push_back(200);
		deq.push_back(300);

		try
		{
			std::deque<int>::iterator	it = easyfind(deq, 300);
			std::cout << "Found value at last position: " << *it << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 7: Empty Container (Exception Expected)");
	{
		std::vector<int>	empty;

		try
		{
			std::vector<int>::iterator	it = easyfind(empty, 1);
			std::cout << "Found value:" << *it << std::endl;

		}
		catch(const NotFoundException& e)
		{
			std::cout << "Exception caught: " <<e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 8: Duplicate Values - First Occurrence");
	{
		std::vector<int>	vec;
		vec.push_back(5);
		vec.push_back(10);
		vec.push_back(5);
		vec.push_back(15);
		vec.push_back(5);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 5);
			std::cout << "Found value: " << *it << std::endl;

			int	index = it - vec.begin();
			std::cout << "Position: index " << index;
			if (index == 0)
				std::cout << " (correct - first occurrence)" << std::endl;
			else
				std::cout << " (wrong - should be 0)" << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 9: Single Element - Found");
	{
		std::vector<int>	vec;
		vec.push_back(42);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 42);
			std::cout << "Found value: " << *it << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
		
	}
	
	printTestHeader("Test 10: Single Element - Not Found");
	{
		std::vector<int>	vec;
		vec.push_back(42);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 99);
			std::cout << "Found value: " << *it << " (Maybe Wrong)" << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 11: Negative Numbers");
	{
		std::vector<int>	vec;
		vec.push_back(-5);
		vec.push_back(-10);
		vec.push_back(0);
		vec.push_back(5);
		vec.push_back(10);

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, -10);
			std::cout << "Found negative value: " << *it << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}

		try
		{
			std::vector<int>::iterator	it = easyfind(vec, 0);
			std::cout << "Found zero: " << *it << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}
	}

	printTestHeader("Test 12: Const Container");
	{
		std::vector<int>	temp;
		temp.push_back(1);
		temp.push_back(2);
		temp.push_back(3);

		const std::vector<int> constVec = temp;

		try
		{
			std::vector<int>::const_iterator	it = easyfind(constVec, 2);
			std::cout << "Found in const container: " << *it << std::endl;
		}
		catch(const NotFoundException& e)
		{
			std::cout << e.what() << std::endl;
		}

	}

	std::cout << "\n=============================================" << std::endl;
	std::cout << "All tests finished!" << std::endl;
}
