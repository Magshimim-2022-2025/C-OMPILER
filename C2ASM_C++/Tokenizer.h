#pragma once

#include <string>

#include "Tokens.hpp"

// A class which represents the tokenization stage in colpilation process.
class Tokenizer
{
	public:
		/*
			This function checks if there is another token after the current.
			@param input - The file's content.
			@param pos - The current position.
			@return true / false.
		*/
		static bool hasNext(std::string input, int pos) { return pos < input.length(); }

		/*
			This function returns the next token if exists.
			@param input - The file's content.
			@param pos - The current position.
			@return The next token / "".
		*/
		static std::string getNextToken(std::string& input, int& pos);

		/*
			This function returns all tokens inside a file.
			@param input - The file's content.
			@return A vector of all tokens in file.
		*/
		static std::vector<Token> tokenize(std::string input);
};

