#pragma once
#include "Tokens.hpp"

class Tokenizer
{
	public:
		static std::deque<Token> tokenize(const std::string& input);

	private:
		static bool hasNext(const std::string &input, size_t pos) { return pos < input.length(); }
		static std::string getNextToken(const std::string &input, size_t& pos);
		static void handleTernary(std::deque<Token>& tokens, size_t i);
};