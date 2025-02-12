#pragma once
#include "Tokens.hpp"

/// <summary>
/// A class which represents the tokenization stage
/// </summary>
class Tokenizer
{
	public:
		/// <summary>
		/// A function which creates a list of tokens which represents the input file.
		/// </summary>
		/// <param name="input">The data if the input file</param>
		static void tokenize ( const std::string& input );

	private:
		/// <summary>
		/// A function which checks whether there is a token after the given position.
		/// </summary>
		/// <param name="input">The data if the input file</param>
		/// <param name="pos">The current position</param>
		/// <returns>Whether there is a token after the given position</returns>
		static bool hasNext ( const std::string& input, const size_t pos ) { return pos < input.length (); }

		/// <summary>
		/// A function which returns the next token.
		/// </summary>
		/// <param name="input">The data of the input file</param>
		/// <param name="pos">The current position</param>
		/// <returns>The next token</returns>
		static std::string getNextToken ( const std::string& input, size_t& pos );

		/// <summary>
		/// A function which creates a token list which represents the simplest way of the input file.
		/// </summary>
		/// <param name="input">The data of the input file</param>
		static void getTokens ( const std::string& input );
};
