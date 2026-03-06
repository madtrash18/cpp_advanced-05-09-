# include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter& other) { (void)other; }
ScalarConverter&	ScalarConverter::operator=(const ScalarConverter& other)
{
	(void)other;
	return *this;
}
ScalarConverter::~ScalarConverter() {}

bool	ScalarConverter::isPseudoLiteral(const std::string& literal)
{
	return (literal == "nan" || literal == "nanf" || 
	literal == "+inf" || literal == "-inf" || 
	literal == "+inff" || literal == "-inff" ||
	literal == "inf" || literal == "inff");

}

bool	ScalarConverter::isChar(const std::string& literal)
{
	if (literal.length() == 1 && !std::isdigit(literal[0]))
		return true;
	return false;
}

bool	ScalarConverter::isInt(const std::string& literal)
{
	if (literal.empty())
		return false;

	size_t	i = 0;

	if (literal[i] == '+' || literal[i] == '-')
		i++;
	
	if (i >= literal.length())
		return false;
	
	while (i < literal.length())
	{
		if (!std::isdigit(literal[i]))
			return false;
		i++;
	}
	return true;
}

bool	ScalarConverter::isFloat(const std::string& literal)
{
	if (literal.empty() || literal[literal.length() -1] != 'f')
		return false;

	if (isPseudoLiteral(literal))
		return true;

	size_t	dot_pos = literal.find('.');
	if (dot_pos == std::string::npos)
		return false;

	for (size_t i = 0; i < literal.length() -1; i++)
	{
		if (!std::isdigit(literal[i]) && literal[i] != '.' && 
			literal[i] != '+' && literal[i] != '-')
			return false;
	}
	return true;
}

bool	ScalarConverter::isDouble(const std::string& literal)
{
	if (literal.empty())
		return false;
	
	if (isPseudoLiteral(literal))
		return true;

	size_t	dot_pos = literal.find('.');
	if (dot_pos == std::string::npos)
		return false;

	for (size_t i = 0; i < literal.length(); i++)
	{
		if (!std::isdigit(literal[i]) && literal[i] != '.' && 
			literal[i] != '+' && literal[i] != '-')
			return false;
	}
	return true;
}

ScalarConverter::Type ScalarConverter::detectType(const std::string& literal)
{
	if (isPseudoLiteral(literal))
	{
		if (literal == "nanf" || literal == "+inff" || 
			literal == "-inff" || literal == "inff")
			return FLOAT;
		return DOUBLE;
	}
	if (isChar(literal))
		return CHAR;
	if (isFloat(literal))
		return FLOAT;
	if (isDouble(literal))
		return DOUBLE;
	if (isInt(literal))
		return INT;
	return INVALID;
}

void	ScalarConverter::printChar(double value, bool impossible)
{
	std::cout << "char: ";

	if (impossible || std::isnan(value) || std:: isinf(value))
	{
		std::cout << "impossible" <<std::endl;
		return;
	}

	int	intValue = static_cast<int>(value);

	if (intValue < 0 || intValue > 127)
	{
		std::cout << "impossible" << std::endl;
		return;
	}

	if (intValue < 32 || intValue > 126)
	{
		std::cout << "Non displayable" << std::endl;
		return;
	}

	std::cout << "'" << static_cast<char>(intValue) << "'" << std::endl;
}

void	ScalarConverter::printInt(double value, bool impossible)
{
	std::cout << "int: ";

	if (impossible || std::isnan(value) || std::isinf(value))
	{
		std::cout << "impossible" << std::endl;
		return;
	}

	if (value > std::numeric_limits<int>::max() || 
		value < std::numeric_limits<int>::min())
	{
		std::cout << "impossible" << std::endl;
		return;
	}

	std::cout << static_cast<int>(value) << std::endl;
}

void	ScalarConverter::printFloat(double value)
{
	std::cout << "float: ";

	float floatValue = static_cast<float>(value);

	if (std::isnan(floatValue))
	{
		std::cout << "nanf" << std::endl;
		return;
	}
	if (std::isinf(floatValue))
	{
		if (floatValue > 0)
			std::cout << "+inff" << std::endl;
		else
			std::cout << "-inff" << std::endl;
		return;
	}
	std::cout << std::fixed << std::setprecision(1) << floatValue << "f" << std::endl;
}

void	ScalarConverter::printDouble(double value)
{
	std::cout << "double: ";

	if (std::isnan(value))
	{
		std::cout << "nan" << std::endl;
		return;
	}

	if (std::isinf(value))
	{
		if (value > 0)
			std::cout << "+inf" << std::endl;
		else
			std::cout << "-inf" << std::endl;
		return;
	}

	std::cout << std::fixed << std::setprecision(1) << value << std::endl;
}

void	ScalarConverter::convert(const std::string& literal)
{
	Type type = detectType(literal);

	if (type == INVALID)
	{
		std::cout << "Error: Invalid input" << std::endl;
		return ;
	}

	double	value = 0.0;
	bool	impossible = false;

	switch (type)
	{
		case CHAR:
			value = static_cast<double>(literal[0]);
			break;
	
		case INT:
		{
			errno = 0;
			char	*end;
			long	temp = std::strtol(literal.c_str(), &end, 10);

			if (errno == ERANGE || temp > std::numeric_limits<int>::max() ||
				temp < std::numeric_limits<int>::min())
				{
					impossible = true;
				}
			value = static_cast<double>(temp);
			break;
		}
		case FLOAT:
		{
			if (literal == "nanf")
			{
				value = std::numeric_limits<double>::quiet_NaN();
			}
			else if (literal == "+inff" || literal == "inff")
			{
				value = std::numeric_limits<double>::infinity();
			}
			else if (literal == "-inff")
			{
				value = -std::numeric_limits<double>::infinity();
			}
			else
			{
				value = std::strtod(literal.c_str(), NULL);
			}
			break;
		}
		case DOUBLE:
		{
			if (literal == "nan")
			{
				value = std::numeric_limits<double>::quiet_NaN();
			}
			else if (literal == "+inf" || literal == "inf")
			{
				value = std::numeric_limits<double>::infinity();
			}
			else if (literal == "-inf")
			{
				value = -std::numeric_limits<double>::infinity();
			}
			else
			{
				value = std::strtod(literal.c_str(), NULL);
			}
			break;
		}
		default:
			break;
	}

	printChar(value, impossible);
	printInt(value, impossible);
	printFloat(value);
	printDouble(value);
}