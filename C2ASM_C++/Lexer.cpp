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

bool TokenClassifier::isType(std::string value)
{
	return !value.empty() && Helper::vectorFind(types, value);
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

TokenType Lexer::getTokenType(const std::string& value)
{
	if (value == "(")
		return TokenType::RParentheses;

	else if (value == ")")
		return TokenType::LParentheses;

	else if (value == "{")
		return TokenType::SBody;

	else if (value == "}")
		return TokenType::EBody;

	else if (Helper::vectorFind(assignmentOperators, value))
		return TokenType::Assignment;

	else if (Helper::vectorFind(types, value))
		return TokenType::Type;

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
	TokenTreeNode* currentParent = root;

	int blocksIndex = 0;
	bool finishedParams = true;
	bool goingOverArgs = false;

	for (size_t i = 0; i < tokens.size(); i++)
		tokens[i].type = Lexer::getTokenType(tokens[i].value);

	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (currentParent == nullptr)
			continue;

		//	Checking for function definitions
		if (i + 2 < tokens.size() && tokens[i].type == TokenType::Type && tokens[i + 1].type == TokenType::Identifier_var)
		{
			currentParent->addChild(new TokenTreeNode(tokens[i].type, tokens[i].value, false));
			currentParent->addChild(new TokenTreeNode(tokens[i + 1].type, tokens[i + 1].value, false));

			if (tokens[i + 2].type == TokenType::RParentheses) 
			{
				currentParent = currentParent->children[currentParent->children.size() - 1];
				blocksIndex++;
			}

			i += 2;
		}
			
		 if (tokens[i].type != TokenType::Unknown)
		{
			currentParent->addChild(new TokenTreeNode(tokens[i].type, tokens[i].value, goingOverArgs));

			if (tokens[i].type == TokenType::RParentheses || tokens[i].type == TokenType::SBody || Helper::vectorFind({"if", "while", "for", "else"}, tokens[i].value))
			{
				currentParent = currentParent->children[currentParent->children.size() - 1];
				blocksIndex++;
			}

			else if (tokens[i].type == TokenType::LParentheses || tokens[i].type == TokenType::EBody)
			{
				blocksIndex--;
				currentParent = currentParent->parent;
				goingOverArgs = false;
			}

		}
	}

	return root;
}