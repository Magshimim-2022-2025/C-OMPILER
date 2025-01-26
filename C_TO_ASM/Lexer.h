#pragma once
#include "Globals.hpp"

class Lexer
{
	public:
		static std::deque<Token> lexicalAnalyze(std::deque<Token> tokens);
		static TokenType getTokenType(const std::string& value);

	private:
		static bool isIdentifier(std::string value);
		static bool isType(const std::string& value);
		static bool isKeyword(const std::string& value);
		static bool isInt(std::string value);
		static bool isFloat(const std::string& value);
		static bool isBool(const std::string& value);
		static bool isCalculation(const std::string& value);
		static bool isComparison(const std::string& value);

		static void handleValues(std::deque<Token>& tokens, size_t i);
		static void handleElseIf(std::deque<Token>& tokens, size_t i);
		static void handleShort(std::deque<Token>& tokens, size_t i);

};

