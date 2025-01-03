#include "Lexer.h"

std::deque<Token> Lexer::lexicalAnalize(std::deque<Token> tokens)
{
	Globals::line = 0;
	bool isCondition = false;
	int parentheses = 0, counter = 0;

	for (size_t i = 0; i < tokens.size(); i++) {
		if (tokens[i] == "\\n")
		{
			Globals::line++;
			continue;
		}

		tokens[i].generalType = Lexer::getTokenType(tokens[i].value);

		if (tokens[i] == Value)
			Lexer::handleValues(tokens, i);

		if (Helper::vectorFind({ "for", "while", "if", "else if", "else" }, tokens[i].value))
			Lexer::handleShort(tokens, i);

		if (i + 1 < tokens.size() && tokens[i] == "else" && tokens[i + 1] == "if")
			Lexer::handleElseIf(tokens, i);
	}

	return tokens;
}

std::string Lexer::generateFileFromTokens(std::deque<Token> tokens)
{
	std::string res = "";
	int currentLine = 0;

	for (const Token& token : tokens)
	{
		if (token == Close_Body)
			res += std::string(token.line == currentLine, '\n') + std::string(--Globals::tabs, '\t') + token.value + std::string(token.line - currentLine, '\n');

		else if (token == Open_Body)
			res += std::string(token.line == currentLine, '\n') + std::string(Globals::tabs++, '\t') + token.value + std::string(token.line - currentLine, '\n');

		else
		{
			if (token.line > currentLine)
			{
				res += std::string(token.line - currentLine, '\n') + std::string(Globals::tabs, '\t');
				currentLine = token.line;
			}

			res += token.value + " ";
		}
	}

	return res;
}

TokenType Lexer::getTokenType(const std::string& value) {
	if (value == ";")
		return Line_End;

	if (value == "(")
		return Open_Parentheses;

	if (value == ")")
		return Close_Parentheses;

	if (value == "{")
		return Open_Body;

	if (value == "}")
		return Close_Body;

	if (Helper::vectorFind({ "while", "for" }, value))
		return Loop;

	if (Helper::vectorFind({ "if", "else if", "else" }, value))
		return Condition;

	if (Helper::vectorFind(assignmentOperators, value))
		return Assignment;

	if (Helper::vectorFind(types, value))
		return Type;

	if (Helper::vectorFind(keywords, value))
		return Keyword;

	if (Helper::vectorFind(arithmeticOperators, value))
		return MathOP;

	if (Helper::vectorFind(bitwiseOperators, value))
		return BitOP;

	if (Helper::vectorFind(logicalOperators, value))
		return LogOP;

	if (Helper::vectorFind(comparisonOperators, value))
		return Comparison;

	if (Helper::stringContains(value, '"') || Lexer::isInt(value) || Lexer::isFloat(value) || Lexer::isBool(value))
		return Value;

	if (Lexer::isIdentifier(value))
		return Variable;

	return Unknown;
}

bool Lexer::isIdentifier(std::string value)
{
	value = Helper::stringTrim(value);

	if (value.empty() || Helper::vectorFind(keywords, value) || (!std::isalpha(value[0]) && value[0] != '_'))
		return false;

	return std::all_of(value.begin() + 1, value.end(), [](char c) { return std::isalnum(c) || c == '_'; });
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
	return !value.empty() && value.find('.') != std::string::npos && value.find_first_not_of("0123456789.-") == std::string::npos;
}

bool Lexer::isBool(std::string value)
{
	return Helper::vectorFind({ "true", "false" }, value);
}

bool Lexer::isCalculation(std::string value)
{
	return !value.empty() && (Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value));
}

bool Lexer::isComparison(std::string value)
{
	return !value.empty() && Helper::vectorFind(comparisonOperators, value);
}

void Lexer::handleValues(std::deque<Token>& tokens, size_t i)
{
	if (Helper::stringContains(tokens[i].value, '"'))
		tokens[i].type = String;

	else if (Lexer::isInt(tokens[i].value))
		tokens[i].type = Int;

	else if (Lexer::isFloat(tokens[i].value))
		tokens[i].type = Float;
}

void Lexer::handleElseIf(std::deque<Token>& tokens, size_t i)
{
	tokens[i].value = "else if";
	tokens.erase(tokens.begin() + i + 1);
}

void Lexer::handleShort(std::deque<Token>& tokens, size_t i)
{
	int parentheses = 0;

	int j = 0;

	for (j = i + 1; j < tokens.size(); j++)
	{
		if (tokens[j] == "(")
			parentheses++;

		if (tokens[j] == ")")
			parentheses--;

		if (parentheses == 0)
			break;
	}

	if (j < tokens.size())
	{
		if (tokens[j + 1] != "{")
		{
			tokens.insert(tokens.begin() + j + 1, Token("{", tokens[j].line, Open_Body));

			for (j += 1; j < tokens.size(); j++)
				if (tokens[j] == ";")
					break;

			if (j < tokens.size())
				tokens.insert(tokens.begin() + j + 1, Token("}", tokens[j].line, Close_Body));
		}
	}
}
