#pragma once
#include "Tokens.hpp"

class Tokenizer
{
	public:
		static std::deque<Token> tokenize(std::string input);

	private:
		static bool hasNext(std::string input, size_t pos) { return pos < input.length(); }
		static std::string getNextToken(std::string input, size_t& pos);
};