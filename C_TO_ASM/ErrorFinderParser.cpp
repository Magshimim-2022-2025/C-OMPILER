#include "ErrorFinderParser.h"
#include "Globals.hpp"

VariableType ErrorFinderParser::findOperatorType ( const TokenTreeNode* tempParent )
{
	if ( tempParent->children[0]->is ( Variable_Definition ) )
		return tempParent->children[0]->additionalType;

	if ( tempParent->children[0]->is ( Variable ) )
	{
		if ( !Parser::currentFunctionHasVariable ( tempParent->children[0]->value ) )
			return Void;

		return Parser::currentFunctionGetVariableType ( tempParent->children[0]->value );
	}

	if ( !Helper::vectorFind ( { Char, Int, Double, Float, Void, Struct, String }, tempParent->children[0]->additionalType ) )
		return Void;

	return tempParent->children[0]->additionalType;
}

void ErrorFinderParser::findErrors ( const TokenTreeNode* tempParent )
{
	for ( const TokenTreeNode* child : tempParent->children )
	{
		findErrors ( child );

		if ( Helper::vectorFind ( arithmeticOperators, child->value ) || Helper::vectorFind ( assignmentOperators, child->value ) || Helper::vectorFind ( comparisonOperators, child->value ) )
		{
			const VariableType additionalType = findOperatorType ( child );

			if ( additionalType != UnknownType )
				findAssignmentErrors ( child, additionalType );
		}
	}
}

void ErrorFinderParser::findAssignmentErrors ( const TokenTreeNode* tempParent, const VariableType additionalType )
{
	if ( tempParent == nullptr )
		return;

	const TokenTreeNode* second = tempParent->children[1];

	if ( Helper::vectorFind ( arithmeticOperators, second->value ) || Helper::vectorFind ( assignmentOperators, second->value ) || Helper::vectorFind ( comparisonOperators, second->value ) )
		findAssignmentErrors ( second, additionalType );
}

void ErrorFinderParser::checkParenthesis ()
{
	long long parentheses = 0, curledParentheses = 0, brackets = 0;

	for ( const Token& token : tokens )
	{
		switch ( token.type )
		{
			case Open_Body: curledParentheses++;
				break;

			case Close_Body: curledParentheses--;
				break;

			case Open_Parentheses: parentheses++;
				break;

			case Close_Parentheses: parentheses--;
				break;

			case Open_Bracket: brackets++;
				break;

			case Close_Bracket: brackets--;
				break;

			default: break;
		}
	}

	if ( parentheses != 0 )
		throw std::runtime_error ( "There is not enough " + std::string ( parentheses > 0 ? ")" : "(" ) + " in your code!" );

	if ( curledParentheses != 0 )
		throw std::runtime_error ( "There is not enough " + std::string ( ( curledParentheses > 0 ) ? "}" : "{" ) + " in your code!" );

	if ( brackets != 0 )
		throw std::runtime_error ( "There is not enough " + std::string ( ( brackets > 0 ) ? "]" : "[" ) + " in your code!" );
}

void ErrorFinderParser::findOperatorErrors ( const TokenTreeNode* tempParent )
{
	if ( tempParent->children[0]->is ( Variable_Definition ) )
		return;

	else if ( tempParent->children[0]->is ( Variable ) )
	{
		if ( !Parser::currentFunctionHasVariable ( tempParent->children[0]->value ) )
			if ( !Helper::vectorFind ( errors, "Line " + std::to_string ( tempParent->children[0]->line ) + ": Couldn't find variable or function named: " + tempParent->children[0]->value ) )
				errors.push_back ( "Line " + std::to_string ( tempParent->children[0]->line ) + ": Couldn't find variable or function named: " + tempParent->children[0]->value );
	}
	else if ( !Helper::vectorFind ( { Char, Int, Double, Float, Void, Struct, String }, tempParent->children[0]->additionalType ) )
		errors.push_back ( "Line " + std::to_string ( tempParent->children[0]->line ) + ": Assignment or mathematical functions must start with a value or a variable!" );
}
