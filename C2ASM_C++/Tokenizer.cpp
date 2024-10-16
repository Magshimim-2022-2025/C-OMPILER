#include "Tokenizer.h"

#include <sstream>

std::string Tokenizer::getNextToken(void)
{
	while (this->hasNext() && isspace(this->_input[this->_pos]))
		this->_pos++;

	if (!this->hasNext())
		return "";

	int start = this->_pos;

	if (isalnum(this->_input[this->_pos]))
		while (this->hasNext() && (isalnum(this->_input[this->_pos]) || this->_input[this->_pos] == '_'))
			this->_pos++;

	else if (this->_input[this->_pos] == '"')
	{
		this->_pos++;

		while (this->hasNext() && this->_input[this->_pos] != '"')
			this->_pos++;

		if (this->hasNext())
			this->_pos++;
	}

	else
		this->_pos++;

	return this->_input.substr(start, this->_pos - start);
}

std::vector<Token> Tokenizer::tokenize(void)
{
	std::vector<std::string> words;
	std::istringstream stream(this->_input);
	std::string word;

	while (stream >> word)
		words.push_back(word);

	std::vector<Token> tokens;

	while (this->hasNext())
	{
		auto tkn = this->getNextToken();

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