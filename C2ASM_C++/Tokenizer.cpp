#include "Tokenizer.h"

#include <sstream>

std::string Tokenizer::getNextToken(std::string& input, int& pos)
{
	while (Tokenizer::hasNext(input, pos) && isspace(input[pos]))
		pos++;

	if (!Tokenizer::hasNext(input, pos))
		return "";

	int start = pos;

	if (isalnum(input[pos]))
		while (Tokenizer::hasNext(input, pos) && (isalnum(input[pos]) || input[pos] == '_'))
			pos++;

	else if (input[pos] == '"')
	{
		pos++;

		while (Tokenizer::hasNext(input, pos) && input[pos] != '"')
			pos++;

		if (Tokenizer::hasNext(input, pos))
			pos++;
	}

	else
		pos++;

	return input.substr(start, pos - start);
}

std::vector<Token> Tokenizer::tokenize(std::string input)
{
	int pos = 0;

	std::vector<std::string> words;
	std::istringstream stream(input);
	std::string word;

	while (stream >> word)
		words.push_back(word);

	std::vector<Token> tokens;

	while (Tokenizer::hasNext(input, pos))
	{
		auto tkn = Tokenizer::getNextToken(input, pos);

		if (tkn != "")
			tokens.emplace_back(Token(tkn));
	}

	std::vector<std::string> conditions = { "!", "<", ">", "=" };
	std::vector<Token> newTokens;

	for (size_t i = 0; i < tokens.size(); ++i)
	{
		Token curr = tokens[i];

		if (i < tokens.size() - 1 && tokens[i + 1].value == "=")
		{
			if (std::find(conditions.begin(), conditions.end(), tokens[i].value) != conditions.end())
			{
				++i;
				curr.value += "=";
			}
		}

		newTokens.push_back(curr);
	}

	return newTokens;
}