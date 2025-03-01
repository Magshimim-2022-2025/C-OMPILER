#include "Lexer.h"

void Lexer::lexicalAnalyze()
{
	for(size_t i = 0; i < tokens.size(); i++)
	{
		tokens[i].type = getTokenType(tokens[i]);

		if(tokens[i].is(Value))
			handleValues(i);

		else if(tokens[i].is("++", "--") && tokens[i - 1].is(Variable))
			handleIncDec(i);
	}

	fixVariables();
	addMathPriorities();
	addFunctionCallType();
}

TokenType Lexer::getTokenType(const Token& token)
{
	if(stringTokenType.contains(token.value))
		return stringTokenType[token.value];

	if(Helper::stringContains(token.value, '"') || isInt(token.value) || isFloat(token.value))
		return Value;

	if(isIdentifier(token))
		return Variable;

	return Unknown;
}

bool Lexer::isIdentifier(const Token& token)
{
	if(token.value.empty() || token.is(keywords) || (!std::isalpha(token.value[0]) && token.value[0] != '_'))
		return false;

	return std::all_of(token.value.begin() + 1, token.value.end(), [](char c) { return std::isalnum(c) || c == '_'; });
}

void Lexer::handleValues(const size_t i)
{
	if(Helper::stringContains(tokens[i].value, '"'))
		tokens[i].additionalType = String;

	else if(isInt(tokens[i].value))
		tokens[i].additionalType = Int;

	else if(isFloat(tokens[i].value))
		tokens[i].additionalType = Float;
}

void Lexer::handleIncDec(size_t i)
{
	if(tokens[i].is("++"))
		tokens[i].value = "+=";

	else if(tokens[i].is("--"))
		tokens[i].value = "-=";

	tokens[i].type = Assignment;

	tokens.insert(tokens.begin() + static_cast<long long>(i) + 1, Token("1", tokens[i].line, Value, tokens[i - 1].additionalType));
}

void Lexer::fixVariables()
{
	for(size_t i = 0; i < tokens.size(); i++)
	{
		if(tokens[i].is(Type) && tokens[i + 1].is(Variable))
		{
			tokens[i + 1].type = Variable_Definition;
			tokens[i + 1].additionalType = stringVariableType[tokens[i].value];
			tokens.erase(tokens.begin() + static_cast<long long>(i));
		}

		if(tokens[i].is(Variable_Definition) && tokens[i + 1].is(Open_Parentheses))
		{
			tokens[i].type = Function_Definition;
			functions.emplace(tokens[i].value, FunctionInfo(false, tokens[i].line, tokens[i].additionalType));
		}

		else if(tokens[i].is(Variable) && tokens[i + 1].is(Open_Parentheses))
			tokens[i].type = Function_Call;
	}

	FunctionHeader currentFunction;
	long long bodies = 0;

	for(auto& token : tokens)
	{
		if(token.is(Open_Body))
			bodies++;

		if(token.is(Close_Body))
		{
			bodies--;

			if(bodies == 0)
				currentFunction = FunctionHeader("", UnknownType);
		}

		if(token.is(Function_Definition))
			currentFunction = FunctionHeader(token.value, token.additionalType);

		if(token.is(Variable_Definition))
		{
			functions[currentFunction.name].variables[currentFunction.name + "$" + token.value] = VariableInfo(0, token.additionalType);
			token.value = currentFunction.name + "$" + token.value;
		}

		if(token.is(Variable))
		{
			if(functions[currentFunction.name].variables.contains(token.value))
				token.value = currentFunction.name + "$" + token.value;

			else
				token.value = "$" + token.value;
		}
	}
}

void Lexer::addMathPriorities()
{
	for(size_t i = 0; i < tokens.size(); i++)
	{
		if(tokens[i].is(MathOP))
		{
			long long from = 0;
			long long to = 0;
			bool inPar = false;

			for(from = static_cast<long long>(i - 1); from >= 0; from--)
			{
				if(tokens[from].is(Open_Parentheses))
					inPar = false;

				else if(tokens[from].is(Close_Parentheses))
					inPar = true;

				if(!inPar && !tokens[from].is(Value, Variable, Variable_Definition, Open_Parentheses, Close_Parentheses, Function_Call))
					break;
			}

			for(to = static_cast<long long>(i + 1); to < tokens.size(); to++)
			{
				if(tokens[from].is(Open_Parentheses))
					inPar = true;

				else if(tokens[from].is(Close_Parentheses))
					inPar = false;

				if(!inPar && !tokens[to].is(Value, Variable, Variable_Definition, Function_Call))
				{
					if(tokens[to].is(MathOP) && (tokens[i].is("*", "/", "%") && tokens[to].is("+", "-") || tokens[i].is("+", "-") && tokens[to].is("*", "/", "%")))
						continue;

					break;
				}
			}

			if(to >= tokens.size())
				throw std::runtime_error("Couldn't find end of math operation!");

			if(to - from > 2)
			{
				tokens.insert(tokens.begin() + to, Token(")", tokens[to].line, Close_Parentheses));
				tokens.insert(tokens.begin() + from + 1, Token("(", tokens[from].line, Open_Parentheses));
			}

			if(tokens[to + 1].is("*", "/", "%"))
				i = from;

			else
				i++;
		}
	}
}

void Lexer::addFunctionCallType()
{
	for(Token& token : tokens)
		if(token.is(Function_Call))
			token.additionalType = functions[token.value].rType;
}
