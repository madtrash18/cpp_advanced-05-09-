/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 23:45:55 by djang             #+#    #+#             */
/*   Updated: 2025/11/03 23:45:57 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>

class PmergeMe
{
private:
	std::vector<size_t>	_generateJacobsthalSequence(size_t size);

	void	_mergeInsertSortVector(std::vector<int> &container);

	void	_mergeInsertSortDeque(std::deque<int> &container);

	void	_binaryInsertVector(std::vector<int> &sorted, int value, size_t maxPos);

	void	_binaryInsertDeque(std::deque<int> &sorted, int value, size_t maxPos);


public:
	PmergeMe();
	PmergeMe(const PmergeMe &other);
	PmergeMe &operator=(const PmergeMe &other);
	~PmergeMe();

	void	sortWithVector(std::vector<int> &vec);
	void	sortWithDeque(std::deque<int> &deq);
};




#endif
