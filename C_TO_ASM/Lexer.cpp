#include "Lexer.h"

std::deque<Token> Lexer::lexicalAnalize(std::deque<Token> tokens)
{
	Globals::line = 0;
	bool isCondition = false, isShort = false;
	int parentheses = 0, counter = 0;

	for (size_t i = 0; i < tokens.size(); i++) {
		if (tokens[i].value == "\\n") {
			Globals::line++;
			continue;
		}

		tokens[i].generalType = Lexer::getTokenType(tokens[i].value);

		if (Helper::vectorFind({ Value, Variable, Variable_Definition }, tokens[i].generalType))
		{
			if (Helper::stringContains(tokens[i].value, '"'))
				tokens[i].type = String;

			else if (Lexer::isInt(tokens[i].value))
				tokens[i].type = Int;

			else if (Lexer::isFloat(tokens[i].value))
				tokens[i].type = Float;
		}

		if (i + 1 < tokens.size() && tokens[i] == "else" && tokens[i + 1] == "if")
		{
			tokens[i].value += " " + tokens[i + 1].value;
			tokens.erase(tokens.begin() + i + 1);
		}

		if (Helper::vectorFind({ "for", "while", "if", "else if", "else" }, tokens[i].value))
		{
			counter++;
			isCondition = true;
		}

		if (tokens[i] == "else" && i + 1 < tokens.size() && tokens[i + 1] != Open_Body)
		{
			tokens.insert(tokens.begin() + i + 1, Token("{", Globals::line, Open_Body));
			size_t j = i + 2;

			while (j < tokens.size() && tokens[j] != ";")
				j++;

			tokens.insert(tokens.begin() + j + 1, Token("}", Globals::line, Close_Body));
		}

		if (counter && tokens[i] == "(")
			parentheses++;

		if (counter && tokens[i] == ")")
			parentheses--;

		if (counter && tokens[i] == ")" && parentheses == 0)
		{
			isCondition = false;

			if (i + 1 < tokens.size() && tokens[i + 1].value != "{")
				tokens.insert(tokens.begin() + i + 1, Token("{", Globals::line, Open_Body));

			isShort = true;
		}

		if (isShort && tokens[i] == ";" && !isCondition && !Helper::vectorFind({ "for", "while", "if", "else if", "else" }, tokens[i].value))
		{
			tokens.insert(tokens.begin() + i, counter, Token("}", Globals::line, Close_Body));
			counter = 0;
		}
	}

	return tokens;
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

	if (value == "true" || value == "false")
		return Bool;

	if (Helper::vectorFind(assignmentOperators, value))
		return Assignment;

	if (Helper::vectorFind(types, value))
		return Type;

	if (Helper::vectorFind(keywords, value))
		return Keyword;

	if (Helper::vectorFind(arithmeticOperators, value))
		return MathOp;

	if (Helper::vectorFind(bitwiseOperators, value))
		return BitOp;

	if (Helper::vectorFind(logicalOperators, value))
		return LogOP;

	if (Helper::vectorFind(comparisonOperators, value))
		return Comparison;

	if (Helper::stringContains(value, '"') || Lexer::isInt(value) || Lexer::isFloat(value))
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

bool Lexer::isCalculation(std::string value)
{
	return !value.empty() && (Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value));
}

bool Lexer::isComparison(std::string value)
{
	return !value.empty() && Helper::vectorFind(comparisonOperators, value);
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
