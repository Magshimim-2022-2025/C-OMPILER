#pragma once
#include "Globals.hpp"

class Lexer
{
	public:
		static std::deque<Token> lexicalAnalize(std::deque<Token> tokens);
		static std::string generateFileFromTokens(std::deque<Token> tokens);
		static TokenType getTokenType(const std::string& value);

	private:
		static bool isIdentifier(std::string value);
		static bool isType(std::string value);
		static bool isKeyword(std::string value);
		static bool isInt(std::string value);
		static bool isFloat(std::string value);
		static bool isBool(std::string value);
		static bool isCalculation(std::string value);
		static bool isComparison(std::string value);

		static void handleValues(std::deque<Token>& tokens, size_t i);
		static void handleElseIf(std::deque<Token>& tokens, size_t i);
		static void handleShort(std::deque<Token>& tokens, size_t i);
};

