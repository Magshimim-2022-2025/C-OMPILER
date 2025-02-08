#include "Lexer.h"

std::deque<Token> Lexer::lexicalAnalyze(std::deque<Token> tokens)
{
	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (tokens[i].is("\\n"))
			continue;

		if (tokens[i].value == "*" && tokens[i - 1].generalType == Type)
		{
			tokens[i + 1].isPointer = true;
			tokens[i].value = tokens[i].value.substr(0, tokens[i].value.size() - 1);
			std::cout << "marked " << tokens[i + 1].value << "as pointer " << std::endl;
			tokens.erase(tokens.begin() + i);
		}

		else if (tokens[i].value == "*" && getTokenType(tokens[i + 1].value) == Variable)
		{
			//tokens[i] = Token(tokens[i + 1].value, tokens[i].line, Variable, tokens[i + 1].type);
			//tokens.erase(tokens.begin() + i + 1);
			//std::cout << "replaced with non pointer variable";
			tokens[i + 1].isReference = true;
			tokens.erase(tokens.begin() + i);
		}
		else if(tokens[i].value == "*" && tokens[i+1].value == "(" && getTokenType(tokens[i + 2].value) == Variable)
		{
			int offset = std::stoi(tokens[i + 4].value);

			tokens[i + 2].isReference = true;
			tokens[i + 2].offset = offset;

			tokens.erase(tokens.begin() + i + 5);
			tokens.erase(tokens.begin() + i + 4);
			tokens.erase(tokens.begin() + i + 3);
			tokens.erase(tokens.begin() + i + 1);
			tokens.erase(tokens.begin() + i);

		}


		// int* a = {};
		if (tokens[i].value == "{" && tokens[i - 2].is(Variable))
		{
			tokens.erase(tokens.begin() + i);
			
			std::deque<Token> values;
			while (tokens[i].value != "}")
			{
				tokens[i].generalType = getTokenType(tokens[i].value);
				if (tokens[i].value != ",")
				{
					values.push_back(tokens[i]);
				}
				tokens.erase(tokens.begin() + i);
			}

			const std::string varname = tokens[i - 2].value + "DATA";
			tokens[i] = Token(varname, tokens[i].line);
			getTokenType(tokens[i].value);
			tokens[i].generalType = Value;
			tokens[i].type = String;

			Globals::dataSection.insert(std::pair{ varname, values });
			tokens[i - 2].isDataSectionPointer = true;
		}


		tokens[i].generalType = getTokenType(tokens[i].value);

		if (tokens[i].is(Value))
			handleValues(tokens, i);

		//if (tokens[i].is("for", "while", "if", "else", "else if"))
		//handleShort(tokens, i);

		if (i + 1 < tokens.size() && tokens[i].is("else") && tokens[i + 1].is("if"))
			handleElseIf(tokens, i);

		if (tokens[i].is("++", "--"))
		{
			if (tokens[i - 1].is(Variable))
			{
				if (tokens[i].is("++"))
					tokens[i].value = "+=";

				else if (tokens[i].is("--"))
					tokens[i].value = "-=";

				tokens[i].generalType = Assignment;

				tokens.insert(tokens.begin() + static_cast<long long>(i) + 1, Token("1", tokens[i].line, Value, tokens[i - 1].type));
			}
		}
	}

	return tokens;
}

TokenType Lexer::getTokenType(const std::string& value)
{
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

	if (value == "?")
		return Ternary_Condition;

	if (value == ":")
		return Ternary_Dividor;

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

	if (Helper::stringContains(value, '"') || isInt(value) || isFloat(value) || isBool(value))
		return Value;

	if (isIdentifier(value))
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

bool Lexer::isType(const std::string &value)
{
	return !value.empty() && Helper::vectorFind(types, value);
}

bool Lexer::isKeyword(const std::string &value)
{
	return !value.empty() && Helper::vectorFind(keywords, value);
}

bool Lexer::isInt(std::string value)
{
	return !value.empty() && std::ranges::all_of(value, isdigit);
}

bool Lexer::isFloat(const std::string &value)
{
	return !value.empty() && value.find('.') != std::string::npos && value.find_first_not_of("0123456789.-") == std::string::npos;
}

bool Lexer::isBool(const std::string &value)
{
	return Helper::vectorFind({ "true", "false" }, value);
}

bool Lexer::isCalculation(const std::string &value)
{
	return !value.empty() && (Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value));
}

bool Lexer::isComparison(const std::string &value)
{
	return !value.empty() && Helper::vectorFind(comparisonOperators, value);
}

void Lexer::handleValues(std::deque<Token>& tokens, const size_t i)
{
	if (Helper::stringContains(tokens[i].value, '"'))
		tokens[i].type = String;

	else if (isInt(tokens[i].value))
		tokens[i].type = Int;

	else if (isFloat(tokens[i].value))
		tokens[i].type = Float;
}

void Lexer::handleElseIf(std::deque<Token>& tokens, size_t i)
{
	tokens[i].value = "else if";
	tokens.erase(tokens.begin() + static_cast<long long>(i) + 1);
}

void Lexer::handleShort(std::deque<Token>& tokens, const size_t i)
{
	size_t parentheses = 0;

	size_t j = 0;
	for (j = i + 1; j < tokens.size(); j++)
	{
		if (tokens[j].is("("))
			parentheses++;

		if (tokens[j].is(")"))
			parentheses--;

		if (parentheses == 0)
			break;
	}

	if (j < tokens.size())
	{
		if (!tokens[j + 1].is("{"))
		{
			if (!tokens[i].is("else"))
				tokens.insert(tokens.begin() + static_cast<long long>(j) + 1, Token("{", tokens[j].line, Open_Body));

			else
				tokens.insert(tokens.begin() + static_cast<long long>(j), Token("{", tokens[j].line, Open_Body));

			for (j += 1; j < tokens.size(); j++)
				if (tokens[j].is(";"))
					break;

			if (j < tokens.size())
				tokens.insert(tokens.begin() + static_cast<long long>(j) + 1, Token("}", tokens[j].line, Close_Body));
		}
	}
}