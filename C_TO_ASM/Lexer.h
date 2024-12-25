#pragma once
#include "Globals.hpp"

class Lexer
{
	public:
		static std::deque<Token> lexicalAnalize(std::deque<Token> tokens);

	private:
		static TokenType getTokenType(const std::string& value);

		static bool isIdentifier(std::string value);
		static bool isType(std::string value);
		static bool isKeyword(std::string value);
		static bool isInt(std::string value);
		static bool isFloat(std::string value);
		static bool isCalculation(std::string value);
		static bool isComparison(std::string value);
};

