#include "Lexer.h"

#include "Helper.hpp"

#include <sstream>

#pragma region Tokanization
std::string Tokenizer::getNextToken(std::string input, int& pos)
{
	while (Tokenizer::hasNext(input, pos) && isspace(input[pos]) && input[pos] != '\n')
		pos++;

	if (!Tokenizer::hasNext(input, pos))
		return "";

	int start = pos;

	if (input[pos] == '\n') {
		pos++;
		return "\\n";
	}

	if (Helper::vectorFind({ "|=", "^=", "<<=", ">>=" }, input.substr(pos, 3)))
	{
		std::string ret = input.substr(pos, 3);
		pos += 3;
		return ret;
	}

	if (Helper::vectorFind( { "&&", "||", "<<", ">>", "++", "--", "==", "!=", "<", ">", "<=", ">=", "<<", ">>", "+=", "-=", "*=", "/=", "%=", "&=" }, input.substr(pos, 2)))
	{
		std::string ret = input.substr(pos, 2);
		pos += 2;
		return ret;
	}

	if (isalnum(input[pos])) {
		while (Tokenizer::hasNext(input, pos) && (isalnum(input[pos]) || input[pos] == '_'))
			pos++;
	}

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
			if (Helper::vectorFind(conditions, tokens[i].value))
			{
				++i;
				curr.value += "=";
			}
		}

		newTokens.push_back(curr);
	}

	return newTokens;
}
#pragma endregion

#pragma region Classification

bool Lexer::isIdentifier(std::string value)
{
	value = Helper::stringTrim(value);

	if (value.empty())
		return false;

	if (Helper::vectorFind(keywords, value))
		return false;

	if (!std::isalpha(value[0]) && value[0] != '_')
		return false;

	for (size_t i = 1; i < value.size(); i++)
		if (!std::isalnum(value[i]) && value[i] != '_')
			return false;

	return true;
}

bool Lexer::isCalculation(std::string value)
{
	if (value.empty())
		return false;

	value = Helper::stringTrim(value);
	return Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value);
}

bool Lexer::isComparison(std::string value)
{
	value = Helper::stringTrim(value);
	return Helper::vectorFind(comparisonOperators, value);
}

bool Lexer::isType(std::string value)
{
	return !value.empty() && Helper::vectorFind(types, value);
}

bool Lexer::isKeyword(std::string value)
{
	return !value.empty() && Helper::vectorFind(keywords, value);
}

bool Lexer::isInt(std::string value)
{
	return !value.empty() && std::all_of(value.begin(), value.end(), ::isdigit);
}

bool Lexer::isFloat(std::string value)
{
	return !value.empty() && value.find_first_not_of("0123456789.-") == std::string::npos && value.find('.') != std::string::npos;
}

TokenType Lexer::getTokenType(const std::string& value)
{
	if (value == ";")
		return TokenType::Line_End;

	else if (value == "(")
		return TokenType::Open_Parentheses;

	else if (value == ")")
		return TokenType::Close_Parentheses;

	else if (value == "{")
		return TokenType::Open_Body;

	else if (value == "}")
		return TokenType::Close_Body;

	else if (Helper::vectorFind({ "while", "for" }, value))
		return TokenType::Loop;

	else if (Helper::vectorFind({ "if", "else if", "else" }, value))
		return TokenType::Condition;

	else if (value == "true" || value == "false")
		return TokenType::Bool;

	else if (Helper::vectorFind(assignmentOperators, value))
		return TokenType::Assignment;

	else if (Helper::vectorFind(types, value))
		return TokenType::Type;

	else if (Helper::vectorFind(keywords, value))
		return TokenType::Keyword;

	else if (Helper::vectorFind(arithmeticOperators, value))
		return TokenType::MathOp;

	else if (Helper::vectorFind(bitwiseOperators, value))
		return TokenType::BitOp;

	else if (Helper::vectorFind(logicalOperators, value))
		return TokenType::LogOP;

	else if (Helper::vectorFind(comparisonOperators, value))
		return TokenType::Comparison;

	else if (Helper::stringContains(value, '"'))
		return TokenType::String;

	else if (Lexer::isInt(value))
		return TokenType::Int;

	else if (Lexer::isFloat(value))
		return TokenType::Float;

	else if (Lexer::isIdentifier(value))
		return TokenType::Variable;

	return TokenType::Unknown;
}

std::vector<Token> Lexer::lexicalAnalize(std::string input)
{
	std::vector<Token> tokens = Tokenizer::tokenize(input);

	bool isCondition = false, isShort = false;
	int parentheses = 0, counter = 0;

	for (size_t i = 0; i < tokens.size(); i++)
	{
		tokens[i].generalType = Lexer::getTokenType(tokens[i].value);

		if (i + 1 < tokens.size() && tokens[i].value == "else" && tokens[i + 1].value == "if")
		{
			tokens[i].value += " " + tokens[i + 1].value;
			tokens.erase(tokens.begin() + i + 1);
		}

		if (Helper::vectorFind({ "for", "while", "if", "else if", "else" }, tokens[i].value))
		{
			counter++;
			isCondition = true;
		}

		if (counter && tokens[i].value == "(")
			parentheses++;

		if (counter && tokens[i].value == ")")
			parentheses--;

		if (counter && tokens[i].value == ")" && parentheses == 0)
		{
			isCondition = false;

			if (i + 2 < tokens.size() && tokens[i + 1].value == "\\n" && tokens[i + 2].value != "{")
				tokens.insert(tokens.begin() + i + 1, Token("{", TokenType::Open_Body));
			
			else if (i + 1 < tokens.size() && tokens[i + 1].value != "{")
				tokens.insert(tokens.begin() + i + 1, Token("{", TokenType::Open_Body));

			isShort = true;
		}

		if (isShort && tokens[i].value == ";" && !isCondition && !Helper::vectorFind({ "for", "while", "if", "else if", "else" }, tokens[i].value))
		{
			tokens.insert(tokens.begin() + i, counter, Token("}", TokenType::Close_Body));
			counter = 0;
		}

	}

	return tokens;
}

#pragma endregion
