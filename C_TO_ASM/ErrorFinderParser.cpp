#include "ErrorFinderParser.h"

TokenType ErrorFinderParser::findOprtatorType(TokenTreeNode* tempParent)
{
	if (tempParent->children[0]->token == Variable_Definition)
		return tempParent->children[0]->token.type;

	if (tempParent->children[0]->token == Variable)
	{
		if (Globals::variables.find(tempParent->children[0]->token.value) == Globals::variables.end())
			return Unknown;

		return Globals::variables.at(tempParent->children[0]->token.value).first;
	}

	if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, tempParent->children[0]->token.generalType))
		return Unknown;

	return tempParent->children[0]->token.generalType;
}

void ErrorFinderParser::findErrors(TokenTreeNode* tempParent)
{
	for (TokenTreeNode* child : tempParent->children)
	{
		ErrorFinderParser::findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->token.value) || Helper::vectorFind(assignmentOperators, child->token.value) || Helper::vectorFind(comparisonOperators, child->token.value))
		{
			TokenType generalType = ErrorFinderParser::findOprtatorType(child);

			if (generalType != Unknown)
				ErrorFinderParser::findAssignmentErrors(child, generalType);
		}
	}
}

void ErrorFinderParser::findAssignmentErrors(TokenTreeNode* currentParent, TokenType generalType)
{
	if (currentParent == nullptr)
		return;

	TokenTreeNode* first = currentParent->children[0];
	TokenTreeNode* second = currentParent->children[1];

	TokenType firstTp = first->token.generalType, secondTp = second->token.generalType;

	if (firstTp == Variable && Globals::variables.find(first->token.value) == Globals::variables.end())
		Globals::errors.push_back("Line " + std::to_string(first->token.line) + ": Variable \"" + first->token.value + "\" is not defined");

	else if (secondTp == Variable && Globals::variables.find(second->token.value) == Globals::variables.end())
		Globals::errors.push_back("Line " + std::to_string(first->token.line) + ": Variable \"" + second->token.value + "\" is not defined");

	else if (secondTp == Variable_Definition)
		Globals::errors.push_back("Line " + std::to_string(first->token.line) + ": Variable cannot be defined inside assignment");

	if (firstTp == Variable_Definition)
		firstTp = strTypes.at(first->token.value.substr(0, first->token.value.find(' ')));

	if (firstTp == Variable)
		firstTp = Globals::variables.at(first->token.value).first;

	if (secondTp == Variable)
		secondTp = Globals::variables.at(second->token.value).first;

	if (Helper::vectorFind(arithmeticOperators, second->token.value) || Helper::vectorFind(assignmentOperators, second->token.value) || Helper::vectorFind(comparisonOperators, second->token.value))
		ErrorFinderParser::findAssignmentErrors(second, generalType);

	if (firstTp != generalType)
		Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->token.line) + ": Illegal to operate on different types: " + stringTypes.at(generalType) + ", " + stringTypes.at(firstTp));

	if (secondTp != generalType)
		Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->token.line) + ": Illegal to operate on different types: " + stringTypes.at(generalType) + ", " + stringTypes.at(secondTp));
}

void ErrorFinderParser::countParenthesis(void)
{
	Globals::parentheses = 0;
	Globals::curledParentheses = 0;
	Globals::brakets = 0;

	for (const Token& token : Globals::tokens)
	{
		switch (token.generalType)
		{
			case Open_Body:
				Globals::curledParentheses++;
				break;

			case Close_Body:
				Globals::curledParentheses--;
				break;

			case Open_Parentheses:
				Globals::parentheses++;
				break;

			case Close_Parentheses:
				Globals::parentheses--;
				break;

			case Open_Bracket:
				Globals::brakets++;
				break;

			case Close_Bracket:
				Globals::brakets--;
				break;
		}
	}
}

void ErrorFinderParser::checkParenthesis(void)
{
	ErrorFinderParser::countParenthesis();

	if (Globals::parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? ")" : "(") + " in your code!");

	if (Globals::curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? "}" : "{") + " in your code!");

	if (Globals::brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? "]" : "[") + " in your code!");
}

void ErrorFinderParser::findOperatorErrors(TokenTreeNode* currentParent)
{
	if (currentParent->children[0]->token == Variable_Definition)
		return;

	else if (currentParent->children[0]->token == Variable)
		if (Globals::variables.find(currentParent->children[0]->token.value) == Globals::variables.end())
			if (!Helper::vectorFind(Globals::errors, "Line " + std::to_string(currentParent->children[0]->token.line) + ": Couldn't find variable or function named: " + currentParent->children[0]->token.value))
				Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->token.line) + ": Couldn't find variable or function named: " + currentParent->children[0]->token.value);

	else if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, currentParent->children[0]->token.generalType))
		Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->token.line) + ": Assignment or mathematical functions must start with a value or a variable!");
}