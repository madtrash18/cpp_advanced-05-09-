#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

# include <string>
# include <iostream>
# include <cstdlib>
# include <cerrno>
# include <cmath>
# include <limits>
# include <iomanip>

class ScalarConverter
{
private:
	ScalarConverter();
	ScalarConverter(const ScalarConverter& ohter);
	ScalarConverter& operator=(const ScalarConverter& other);
	~ScalarConverter();

	enum Type {
		CHAR,
		INT,
		FLOAT,
		DOUBLE,
		INVALID
	};

	static Type	detectType(const std::string& literal);
	static bool	isChar(const std::string& literal);
	static bool	isInt(const std::string& literal);
	static bool	isFloat(const std::string& literal);
	static bool	isDouble(const std::string& literal);
	static bool	isPseudoLiteral(const std::string& literal);

	static void printChar(double value, bool impossible);
	static void printInt(double value, bool impossible);
	static void	printFloat(double value);
	static void	printDouble(double value);

public:
	static void	convert(const std::string& literal);
};






#endif