#pragma once

#include <string>

#include "Tokens.hpp"

class Tokenizer
{
	public:
		
		static bool hasNext(std::string input, int pos) { return pos < input.length(); }

		static std::string getNextToken(std::string& input, int& pos);
		static std::vector<Token> tokenize(std::string input);
};

