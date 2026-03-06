/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 02:10:36 by djang             #+#    #+#             */
/*   Updated: 2025/11/01 02:10:37 by djang            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


# include <iostream>
# include <list>
# include <algorithm>
# include "MutantStack.hpp"

void	printTestHeader(const std::string &testName)
{
	std::cout << "\n=============================================" << std::endl;
	std::cout << testName << std::endl;
	std::cout << "=============================================" << std::endl;
}

int	main()
{
	std::cout << "=== Ex 02 : Mutated abomination ===" << std::endl;

	printTestHeader("Test 1: Subject Example (MutantStack)");
	{
		MutantStack<int>	mstack;

		mstack.push(5);
		mstack.push(17);

		std::cout << "top(): " << mstack.top() << std::endl;

		mstack.pop();

		std::cout << "size(): " << mstack.size() << std::endl;

		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		mstack.push(0);

		std::cout << "\nIterating through MutantStack:" << std::endl;
		MutantStack<int>::iterator	it = mstack.begin();
		MutantStack<int>::iterator	ite = mstack.end();

		++it;
		--it;

		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}

		std::cout << "\nConversion to std::stack" << std::endl;
		std::stack<int> s(mstack);
		std::cout << "std:: stack size: " << s.size() << std::endl;
		
	}

	printTestHeader("Test 2: Comparison with std::list");
	{
		std::cout << "--- std::list ---" << std::endl;
		std::list<int>	lst;

		lst.push_back(5);
		lst.push_back(17);

		std::cout << "back(): " << lst.back() << std::endl;

		lst.pop_back();

		std::cout << "size(): " << lst.size() << std::endl;

		lst.push_back(3);
		lst.push_back(5);
		lst.push_back(737);
		lst.push_back(0);

		std::cout << "Iterating:" << std::endl;
		std::list<int>::iterator	it = lst.begin();
		std::list<int>::iterator	ite = lst.end();

		++it;
		--it;

		while (it != ite)
		{
			std::cout << *it << std::endl;
			++it;
		}

		std::cout << "\n--- MutantStack ---" << std::endl;

		MutantStack<int>	mstack;

		mstack.push(5);
		mstack.push(17);

		std::cout << "top(): " << mstack.top() << std::endl;

		mstack.pop();

		std::cout << "size(): " << mstack.size() << std::endl;

		mstack.push(3);
		mstack.push(5);
		mstack.push(737);
		mstack.push(0);

		std::cout << "Iterating: " << std::endl;
		MutantStack<int>::iterator	it2 = mstack.begin();
		MutantStack<int>::iterator	ite2 = mstack.end();

		++it2;
		--it2;

		while (it2 != ite2)
		{
			std::cout << *it2 << std::endl;
			++it2;
		}

		std::cout << "\n Both outputs should be identical!" << std::endl;
	}

	printTestHeader("Test 3: Copy constructor and Assignment");
	{
		MutantStack<int>	original;

		original.push(1);
		original.push(2);
		original.push(3);

		MutantStack<int>	copy1(original);

		std::cout << "Original size: " << original.size() << std::endl;
		std::cout << "Copy1 size: " << copy1.size() << std::endl;

		MutantStack<int>	copy2;
		copy2 = original;

		std::cout << "Copy2 size: " << copy2.size() << std::endl;

		copy1.push(4);

		std::cout << "\nAfter pushing 4 to copy1:" << std::endl;
		std::cout << "Original size: " << original.size() << std::endl;
		std::cout << "Copy1 size: " << copy1.size() << std::endl;

		std::cout << "\nOriginal content:" << std::endl;
		for (MutantStack<int>::iterator it = original.begin(); it != original.end(); ++it)
		{
			std::cout << *it << " ";
		}
		std::cout << std::endl;

		std::cout << "\nCopy1 content:" << std::endl;
		for (MutantStack<int>::iterator it = copy1.begin(); it != copy1.end(); ++it)
		{
			std::cout << *it << " ";
		}
		std::cout << std::endl;
	}

	printTestHeader("Test 4: Empty Stack");
	{
		MutantStack<int>	empty;

		std::cout << "Empty stack size: " << empty.size() << std::endl;
		std::cout << "Is empty: " << (empty.empty() ? "yes" : "no") << std::endl;

		std::cout << "Iterator range: " << std::endl;
		for (MutantStack<int>::iterator it = empty.begin(); it != empty.end(); ++it)
		{
			std::cout << *it << std::endl;
		}
		std::cout << "(nothing printed - expected)" << std::endl;
	}

	printTestHeader("Test 5: Different Data Types");
	{
		std::cout << "--- MutantStack<std::string> ---" << std::endl;
		MutantStack<std::string>	strStack;

		strStack.push("Hello");
		strStack.push("World");
		strStack.push("42");

		for (MutantStack<std::string>::iterator it = strStack.begin(); it != strStack.end(); ++it)
		{
			std::cout << *it << std::endl;
		}

		std::cout << "\n--- MutantStack<double> ---" << std::endl;
		MutantStack<double>	doubleStack;

		doubleStack.push(3.14);
		doubleStack.push(2.71);
		doubleStack.push(1.41);

		for (MutantStack<double>::iterator it = doubleStack.begin(); it != doubleStack.end(); ++it)
		{
			std::cout << *it << std::endl;
		}

	}

	printTestHeader("Test 6: Reverse Iterators (Bonus)");
	{

		MutantStack<int>	mstack;

		mstack.push(1);
		mstack.push(2);
		mstack.push(3);
		mstack.push(4);
		mstack.push(5);

		std::cout << "Forward iteration:" << std::endl;
		for (MutantStack<int>::iterator it = mstack.begin(); it != mstack.end(); ++it)
		{
			std::cout << *it << " ";
		}
		std::cout << std::endl;

		std::cout << "Reverse iteration:" << std::endl;
		for(MutantStack<int>::reverse_iterator it = mstack.rbegin(); it != mstack.rend(); ++it)
		{
			std::cout << *it << " ";
		}
		std::cout << std::endl;

	}

	printTestHeader("Test 7: Large Stack (1000 elements)");
	{
		MutantStack<int>	large;

		for (int i = 0; i < 1000; ++i)
		{
			large.push(i);
		}

		std::cout << "Size: " << large.size() << std::endl;
		std::cout << "Top: " << large.top() << std::endl;

		int count = 0;
		for (MutantStack<int>::iterator it = large.begin(); it != large.end(); ++it)
		{
			++count;
		}
		std::cout << "Elements counted via iterator: " << count << std::endl;
	}

	printTestHeader("Test 8: STL Algorithms");
	{
		MutantStack<int>	mstack;

		mstack.push(5);
		mstack.push(2);
		mstack.push(8);
		mstack.push(1);
		mstack.push(9);

		std::cout << "Original:" << std::endl;
		for (MutantStack<int>::iterator it = mstack.begin(); it != mstack.end(); ++it)
		{
			std::cout << *it << " ";
		}
		std::cout << std::endl;

		MutantStack<int>::iterator found = std::find(mstack.begin(), mstack.end(), 8);

		if (found != mstack.end())
		{
			std::cout << "Found 8 at position: " << std::distance(mstack.begin(), found) << std::endl;
		}

		int	count = std::count(mstack.begin(), mstack.end(), 2);
		std::cout << "Count of 2: " << count << std::endl;
	}
	
	std::cout << "\n=============================================" << std::endl;
	std::cout << "All tests finished!" << std::endl;

}