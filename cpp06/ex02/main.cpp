# include <iostream>
# include <cstdlib>
# include <ctime>
# include <exception>
# include "Base.hpp"
# include "A.hpp"
# include "B.hpp"
# include "C.hpp"

Base* generate(void)
{
    static bool seeded = false;
    if (!seeded)
    {
        std::srand(std::time(NULL));
        seeded = true;
    }

    int random = std::rand() % 3;

    if (random == 0)
    {
        std::cout << "[Generated: A]" << std::endl;
        return new A();
    }
    else if (random == 1)
    {
        std::cout << "[Generated: B]" << std::endl;
        return new B();
    }
    else
    {
        std::cout << "[Generated: C]" << std::endl;
        return new C();
    }
}

void    identify(Base *p)
{
    if (p == NULL)
    {
        std::cout << "Null pointer!" << std::endl;
        return;
    }

    if (dynamic_cast<A*>(p))
    {
        std::cout << "A" << std::endl;
    }
    else if (dynamic_cast<B*>(p))
    {
        std::cout << "B" << std::endl;
    }
    else if (dynamic_cast<C*>(p))
    {
        std::cout << "C" << std::endl;
    }
    else
    {
        std::cout << "Unknown type" << std::endl;
    }
}

void    identify(Base &p)
{
    try
    {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
		return;
    }
    catch(std::exception& e) {}

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
		return;
    }
    catch(std::exception& e) {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
		return;
    }
    catch(std::exception& e) {}

	std::cout << "Unknown type" << std::endl;
}

int	main()
{
	std::cout << "=== Test 1: Pointer version ===" << std::endl;
	Base	*ptr1 = generate();
	std::cout << "Identified by pointer: ";
	identify(ptr1);
	delete ptr1;


	std::cout << "\n=== Test 2: Reference version ===" << std::endl;
	Base	*ptr2 = generate();
	std::cout << "Identified by reference: ";
	identify(*ptr2);
	delete ptr2;

	std::cout << "\n=== Test 3: Multiple tests ===" << std::endl;
	for (int i = 0; i < 5; i++)
	{
		std::cout << "\nTest " << i + 1 << ":" << std::endl;
		Base	*ptr = generate();
		std::cout << " Pointer: ";
		identify(ptr);
		std::cout << " Reference: ";
		identify(*ptr);
		delete ptr;
	}
}