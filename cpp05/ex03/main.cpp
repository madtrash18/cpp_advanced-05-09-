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
# include "Intern.hpp"

int	main()
{
	std::cout << "=== Test 1: Intern creates shrubbery creation form ===" << std::endl;
	{
		Intern	someRandomIntern;
		AForm	*rrf;

		rrf = someRandomIntern.makeForm("shrubbery creation", "Bender");
		if (rrf)
		{
			std::cout << *rrf << std::endl;
			delete rrf;
		}
	}
	std::cout << "\n=== Test 2: Intern creates robotomy request form ===" << std::endl;
	{
		Intern	intern;
		AForm	*form;

		form = intern.makeForm("robotomy request", "Target");
		if (form)
		{
			std::cout << *form << std::endl;

			Bureaucrat	bob("Bob", 1);
			bob.signForm(*form);
			bob.executeForm(*form);
			delete form;
		}
	}
	std::cout << "\n=== Test 3: Intern creates presidentail pardon form ===" << std::endl;
	{
		Intern	intern;
		AForm	*form;

		form = intern.makeForm("presidential pardon", "Criminal");
		if (form)
		{
			std::cout << *form << std::endl;

			Bureaucrat	alice("Alice", 1);
			alice.signForm(*form);
			alice.executeForm(*form);
			delete form;
		}
	}
	std::cout << "\n=== Test 4: Invalid form name ===" << std::endl;
	{
		Intern	intern;
		AForm	*form;

		form = intern.makeForm("invalid form", "Criminal");
		if (form)
		{
			std::cout << *form << std::endl;

			Bureaucrat	alice("Alice", 1);
			alice.signForm(*form);
			alice.executeForm(*form);
			delete form;
		}
		if (!form)
		{
			std::cout << "Form creation failed as expected" << std::endl;
		}
	}
	std::cout << "\n=== Test 5: Multiple forms created by same intern ===" << std::endl;
	{
		Intern	intern;
		Bureaucrat	charlie("charlie", 1);
		AForm	*form[3];

		form[0] = intern.makeForm("shrubbery creation", "home");
		form[1] = intern.makeForm("robotomy request", "employee");
		form[2] = intern.makeForm("presidential pardon", "prisoner");

		for (int i = 0; i < 3; i++)
		{
			if (form[i])
			{
				std::cout << "\nProcessing: " << *form[i] << std::endl;
				charlie.signForm(*form[i]);
				charlie.executeForm(*form[i]);
				delete form[i];
			}
		}
	}
	std::cout << "\n=== Test 6: Case sensitivity test ===" << std::endl;
	{
		Intern	intern;
		AForm	*form;

		form = intern.makeForm("Robotomy Request", "Target");
		if (!form)
			std::cout << "Failed as expected - case sensitive" << std::endl;

		
		form = intern.makeForm("robotomy request", "Target");
		if (form)
		{
			std::cout << "Success with correct case" << std::endl;
			delete form;
		}
	}

	std::cout << "\n=== Test 7: Intern lifecycle ===" << std::endl;
	{
		Intern	*intern1 = new Intern();
		Intern	intern2(*intern1);
		Intern	intern3;
		intern3 = *intern1;

		AForm	*form = intern1->makeForm("shrubbery creation", "test");
		if (form)
			delete form;

		delete intern1;
	}

	return 0;
}

