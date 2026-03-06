/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ShrubberyCreationForm.cpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 05:26:30 by djang             #+#    #+#             */
/*   Updated: 2025/10/19 04:35:45 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "ShrubberyCreationForm.hpp"

ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("Shrubbery Creation", 145, 137), _target("default") {}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target)
	: AForm("Shrubbery Creation", 145, 137), _target(target) {}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other)
	: AForm(other), _target(other._target) {}

ShrubberyCreationForm&	ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return *this;
}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

void	ShrubberyCreationForm::executeAction() const
{
	std::string	filename = _target + "_shrubbery";
	std::ofstream	ofs(filename.c_str());
	if (!ofs.is_open())
		throw std::runtime_error("Could not open file");

	ofs << "       ###        " << std::endl;
	ofs << "      #o###       " << std::endl;
	ofs << "    #####o###     " << std::endl;
	ofs << "   #o#\\#|#/###    " << std::endl;
	ofs << "    ###\\|/#o#     " << std::endl;
	ofs << "     # }|{  #     " << std::endl;
	ofs << "       }|{        " << std::endl;

	ofs.close();
	std::cout << "Shrubbery has been planted at " << filename << std::endl; 
}
