/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Span.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/31 21:25:21 by djang             #+#    #+#             */
/*   Updated: 2025/10/31 21:25:22 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "Span.hpp"

Span::Span() : _maxSize(0) {}

Span::Span(unsigned int N) : _maxSize(N)
{
	_numbers.reserve(N);
}

Span::Span(const Span &other) : _maxSize(other._maxSize), _numbers(other._numbers) {}

Span &Span::operator=(const Span &other)
{
	if (this != &other)
	{
		_maxSize = other._maxSize;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span() {}

void	Span::addNumber(int number)
{
	if (_numbers.size() >= _maxSize)
	{
		throw SpanFullException();
	}
	_numbers.push_back(number);
}

int	Span::shortestSpan() const
{
	if (_numbers.size() < 2)
	{
		throw NoSpanException();
	}

	std::vector<int> sorted = _numbers;
	std::sort(sorted.begin(), sorted.end());

	int	minSpan = std::numeric_limits<int>::max();

	for (size_t i = 0; i < sorted.size() - 1; ++i)
	{
		int	span = sorted[i + 1] - sorted[i];
		if (span < minSpan)
		{
			minSpan = span;
		}
	}

	return minSpan;

}

int	Span::longestSpan() const
{
	if (_numbers.size() < 2)
	{
		throw NoSpanException();
	}
	std::vector<int>::const_iterator minIt =
		std::min_element(_numbers.begin(), _numbers.end());
	std::vector<int>::const_iterator maxIt =
		std::max_element(_numbers.begin(), _numbers.end());

	return *maxIt - *minIt;

}

unsigned int	Span::getSize() const
{
	return _numbers.size();
}

unsigned int	Span::getMaxSize() const
{
	return _maxSize;
}

const char* Span::SpanFullException::what() const throw()
{
	return "Error: Span is full, cannot add more numbers";
}

const char* Span::NoSpanException::what() const throw()
{
	return "Error: Cannot calculate span (need at least 2 numbers)";
}

