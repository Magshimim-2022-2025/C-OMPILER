#include "Tokenizer.h"
#include "Globals.hpp"

void Tokenizer::tokenize ( const std::string& input )
{
	getTokens ( input );

	for ( size_t i = 0; i < tokens.size (); ++i )
	{
		if ( i + 1 < tokens.size () && tokens[i].is ( "else" ) && tokens[i + 1].is ( "if" ) )
		{
			tokens.erase ( tokens.begin () + static_cast<long long> (i) + 1 );
			tokens[i].value = "else if";
		}
	}
}

std::string Tokenizer::getNextToken ( const std::string& input, size_t& pos )
{
	while ( hasNext ( input, pos ) && isspace ( input[pos] ) && input[pos] != '\n' )
		pos++;

	if ( !hasNext ( input, pos ) )
		return "";

	const size_t start = pos;

	if ( input[pos] == '\n' )
	{
		pos++;
		return "\\n";
	}

	else if ( Helper::vectorFind ( { "<<=", ">>=" }, input.substr ( pos, 3 ) ) )
	{
		std::string ret = input.substr ( pos, 3 );
		pos += 3;
		return ret;
	}

	else if ( Helper::vectorFind ( { "&&", "||", "<<", ">>", "++", "--", "==", "!=", "<", ">", "<=", ">=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=" }, input.substr ( pos, 2 ) ) )
	{
		std::string ret = input.substr ( pos, 2 );
		pos += 2;
		return ret;
	}

	else if ( isalnum ( input[pos] ) )
		while ( hasNext ( input, pos ) && ( isalnum ( input[pos] ) || input[pos] == '_' ) )
			pos++;

	else if ( input[pos] == '"' )
	{
		pos++;

		while ( hasNext ( input, pos ) && input[pos] != '"' )
			pos++;

		if ( hasNext ( input, pos ) )
			pos++;
	}

	else
		pos++;

	return input.substr ( start, pos - start );
}

void Tokenizer::getTokens ( const std::string& input )
{
	size_t pos = 0;
	size_t line = 0;

	std::deque<std::string> words = Helper::wordsInString ( input );

	while ( hasNext ( input, pos ) )
	{
		std::string value = getNextToken ( input, pos );

		if ( value == "\\n" )
			line++;

		else if ( !value.empty () )
			tokens.emplace_back ( value, line );
	}
}
