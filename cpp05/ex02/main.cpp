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
# include "ShrubberyCreationForm.hpp"
# include "RobotomyRequestForm.hpp"
# include "PresidentialPardonForm.hpp"

int	main()
{

	std::cout << "=== Test 1: ShrubberyCreationForm ===" << std::endl;
	try
	{
		Bureaucrat	bob("Bob", 140);
		ShrubberyCreationForm	shrub("Home");

		std::cout << shrub << std::endl;
		bob.signForm(shrub);
		bob.executeForm(shrub);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 2: RobotomyRequestForm ===" << std::endl;
	try
	{
		Bureaucrat	alice("Alice", 40);
		RobotomyRequestForm	robotomy("Bender");

		std::cout << robotomy << std::endl;
		alice.signForm(robotomy);
		alice.executeForm(robotomy);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 3: RobotomyRequestForm Multiple attempts ===" << std::endl;
	try
	{
		Bureaucrat	charlie("charlie", 1);
		RobotomyRequestForm	robotomy2("Target");

		charlie.signForm(robotomy2);
		charlie.executeForm(robotomy2);
		charlie.executeForm(robotomy2);
		charlie.executeForm(robotomy2);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 4: PresidentialPardonForm ===" << std::endl;
	try
	{
		Bureaucrat	president("President", 1);
		PresidentialPardonForm	pardon("Arthur Dent");

		std::cout << pardon << std::endl;
		president.signForm(pardon);
		president.executeForm(pardon);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 5: Execution without signing ===" << std::endl;
	try
	{
		Bureaucrat	dave("Dave", 1);
		ShrubberyCreationForm	shrub2("garden");

		dave.executeForm(shrub2);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 6: Grade too low to sign ===" << std::endl;
	try
	{
		Bureaucrat	eve("Eve", 100);
		PresidentialPardonForm	pardon2("Criminal");

		eve.signForm(pardon2);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 7: Grade too low to execute ===" << std::endl;
	try
	{
		Bureaucrat	frank("Frank", 20);
		Bureaucrat	george("George", 10);
		PresidentialPardonForm	pardon3("Prisoner");

		frank.signForm(pardon3);
		george.executeForm(pardon3);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 8: Polymorphism test ===" << std::endl;
	try
	{
		Bureaucrat	helen("Helen", 1);
		AForm	*forms[3];

		forms[0] = new ShrubberyCreationForm("office");
		forms[1] = new RobotomyRequestForm("Employee");
		forms[2] = new PresidentialPardonForm("convict");

		for (int i = 0; i < 3; i++)
		{
			std::cout << "\nProcessing: " << *forms[i] << std::endl;
			helen.signForm(*forms[i]);
			helen.executeForm(*forms[i]);
		}

		for (int i = 0; i < 3; i++)
			delete forms[i];
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	return 0;

	return 0;
}

