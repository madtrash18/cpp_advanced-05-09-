/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 02:38:14 by djang             #+#    #+#             */
/*   Updated: 2025/11/03 02:38:15 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "RPN.hpp"
# include <iostream>
# include <sstream>

RPN::RPN() {}

RPN::RPN(const RPN &other)
{
	(void)other;
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other) {}
	(void)other;
	return *this;
} 

RPN::~RPN() {}

bool	RPN::_isOperator(char c) const
{
	return (c == '+' || c == '-' || c == '*' || c == '/'); 
}

bool	RPN::_isDigit(char c) const
{
	return (c >= '0' && c <= '9');
}

int	RPN::_performOperation(int operand1, int operand2, char op) const
{
	switch (op)
	{
	case '+':
		return operand1 + operand2;

	case '-':
		return operand1 - operand2;

	case '*':
		return operand1 * operand2;
	
	case '/':
		if (operand2 == 0)
		{
			std::cerr << "Error: division by zero" << std::endl;
			return 0;
		}
		return operand1 / operand2;
	
	default:
		return 0;
	}
}

int	RPN::calculate(const std::string &expression)
{
	std::stack<int>	stack;
	std::stringstream	ss(expression);
	std::string	token;

	while (ss >> token)
	{
		if (token.length() == 1 && _isDigit(token[0]))
		{
			int	digit = token[0] - '0';
			stack.push(digit); 
		}
		else if (token.length() == 1 && _isOperator(token[0]))
		{
			if (stack.size() < 2)
			{
				std::cerr << "Error" << std::endl;
				return 0;
			}

			int	operand2 = stack.top();
			stack.pop();

			int	operand1 = stack.top();
			stack.pop();

			int	result = _performOperation(operand1, operand2, token[0]);

			stack.push(result);
		}
		else
		{
			std::cerr << "Error" << std::endl;
			return 0;
		}
	}

	if (stack.size() != 1)
	{
		std::cerr << "Error" << std::endl;
		return 0;
	}

	return stack.top();
}