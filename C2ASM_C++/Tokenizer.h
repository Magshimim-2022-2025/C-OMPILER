#pragma once

#include <string>

#include "Tokens.hpp"

class Tokenizer
{
	private:
		std::string _input = "";
		int _pos = 0;

	public:
		Tokenizer(std::string input) : _input(input), _pos(0) {}
		
		bool hasNext(void) { return this->_pos < _input.length(); }

		std::string getNextToken(void);
		std::vector<Token> tokenize(void);
};

