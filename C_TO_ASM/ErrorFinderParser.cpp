#include "ErrorFinderParser.h"

VariableType ErrorFinderParser::findOprtatorType(TokenTreeNode* tempParent)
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

void ErrorFinderParser::findErrors(TokenTreeNode* tempParent)
{
	for (TokenTreeNode* child : tempParent->children)
	{
		ErrorFinderParser::findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->value) || Helper::vectorFind(assignmentOperators, child->value) || Helper::vectorFind(comparisonOperators, child->value))
		{
			VariableType generalType = ErrorFinderParser::findOprtatorType(child);

			if (generalType != Unknown)
				ErrorFinderParser::findAssignmentErrors(child, generalType);
		}
	}
}

void ErrorFinderParser::findAssignmentErrors(TokenTreeNode* currentParent, VariableType type)
{
	if (currentParent == nullptr)
		return;

	TokenTreeNode* first = currentParent->children[0];
	TokenTreeNode* second = currentParent->children[1];

	TokenType firstTp = first->generalType, secondTp = second->generalType;
	VariableType firstVTp = first->type, secondVTp = second->type;

	if (firstTp == Variable_Definition)
		firstVTp = strTypes.at(first->value.substr(0, first->value.find(' ')));

	if (firstTp == Variable)
		firstVTp = Parser::currentFunctionGetVariableType(first->value);

	if (secondTp == Variable)
		secondVTp = Parser::currentFunctionGetVariableType(second->value);

	if (Helper::vectorFind(arithmeticOperators, second->value) || Helper::vectorFind(assignmentOperators, second->value) || Helper::vectorFind(comparisonOperators, second->value))
		ErrorFinderParser::findAssignmentErrors(second, type);
}

void ErrorFinderParser::countParenthesis(void)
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
		}
	}
}

void ErrorFinderParser::checkParenthesis(void)
{
	ErrorFinderParser::countParenthesis();

	if (Parser::parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? ")" : "(") + " in your code!");

	if (Parser::curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? "}" : "{") + " in your code!");

	if (Parser::brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? "]" : "[") + " in your code!");
}

void ErrorFinderParser::findOperatorErrors(TokenTreeNode* currentParent)
{
	if (currentParent->children[0]->is(Variable_Definition))
		return;

	else if (currentParent->children[0]->is(Variable))
		if (!Parser::currentFunctionHasVariable(currentParent->children[0]->value))
			if (!Helper::vectorFind(Globals::errors, "Line " + std::to_string(currentParent->children[0]->line) + ": Couldn't find variable or function named: " + currentParent->children[0]->value))
				Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->line) + ": Couldn't find variable or function named: " + currentParent->children[0]->value);

	else if (!Helper::vectorFind({ Bool, Char, Int, Double, Float, Void, Struct, String }, currentParent->children[0]->type))
		Globals::errors.push_back("Line " + std::to_string(currentParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
}