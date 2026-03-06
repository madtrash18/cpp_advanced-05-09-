/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 21:25:17 by djang             #+#    #+#             */
/*   Updated: 2025/10/31 21:25:18 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SPAN_HPP
# define SPAN_HPP

# include <vector>
# include <exception>
# include <algorithm>
# include <limits>

class Span
{
private:
	unsigned int		_maxSize;
	std::vector<int>	_numbers;

public:
	Span();
	Span(unsigned int N);
	Span(const Span &other);
	Span &operator=(const Span &other);
	~Span();

	void	addNumber(int number);
	int		shortestSpan() const;
	int		longestSpan() const;

	template <typename Iterator>
	void	addNumbers(Iterator begin, Iterator end);


	class SpanFullException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};

	class NoSpanException : public std::exception
	{
	public:
		virtual const char* what() const throw();
	};

	unsigned int	getSize() const;
	unsigned int	getMaxSize() const;
	
};

template <typename Iterator>
void	Span::addNumbers(Iterator begin, Iterator end)
{
	typename std::iterator_traits<Iterator>::difference_type distance = 
		std::distance(begin, end);

	if (_numbers.size() + static_cast<unsigned int>(distance) > _maxSize)
	{
		throw SpanFullException();
	}

	_numbers.insert(_numbers.end(), begin, end);
}



#endif
