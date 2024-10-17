#include "Lexer.h"
#include "Helper.hpp"

bool Lexer::isIdentifer(std::string value)
{
	value = Helper::stringTrim(value);

	if (value.empty())
		return false;

	if (!Helper::vectorFind(keywords, value))
		return false;

	if (!std::isalpha(value[0]) && value[0] != '_')
		return false;

	for (size_t i = 1; i < value.size(); i++)
		if (!std::isalnum(value[i]) && value[i] != '_')
			return false;

	return true;
}

bool Lexer::isKeyword(std::string value)
{
	return !value.empty() && Helper::vectorFind(keywords, value);
}

bool Lexer::isNumeric(std::string value)
{
	if (value.empty())
		return false;

	for (char c : value)
		if (!isdigit(c))
			return false;

	return true;
}

bool Lexer::isCalculation(std::string value)
{
	if (value.empty())
		return false;

	return Lexer::isArthimeticOperator(value);
}

bool Lexer::isArthimeticOperator(std::string value)
{
	value = Helper::stringTrim(value);
	return Helper::vectorFind(arithmeticOperators, value);
}

bool Lexer::isComparison(std::string value)
{
	value = Helper::stringTrim(value);
	return Helper::vectorFind(comparisonOperators, value);
}

TokenType Lexer::getComparisonType(std::string value)
{
	if (value == "==")
		return TokenType::Equal;

	if (value == "!=")
		return TokenType::NotEqual;

	if (value == ">")
		return TokenType::GreaterThan;

	if (value == ">=")
		return TokenType::GreaterThanOrEqual;

	if (value == "<")
		return TokenType::LessThan;

	if (value == "<=")
		return TokenType::LessThanOrEqual;
}