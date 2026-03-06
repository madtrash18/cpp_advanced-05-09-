/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 23:46:00 by djang             #+#    #+#             */
/*   Updated: 2025/11/03 23:46:02 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "PmergeMe.hpp"
# include <iostream>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	(void)other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{

	}
	(void)other;
	return *this;
}

PmergeMe::~PmergeMe() {}


static size_t	jacobsthalNumber(size_t n)
{
	if (n == 0)
		return 0;
	if (n == 1)
		return 1;

	size_t a = 0, b = 1;

	for (size_t i = 2; i <= n; ++i)
	{
		size_t	temp = b;
		b = b + 2 * a;
		a = temp;
	}
	return b;
}


std::vector<size_t>	PmergeMe::_generateJacobsthalSequence(size_t size)
{
	std::vector<size_t>	sequence;

	if (size == 0)
		return sequence;
	
	size_t	k = 3;
	size_t	prev = 1;

	while (prev < size)
	{
		size_t	curr = jacobsthalNumber(k);

		size_t	start = (curr - 1 < size - 1) ? curr - 1 : size - 1;
		for (size_t i = start; i > prev - 1; --i)
		{
			sequence.push_back(i);
		}

		prev = curr;
		k++;
	}
	return sequence;
}

void	PmergeMe::_binaryInsertVector(std::vector<int> &sorted, int value, size_t maxPos)
{
	
	size_t	left = 0;
	size_t	right = (maxPos + 1 < sorted.size()) ? maxPos + 1 : sorted.size();

	while (left < right)
	{
		size_t	mid = left + (right - left) / 2;

		if (sorted[mid] < value)
		{
			left = mid + 1;
		}
		else
		{
			right = mid;
		}
	}
	sorted.insert(sorted.begin() + left, value);

}

void	PmergeMe::_mergeInsertSortVector(std::vector<int> &container)
{
	if (container.size() <= 1)
		return ;

	std::vector<std::pair<int, int> >	pairs;
	bool	hasStraggler = container.size() % 2 == 1;

	for (size_t i = 0; i + 1 < container.size(); i += 2)
	{
		int	a = container[i];
		int	b = container[i + 1];

		if (a > b)
		{
			pairs.push_back(std::make_pair(a, b));
		}
		else
		{
			pairs.push_back(std::make_pair(b, a));
		}
	}

	if (pairs.size() > 1)
	{
		std::vector<int>	largerValues;
		for (size_t i = 0; i < pairs.size(); ++i)
		{
			largerValues.push_back(pairs[i].first);
		}
		_mergeInsertSortVector(largerValues);

		std::vector<std::pair<int, int > > sortedPairs;
		std::vector<bool>	used(pairs.size(), false);

		for (size_t i = 0; i < largerValues.size(); ++i)
		{
			for (size_t j = 0; j < pairs.size(); ++j)
			{
				if (!used[j] && pairs[j].first == largerValues[i])
				{
					sortedPairs.push_back(pairs[j]);
					used[j] = true;
					break;
				}
			}
		}

		pairs = sortedPairs;
	}

	std::vector<int>	mainChain;
	std::vector<int>	pend;

	for (size_t i = 0; i < pairs.size(); ++i)
	{
		mainChain.push_back(pairs[i].first);
		pend.push_back(pairs[i].second);
	}

	std::vector<int>	result;
	result.push_back(pend[0]);
	result.insert(result.end(),mainChain.begin(),mainChain.end());

	if (pend.size() > 1)
	{
		std::vector<size_t>	insertionOrder = _generateJacobsthalSequence(pend.size());

		for (size_t	i = 0; i < insertionOrder.size(); ++i)
		{
			size_t	idx = insertionOrder[i];

			if (idx > 0 && idx < pend.size())
			{
				int	valueToInsert = pend[idx];

				int	correspondingMain = mainChain[idx];
				size_t	maxSearchPos = 0;

				for (size_t	j = 0; j < result.size(); ++j)
				{
					if (result[j] == correspondingMain)
					{
						maxSearchPos = j - 1;
						break;
					}
				}

				_binaryInsertVector(result, valueToInsert, maxSearchPos);
			}			
		}
	}


	if (hasStraggler)
	{
		int	straggler = container[container.size() - 1];
		_binaryInsertVector(result, straggler, result.size() - 1);
	}

	container = result;
}

void	PmergeMe::_binaryInsertDeque(std::deque<int> &sorted, int value, size_t maxPos)
{
	size_t	left = 0;
	size_t	right = (maxPos + 1 < sorted.size()) ? maxPos + 1 : sorted.size();

	while (left < right)
	{
		size_t	mid = left + (right - left) / 2;

		if (sorted[mid] < value)
		{
			left = mid + 1;
		}
		else
		{
			right = mid;
		}
	}

	sorted.insert(sorted.begin() + left, value);
}

void	PmergeMe::_mergeInsertSortDeque(std::deque<int> &container)
{
	if (container.size() <= 1)
		return ;

	std::vector<std::pair<int, int> >	pairs;
	bool	hasStraggler = container.size() % 2 == 1;

	for (size_t i = 0; i + 1 < container.size(); i += 2)
	{
		int	a = container[i];
		int	b = container[i + 1];

		if (a > b)
		{
			pairs.push_back(std::make_pair(a, b));
		}
		else
		{
			pairs.push_back(std::make_pair(b, a));
		}
	}

	if (pairs.size() > 1)
	{
		std::deque<int>	largerValue;
		for (size_t i = 0; i < pairs.size(); ++i)
		{
			largerValue.push_back(pairs[i].first);
		}

		_mergeInsertSortDeque(largerValue);

		std::vector<std::pair<int, int> >	sortedPairs;
		std::vector<bool>	used(pairs.size(), false);

		for (size_t i = 0; i < largerValue.size(); ++i)
		{
			for (size_t j = 0; j < pairs.size(); ++j)
			{
				if (!used[j] && pairs[j].first == largerValue[i])
				{
					sortedPairs.push_back(pairs[j]);
					used[j] = true;
					break;
				}
			}
		}

		pairs = sortedPairs;
	}

	std::deque<int>	mainChain;
	std::deque<int>	pend;

	for (size_t i = 0; i < pairs.size(); ++i)
	{
		mainChain.push_back(pairs[i].first);
		pend.push_back(pairs[i].second);
	}

	std::deque<int>	result;
	result.push_back(pend[0]);
	result.insert(result.end(), mainChain.begin(), mainChain.end());

	if (pend.size() > 1)
	{
		std::vector<size_t>	insertionOrder = _generateJacobsthalSequence(pend.size());

		for (size_t i = 0; i < insertionOrder.size(); ++i)
		{
			size_t	idx = insertionOrder[i];

			if (idx > 0 && idx < pend.size())
			{
				int	valueToInsert = pend[idx];
				int	correspondingMain = mainChain[idx];
				size_t	maxSearchPos = 0;

				for (size_t j = 0; j < result.size(); ++j)
				{
					if (result[j] == correspondingMain)
					{
						maxSearchPos = j - 1;
						break;
					}
				}

				_binaryInsertDeque(result, valueToInsert, maxSearchPos);
			}
		}
	}

	if (hasStraggler)
	{
		int	straggler = container[container.size() - 1];
		_binaryInsertDeque(result, straggler, result.size() - 1);
	}

	container = result;

}


void	PmergeMe::sortWithVector(std::vector<int> &vec)
{
	_mergeInsertSortVector(vec);
}

void	PmergeMe::sortWithDeque(std::deque<int>	&deq)
{
	_mergeInsertSortDeque(deq);
}