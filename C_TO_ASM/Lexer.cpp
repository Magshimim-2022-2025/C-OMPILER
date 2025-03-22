#include "Lexer.h"
#include <ranges>

std::map<std::string, VariableType> Lexer::variables;

void Lexer::lexicalAnalyze()
{
	for(size_t i = 0; i < tokens.size(); i++)
	{
		tokens[i].type = getTokenType(tokens[i]);


		if (tokens[i].value == "'")
		{
			tokens[i + 1].additionalType = Char;
			tokens[i + 1].type = Value;
			tokens[i + 1].value = "'" + tokens[i + 1].value + "'";
			tokens.erase(tokens.begin() + i);
			tokens.erase(tokens.begin() + i + 1);
		}

		if (tokens[i].value == "*" && tokens[i - 1].type == Type)
		{
			tokens[i + 1].isPointer = true;
			tokens[i].value = tokens[i].value.substr(0, tokens[i].value.size() - 1);
			std::cout << "marked " << tokens[i + 1].value << "as pointer " << std::endl;
			tokens.erase(tokens.begin() + i);
		}

		else if (tokens[i].value == "*" && getTokenType(tokens[i + 1]) == Variable)
		{
			//tokens[i] = Token(tokens[i + 1].value, tokens[i].line, Variable, tokens[i + 1].type);
			//tokens.erase(tokens.begin() + i + 1);
			//std::cout << "replaced with non pointer variable";
			tokens[i + 1].isReference = true;
			tokens.erase(tokens.begin() + i);
		}
		else if(tokens[i].value == "*" && tokens[i+1].value == "(" && getTokenType(tokens[i + 2]) == Variable)
		{
			std::string offset = "";

			std::string currToken = tokens[i + 4].value;

			int o = 5;
			while(currToken != ")")
			{
				offset += currToken;
				currToken = tokens[i + o++].value;
			}


			tokens[i + 2].isReference = true;
			tokens[i + 2].offset = offset;

			for(o; o > 0; o--)
			{
				if(o != 2)
				{
					tokens.erase(tokens.begin() + i + o);
				}
			}

		}


		// int* a = {};
		if (tokens[i].value == "{" && tokens[i - 2].is(Variable))
		{
			tokens.erase(tokens.begin() + i);
			
			std::deque<Token> values;
			while (tokens[i].value != "}")
			{
				tokens[i].type = getTokenType(tokens[i]);
				if (tokens[i].value != ",")
				{
					values.push_back(tokens[i]);
				}
				tokens.erase(tokens.begin() + i);
			}

			long long j = i - 3;
			std::string funcName = "";

			for (; j >= 0; j--)
			{
				if (tokens[j].is(Type) && tokens[j + 1].is(Variable) && tokens[j + 2].is(OpenParentheses))
				{
					funcName = tokens[j + 1].value;
					break;
				}
			}

			if (j < 0)
				throw std::runtime_error("ERROR!!!!");

			const std::string varname = funcName + "$" + tokens[i - 2].value;
			tokens.erase(tokens.begin() + i - 1, tokens.begin() + i + 1);

			dataSection.insert(std::pair{ varname, values });
			tokens[i - 2].isDataSectionPointer = true;
			i -= 2;
		}


		tokens[i].type = getTokenType(tokens[i]);

		if (tokens[i].is(Value))
			handleValues(i);

		//if (tokens[i].is("for", "while", "if", "else", "else if"))
		//handleShort(tokens, i);

		if (tokens[i].is("++", "--"))
		{
			if (tokens[i - 1].is(Variable))
			{
				if (tokens[i].is("++"))
					tokens[i].value = "+=";

				else if (tokens[i].is("--"))
					tokens[i].value = "-=";

				tokens[i].type = Assignment;

				tokens.insert(tokens.begin() + static_cast<long long>(i) + 1, Token("1", tokens[i].line, Value, tokens[i - 1].additionalType));
			}
		}
	}

	fixVariables();
	addMathPriorities();
	addFunctionCallType();
}

TokenType Lexer::getTokenType(const Token& token)
{
	if(stringTokenType.contains(token.value))
		return stringTokenType[token.value];

	if(token.is(Value) || Helper::stringContains(token.value, '"') || isInt(token.value) || isFloat(token.value))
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
	if (!tokens[i].is(UnknownType))
		return;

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
			tokens[i + 1].type = VariableDefinition;
			tokens[i + 1].additionalType = stringVariableType[tokens[i].value];
			tokens.erase(tokens.begin() + static_cast<long long>(i));
			variables[tokens[i].value] = tokens[i].additionalType;
		}

		if(tokens[i].is(VariableDefinition) && tokens[i + 1].is(OpenParentheses))
		{
			tokens[i].type = FunctionDefinition;
			functions.emplace(tokens[i].value, FunctionInfo(false, tokens[i].line, tokens[i].additionalType));
		}

		else if(tokens[i].is(Variable) && tokens[i + 1].is(OpenParentheses))
			tokens[i].type = FunctionCall;

		else if (tokens[i].is(Variable))
		{
			if (!variables.contains(tokens[i].value))
				throw std::runtime_error("Were not able to find the variable!");

			tokens[i].additionalType = variables.at(tokens[i].value);
		}
	}

	long long j = 0;

	for (long long i = 0; i < tokens.size(); i++)
	{
		if (tokens[i].is(VariableDefinition))
		{
			for (j = i; j >= 0; j--)
			{
				if (tokens[j].is(FunctionDefinition))
				{
					tokens[i].value = tokens[j].value + "$" + tokens[i].value;
					break;
				}
			}

			if (j < 0)
				tokens[i].value = "$" + tokens[i].value;
		}

		if (tokens[i].is(Variable))
		{		
			for (j = i; j >= 0; j--)
			{
				if (tokens[j].is(FunctionDefinition))
				{
					tokens[i].value = "$" + tokens[i].value;
					break;
				}

				if (tokens[j].is(VariableDefinition))
				{
					std::string realName = tokens[j].value.find('$') != std::string::npos ? tokens[j].value.substr(tokens[j].value.find('$') + 1) : "";

					if (tokens[i].is(realName))
					{
						tokens[i].value = tokens[j].value;
						break;
					}
				}
			}

			if (j < 0)
				tokens[i].value = "$" + tokens[i].value;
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
				if(tokens[from].is(OpenParentheses))
					inPar = false;

				else if(tokens[from].is(CloseParentheses))
					inPar = true;

				if(!inPar && !tokens[from].is(Value, Variable, VariableDefinition, OpenParentheses, CloseParentheses, FunctionCall))
					break;
			}

			for(to = static_cast<long long>(i + 1); to < tokens.size(); to++)
			{
				if(tokens[from].is(OpenParentheses))
					inPar = true;

				else if(tokens[from].is(CloseParentheses))
					inPar = false;

				if(!inPar && !tokens[to].is(Value, Variable, VariableDefinition, FunctionCall))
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
				tokens.insert(tokens.begin() + to, Token(")", tokens[to].line, CloseParentheses));
				tokens.insert(tokens.begin() + from + 1, Token("(", tokens[from].line, OpenParentheses));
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
		if(token.is(FunctionCall))
			token.additionalType = functions[token.value].rType;
}
