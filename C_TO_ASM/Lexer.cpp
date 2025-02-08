#include "Lexer.h"

void Lexer::lexicalAnalyze()
{
	for (size_t i = 0; i < tokens.size(); i++)
	{
		tokens[i].type = Lexer::getTokenType(tokens[i]);

		if (tokens[i].is(Value))
			Lexer::handleValues(i);

		else if (tokens[i].is("++", "--") && tokens[i - 1].is(Variable))
			Lexer::handleIncDec(i);
	}

	Lexer::fixVariables();
}

TokenType Lexer::getTokenType(const Token& token)
{
	if (stringToType.contains(token.value))
		return stringToType.at(token.value);

	if (Helper::stringContains(token.value, '"') || Lexer::isInt(token.value) || Lexer::isFloat(token.value))
		return Value;

	if (Lexer::isIdentifier(token))
		return Variable;

	return Unknown;
}

bool Lexer::isIdentifier(const Token& token)
{
	if (token.value.empty() || token.is(keywords) || (!std::isalpha(token.value[0]) && token.value[0] != '_'))
		return false;

	return std::all_of(token.value.begin() + 1, token.value.end(), [](char c) { return std::isalnum(c) || c == '_'; });
}


void Lexer::handleValues(const size_t i)
{
	if (Helper::stringContains(tokens[i].value, '"'))
		tokens[i].additionalType = String;

	else if (isInt(tokens[i].value))
		tokens[i].additionalType = Int;

	else if (isFloat(tokens[i].value))
		tokens[i].additionalType = Float;
}

void Lexer::handleIncDec(size_t i)
{
	if (tokens[i].is("++"))
		tokens[i].value = "+=";

	else if (tokens[i].is("--"))
		tokens[i].value = "-=";

	tokens[i].type = Assignment;

	tokens.insert(tokens.begin() + static_cast<long long>(i) + 1, Token("1", tokens[i].line, Value, tokens[i - 1].additionalType));
}

void Lexer::fixVariables()
{
	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (tokens[i].is(Type) && tokens[i + 1].is(Variable))
		{
			tokens[i + 1].type = Variable_Definition;
			tokens[i + 1].additionalType = strTypes.at(tokens[i].value);
			tokens.erase(tokens.begin() + static_cast<long long>(i));
			i--;
		}

		else if (tokens[i].is(Variable_Definition) && tokens[i + 1].is(Open_Parentheses))
			tokens[i].type = Function_Definition;

		else if (tokens[i].is(Variable) && tokens[i + 1].is(Open_Parentheses))
			tokens[i].type = Function_Call;
	}

	std::string currentFunction = "";
	long long bodies = 0;
	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (tokens[i].is(Open_Body))
			bodies++;

		if (tokens[i].is(Close_Body))
		{
			bodies--;

			if (bodies == 0)
				currentFunction = "";
		}

		if (tokens[i].is(Function_Definition))
			currentFunction = tokens[i].value;

		if (tokens[i].is(Variable, Variable_Definition))
			tokens[i].value = currentFunction + "$" + tokens[i].value;
	}
}
