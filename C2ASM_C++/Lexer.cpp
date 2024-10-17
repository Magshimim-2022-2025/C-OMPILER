#include "Lexer.h"
#include "Helper.hpp"

bool TokenClassifier::isIdentifier(std::string value)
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

bool TokenClassifier::isCalculation(std::string value)
{
	if (value.empty())
		return false;

	value = Helper::stringTrim(value);
	return Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value);
}

bool TokenClassifier::isComparison(std::string value)
{
	value = Helper::stringTrim(value);
	return Helper::vectorFind(comparisonOperators, value);
}

TokenType Lexer::getComparisonType(std::string value)
{
	if (value == "==")
		return TokenType::Equal;

	if (value == "!=")
		return TokenType::NotEqual;

	if (value == ">")
		return TokenType::GreaterThan;

	if (value == ">=")
		return TokenType::GreaterThanOrEqual;

	if (value == "<")
		return TokenType::LessThan;

	if (value == "<=")
		return TokenType::LessThanOrEqual;
}

bool TokenClassifier::isKeyword(std::string value)
{
	return !value.empty() && Helper::vectorFind(keywords, value);
}

bool TokenClassifier::isNumeric(std::string value)
{
	if (value.empty())
		return false;

	for (char c : value)
		if (!isdigit(c))
			return false;

	return true;
}

TokenType Lexer::getTokenType(const std::string& value, int index, bool finishedParams, bool goingOverArgs)
{
	if (Helper::vectorFind(assignmentOperators, value))
		return TokenType::Assignment;

	else if (Helper::vectorFind(keywords, value))
		return TokenType::Keyword;

	else if (Helper::vectorFind(operators, value))
		return TokenType::Operator;

	else if (Helper::stringContains(value, '"'))
		return TokenType::String;

	else if (TokenClassifier::isNumeric(value))
		return TokenType::Number;

	else if (TokenClassifier::isIdentifier(value))
		return TokenType::Identifier_var;

	return TokenType::Unknown;
}

TokenTreeNode* Lexer::lexicalAnalize(std::vector<Token> tokens)
{
	TokenTreeNode* root = new TokenTreeNode(TokenType::Unknown, "root", false);
	TokenTreeNode* currParent = root;

	int blocksIndex = 0;
	bool finishedParams = true;
	bool goingOverArgs = false;


	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (currParent == nullptr)
			continue;

		tokens[i].type = Lexer::getTokenType(tokens[i].value, blocksIndex, finishedParams, goingOverArgs);


		if (tokens[i].type != TokenType::Unknown)
			currParent->addChild(new TokenTreeNode(tokens[i].type, tokens[i].value, goingOverArgs));

		if (tokens[i].type != TokenType::Unknown)
		{
			if (tokens[i].value == "{")
			{
				if (currParent->children[0]->value.type == TokenType::Identifier_func)
					currParent = currParent->children[0];

				else
				{
					TokenTreeNode* body = new TokenTreeNode(TokenType::Body, "", false);
					currParent->addChild(body);
					currParent = body;
				}

				blocksIndex++;
			}

			else if (tokens[i].value == "}")
			{
				blocksIndex--;
				currParent = currParent->parent;
			}

			else if (tokens[i].value == ")" && blocksIndex != 0)
				goingOverArgs = false;

			else if (blocksIndex == 0)
			{
				if (Helper::stringContains(tokens[i].value, '(')) {}
				else if (Helper::stringContains(tokens[i].value, ')'))
				{
					finishedParams = true;

					if (Helper::stringContains(tokens[i].value, '('))
					{
						for (size_t i = 0; i < 2; i++)
							currParent->children.pop_back();

						currParent->addChild(new TokenTreeNode(TokenType::Identifier_func, tokens[i - 2].value + " " + tokens[i - 1].value, goingOverArgs));
						std::string funcParams = tokens[i].value.substr(tokens[i].value.find('(') + 1, tokens[i].value.find(')') - tokens[i].value.find('(') - 1);

						if (funcParams.size() > 0)
							currParent->addChild(new TokenTreeNode(TokenType::Identifier_var, funcParams, false));
					}
				}

				else
				{
					currParent->children.pop_back();
					currParent->children.pop_back();

					currParent->addChild(new TokenTreeNode(TokenType::Identifier_func, tokens[i - 2].value + " " + tokens[i - 1].value, false));

					finishedParams = false;
				}
					
			}

			else if (TokenClassifier::isComparison(tokens[i].value))
			{
				TokenType temp = Lexer::getComparisonType(tokens[i].value);
				currParent->addChild(new TokenTreeNode(temp, tokens[i].value, false));
			}

			else if (Helper::stringContains(tokens[i].value, '(') && !TokenClassifier::isKeyword(tokens[i - 1].value))
			{
				currParent->addChild(new TokenTreeNode(TokenType::Call, tokens[i - 1].value, false));
				goingOverArgs = true;
			}
		}
	}

	return root;
}