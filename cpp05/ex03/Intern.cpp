/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 05:44:05 by djang             #+#    #+#             */
/*   Updated: 2025/10/19 05:44:06 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Intern.hpp"

Intern::Intern() {}

Intern::Intern(const Intern& other)
{
	(void)other;
}

Intern& Intern::operator=(const Intern& other)
{
	(void)other;
	return *this;
}

Intern::~Intern() {}

AForm	*Intern::createShrubberyCreation(const std::string& target)
{
	return new ShrubberyCreationForm(target);
}

AForm	*Intern::createRobotomyRequest(const std::string& target)
{
	return new RobotomyRequestForm(target);
}
AForm	*Intern::createPresientialPardon(const std::string& target)
{
	return new PresidentialPardonForm(target);
}

AForm* Intern::makeForm(const std::string& formName, const std::string& target)
{
	std::string	formNames[3] = {
		"shrubbery creation",
		"robotomy request",
		"presidential pardon"
	};

	AForm *(Intern::*creators[3])(const std::string&) = {
		&Intern::createShrubberyCreation,
		&Intern::createRobotomyRequest,
		&Intern::createPresientialPardon
	};

	for (int i = 0; i < 3; i++)
	{
		if (formName == formNames[i])
		{
			std::cout << "Intern creates " << formName << std::endl;
			return (this->*creators[i])(target);
		}
	}
	std::cout << "Error: Form name \"" << formName << "\" does not exist!" << std::endl;
	return NULL;
}