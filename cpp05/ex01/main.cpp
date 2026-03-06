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
# include "Form.hpp"

int	main()
{
	std::cout << "=== Test 1: Valid form creation ===" << std::endl;
	try
	{
		Form taxForm("Tax Form", 50, 25);
		std::cout << taxForm << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 2: Form grade too high ===" << std::endl;
	try
	{
		Form invalidForm("Invalid Form", 0, 50);
		std::cout << invalidForm << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
	
	std::cout << "\n=== Test 3: Form grade too low ===" << std::endl;
	try
	{
		Form invalidForm2("Invalid Form2", 50, 151);
		std::cout << invalidForm2 << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 4: Successful form signing ===" << std::endl;
	try
	{
		Bureaucrat alice("Alice", 30);
		Form form1("Form1", 50, 25);

		std::cout << form1 << std::endl;
		alice.signForm(form1);
		std::cout << form1 << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 5: Failed form signing ===" << std::endl;
	try
	{
		Bureaucrat bob("Bob", 100);
		Form form2("Important Form", 50, 25);

		std::cout << form2 << std::endl;
		bob.signForm(form2);
		std::cout << form2 << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 6: Multiple bureaucrats, one form ===" << std::endl;
	try
	{
		Bureaucrat	charlie("Charlie", 100);
		Bureaucrat	dave("Dave", 20);
		Form form3("Shared Form", 50, 30);

		std::cout << form3 << std::endl;
		charlie.signForm(form3);
		std::cout << form3 << std::endl;
		dave.signForm(form3);
		std::cout << form3 << std::endl;
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}

	std::cout << "\n=== Test 7: Already signed form ===" << std::endl;
	try
	{
		Bureaucrat	eve("Eve", 1);
		Form form4("Simple Form", 100, 50);

		eve.signForm(form4);
		eve.signForm(form4);
	}
	catch(std::exception& e)
	{
		std::cout << "Exception caught: " << e.what() << std::endl;
	}
		
	return 0;
}

