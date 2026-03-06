/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 02:37:55 by djang             #+#    #+#             */
/*   Updated: 2025/11/03 02:37:57 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <string>
# include <stack>


class RPN
{
private:
	bool	_isOperator(char c) const;
	bool	_isDigit(char c) const;
	int		_performOperation(int operand1, int operand2, char op) const;

public:
	RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int	calculate(const std::string &expression);
};

#endif
