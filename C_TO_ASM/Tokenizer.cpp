#include "Tokenizer.h"
#include "Globals.hpp"

std::deque<Token> Tokenizer::tokenize(const std::string& input)
{
	size_t pos = 0;
	size_t line = 0;

	std::deque<std::string> words;
	std::istringstream stream(input);
	std::string word;

	while (stream >> word)
		words.push_back(word);

	std::deque<Token> tokens;

	while (hasNext(input, pos))
	{
		std::string tkn = getNextToken(input, pos);

		if (tkn == "\\n")
			line++;

		if (!tkn.empty() && tkn != "\\n")
			tokens.emplace_back(tkn, line);
	}

	std::deque<std::string> conditions = { "!", "<", ">", "=" };
	std::deque<Token> newTokens;

	for (size_t i = 0; i < tokens.size(); ++i)
	{
		Token curr = tokens[i];

		if (i < tokens.size() - 1 && tokens[i + 1].is("="))
		{
			if (Helper::vectorFind(conditions, tokens[i].value))
			{
				++i;
				curr.value += "=";
			}
		}

		if (i + 1 < tokens.size() && tokens[i].is("else") && tokens[i + 1].is("if"))
		{
			tokens.erase(tokens.begin() + static_cast<long long>(i) + 1);
			curr.value = "else if";
		}

		if (tokens[i].is("?"))
			handleTernary(tokens, i);

		newTokens.push_back(curr);
	}

	return newTokens;
}

std::string Tokenizer::getNextToken(const std::string &input, size_t& pos)
{
	while (hasNext(input, pos) && isspace(input[pos]) && input[pos] != '\n')
		pos++;

	if (!hasNext(input, pos))
		return "";

	const size_t start = pos;

	if (input[pos] == '\n') {
		pos++;
		return "\\n";
	}

	else if (Helper::vectorFind({ "<<=", ">>=" }, input.substr(pos, 3)))
	{
		std::string ret = input.substr(pos, 3);
		pos += 3;
		return ret;
	}

	else if (Helper::vectorFind({ "&&", "||", "<<", ">>", "++", "--", "==", "!=", "<", ">", "<=", ">=", "<<", ">>", "+=", "-=", "*=", "/=", "%=", "&=",  }, input.substr(pos, 2)))
	{
		std::string ret = input.substr(pos, 2);
		pos += 2;
		return ret;
	}

	else if (isalnum(input[pos]))
		while (hasNext(input, pos) && (isalnum(input[pos]) || input[pos] == '_'))
			pos++;

	else if (input[pos] == '"')
	{
		pos++;

		while (hasNext(input, pos) && input[pos] != '"')
			pos++;

		if (hasNext(input, pos))
			pos++;
	}

	else
		pos++;

	return input.substr(start, pos - start);
}

void Tokenizer::handleTernary(std::deque<Token>& tokens, size_t i)
{
	size_t dividors = 0;

	size_t j = 0;
	for (j = i + 1; j < tokens.size(); j++)
	{
		if (tokens[j].is("?"))
			dividors--;

		if (tokens[j].is(":"))
			dividors++;

		if (dividors == 1)
			break;
	}

	if (j >= tokens.size())
		throw std::runtime_error("Couldn't find ternary dividor which matches your code!");

	size_t lineEnd = 0;
	for (lineEnd = j; lineEnd < tokens.size(); lineEnd++)
		if (tokens[lineEnd].is(";"))
			break;

	lineEnd++;

	tokens.insert(tokens.begin() + lineEnd - 1, Token(")", tokens[i].line, Close_Parentheses));
	tokens.insert(tokens.begin() + j + 1, Token("(", tokens[i].line, Open_Parentheses));
	tokens.insert(tokens.begin() + j, Token(")", tokens[i].line, Close_Parentheses));
	tokens.insert(tokens.begin() + i + 1, Token("(", tokens[i].line, Open_Parentheses));
}
