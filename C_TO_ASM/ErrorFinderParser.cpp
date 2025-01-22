#include "ErrorFinderParser.h"
#include "Globals.hpp"

VariableType ErrorFinderParser::findOperatorType(const TokenTreeNode* tempParent)
{
	if (tempParent->children[0]->is(Variable_Definition))
		return tempParent->children[0]->type;

	if (tempParent->children[0]->is(Variable))
	{
		if (!Parser::currentFunctionHasVariable(tempParent->children[0]->value))
			return Void;

		return Parser::currentFunctionGetVariableType(tempParent->children[0]->value);
	}

	if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, tempParent->children[0]->type))
		return Void;

	return tempParent->children[0]->type;
}

void ErrorFinderParser::findErrors(const TokenTreeNode* tempParent)
{
	for (TokenTreeNode* child : tempParent->children)
	{
		ErrorFinderParser::findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->value) || Helper::vectorFind(assignmentOperators, child->value) || Helper::vectorFind(comparisonOperators, child->value))
		{
			const VariableType generalType = ErrorFinderParser::findOperatorType(child);

			if (generalType != Unknown)
				ErrorFinderParser::findAssignmentErrors(child, generalType);
		}
	}
}

void ErrorFinderParser::findAssignmentErrors(const TokenTreeNode* currentParent, const VariableType type)
{
	if (currentParent == nullptr)
		return;

	TokenTreeNode* second = currentParent->children[1];

	if (Helper::vectorFind(arithmeticOperators, second->value) || Helper::vectorFind(assignmentOperators, second->value) || Helper::vectorFind(comparisonOperators, second->value))
		ErrorFinderParser::findAssignmentErrors(second, type);
}

void ErrorFinderParser::countParenthesis()
{
	Parser::parentheses = 0;
	Parser::curledParentheses = 0;
	Parser::brakets = 0;

	for (const Token& token : Globals::tokens)
	{
		switch (token.generalType)
		{
			case Open_Body:
				Parser::curledParentheses++;
				break;

			case Close_Body:
				Parser::curledParentheses--;
				break;

			case Open_Parentheses:
				Parser::parentheses++;
				break;

			case Close_Parentheses:
				Parser::parentheses--;
				break;

			case Open_Bracket:
				Parser::brakets++;
				break;

			case Close_Bracket:
				Parser::brakets--;
				break;

			default:
				break;
		}
	}
}

void ErrorFinderParser::checkParenthesis()
{
	ErrorFinderParser::countParenthesis();

	if (Parser::parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? ")" : "(") + " in your code!");

	if (Parser::curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::curledParentheses > 0) ? "}" : "{") + " in your code!");

	if (Parser::brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::brakets > 0) ? "]" : "[") + " in your code!");
}

void ErrorFinderParser::findOperatorErrors(const TokenTreeNode* currentParent)
{
	if (currentParent->children[0]->is(Variable_Definition))
		return;

	else if (currentParent->children[0]->is(Variable))
	{
		if (!Parser::currentFunctionHasVariable(currentParent->children[0]->value))
			if (!Helper::vectorFind(Globals::errors, "Line " + std::to_string(currentParent->children[0]->line) + ": Couldn't find variable or function named: " + currentParent->children[0]->value))
				Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->line) + ": Couldn't find variable or function named: " + currentParent->children[0]->value);
	}
	else if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, currentParent->children[0]->type))
		Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
}