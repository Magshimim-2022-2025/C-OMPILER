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
	for (const TokenTreeNode* child : tempParent->children)
	{
		findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->value) || Helper::vectorFind(assignmentOperators, child->value) || Helper::vectorFind(comparisonOperators, child->value))
		{
			const VariableType type = findOperatorType(child);

			if (type != UnknownType)
				findAssignmentErrors(child, type);
		}
	}
}

void ErrorFinderParser::findAssignmentErrors(const TokenTreeNode* tempParent, const VariableType type)
{
	if (tempParent == nullptr)
		return;

	const TokenTreeNode* second = tempParent->children[1];

	if (Helper::vectorFind(arithmeticOperators, second->value) || Helper::vectorFind(assignmentOperators, second->value) || Helper::vectorFind(comparisonOperators, second->value))
		findAssignmentErrors(second, type);
}

void ErrorFinderParser::checkParenthesis()
{
	size_t parentheses = 0, curledParentheses = 0, brakets = 0;

	for (const Token& token : Parser::tokens)
	{
		switch (token.generalType)
		{
		case Open_Body:
			curledParentheses++;
			break;

		case Close_Body:
			curledParentheses--;
			break;

		case Open_Parentheses:
			parentheses++;
			break;

		case Close_Parentheses:
			parentheses--;
			break;

		case Open_Bracket:
			brakets++;
			break;

		case Close_Bracket:
			brakets--;
			break;

		default:
			break;
		}
	}

	if (parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? ")" : "(") + " in your code!");

	if (curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((curledParentheses > 0) ? "}" : "{") + " in your code!");

	if (brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((brakets > 0) ? "]" : "[") + " in your code!");
}

void ErrorFinderParser::findOperatorErrors(const TokenTreeNode* tempParent)
{
	if (tempParent->children[0]->is(Variable_Definition))
		return;

	else if (tempParent->children[0]->is(Variable))
	{
		if (!Parser::currentFunctionHasVariable(tempParent->children[0]->value))
			if (!Helper::vectorFind(Globals::errors, "Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->value))
				Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->value);
	}
	else if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, tempParent->children[0]->type))
		Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
}