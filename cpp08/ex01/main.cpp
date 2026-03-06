/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 21:25:07 by djang             #+#    #+#             */
/*   Updated: 2025/10/31 21:25:08 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include <iostream>
# include <vector>
# include <cstdlib>
# include <ctime>
# include "Span.hpp"

void	printTestHeader(const std::string &testName)
{
	std::cout << "\n=============================================" << std::endl;
	std::cout << testName << std::endl;
	std::cout << "=============================================" << std::endl;
}

int	main()
{
	std::cout << "=== Ex 01 : Span ===" << std::endl;

	printTestHeader("Test 1: Subject Example");
	{
		Span	sp = Span(5);

		sp.addNumber(6);
		sp.addNumber(3);
		sp.addNumber(17);
		sp.addNumber(9);
		sp.addNumber(11);

		std::cout << "Numbers: 6, 3, 17, 9, 11" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 2: Exception - Span Full");
	{
		Span	sp(3);

		sp.addNumber(1);
		sp.addNumber(2);
		sp.addNumber(3);

		try
		{
			sp.addNumber(4);
			std::cout << " (Maybe Wrong)" << std::endl;
		}
		catch(const Span::SpanFullException& e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 3: Exception - No Span (0 numbers)");
	{
		Span	sp(5);
		try
		{
			sp.shortestSpan();
			std::cout << " (Maybe Wrong)" << std::endl;
		}
		catch(const Span::NoSpanException& e)
		{
			std::cout << "Shortest Exception : " << e.what() << std::endl;
		}

		try
		{
			sp.longestSpan();
			std::cout << " (Maybe Wrong)" << std::endl;
		}
		catch(const Span::NoSpanException& e)
		{
			std::cout << "Longest Exception : " << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 4: Exception - No Span (1 number)");
	{
		Span	sp(5);
		sp.addNumber(42);

		try
		{
			sp.shortestSpan();
			std::cout << " (Maybe Wrong)" << std::endl;
		}
		catch(const Span::NoSpanException& e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
		}
		
	}

	printTestHeader("Test 5: Shortest Span = 0 (Duplicates)");
	{
		Span	sp(5);

		sp.addNumber(5);
		sp.addNumber(10);
		sp.addNumber(5);
		sp.addNumber(15);

		std::cout << "Numbers: 5, 10, 5, 15" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 6: Negative Numbers");
	{
		Span	sp(5);

		sp.addNumber(-10);
		sp.addNumber(-5);
		sp.addNumber(0);
		sp.addNumber(5);
		sp.addNumber(10);

		std::cout << "Numbers: -10, -5, 0, 5, 10" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 7: Two Numbers Only");
	{
		Span	sp(2);

		sp.addNumber(100);
		sp.addNumber(200);

		std::cout << "Numbers: 100, 200" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 8: addNumbers with Iterator Range(vector)");
	{
		Span	sp(10);

		std::vector<int>	vec;
		vec.push_back(1);
		vec.push_back(2);
		vec.push_back(3);
		vec.push_back(4);
		vec.push_back(5);

		sp.addNumbers(vec.begin(), vec.end());

		std::cout << "Added 5 numbers from vector" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 9: addNumbers - Exceeds Capacity");
	{
		Span	sp(5);

		std::vector<int>	vec;
		for (int i = 0; i < 10; i++)
		{
			vec.push_back(i);
		}
		
		try
		{
			sp.addNumbers(vec.begin(), vec.end());
			std::cout << " (Maybe Wrong)" << std::endl;
		}
		catch(const Span::SpanFullException& e)
		{
			std::cout << "Exception caught: " << e.what() << std::endl;
		}

	}

	printTestHeader("Test 10: Large Dataset (10,000 numbers)");
	{
		std::srand(static_cast<unsigned int>(std::time(0)));
		
		Span	sp(10000);

		std::vector<int>	large_vec;
		for (int i = 0; i < 10000; ++i)
		{
			large_vec.push_back(std::rand() % 10000);
		}
		
		sp.addNumbers(large_vec.begin(), large_vec.end());
		std::cout << "Added 10,000 random numbers (0-99999)" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	printTestHeader("Test 11: Very Large Dataset (100,000 numbers)");
	{

		Span	sp(100000);

		std::vector<int>	veryLarge_vec;
		for (int i = 0; i < 100000; ++i)
		{
			veryLarge_vec.push_back(i);
		}
		
		sp.addNumbers(veryLarge_vec.begin(), veryLarge_vec.end());
		std::cout << "Added 100,000 sequential numbers (0-99999)" << std::endl;
		std::cout << "Shortest Span: " << sp.shortestSpan() << std::endl;
		std::cout << "Longest Span: " << sp.longestSpan() << std::endl;
	}

	std::cout << "\n=============================================" << std::endl;
	std::cout << "All tests finished!" << std::endl;
}