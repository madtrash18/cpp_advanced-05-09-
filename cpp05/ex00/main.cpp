/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 22:23:50 by djang             #+#    #+#             */
/*   Updated: 2025/10/16 22:23:52 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Bureaucrat.hpp"

int	main()
{
	std::cout << "=== Test 1: Valid bureaucrat ===" << std::endl;
	try
	{
		Bureaucrat	bob("Bob", 50);
		std::cout << bob << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 2: Grade too high ===" << std::endl;
	try
	{
		Bureaucrat	alice("Alice", 0);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 3: Grade too low ===" <<std::endl;
	try
	{
		Bureaucrat charlie("Charlie", 151);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 4: Increment/Decrement ===" << std::endl;
	try
	{
		Bureaucrat	dave("Dave", 2);
		std::cout << dave << std::endl;
		dave.incrementGrade();
		std::cout << dave << std::endl;
		dave.incrementGrade();
	}
	catch(std::exception& e)
	{
		std::cout << "Exception: " << e.what() << std::endl;
	}
	
	return 0;
}
