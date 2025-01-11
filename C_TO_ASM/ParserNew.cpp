#include "ParserNew.h"

std::vector<void(*)(Token)> ParserNew::functions = {ParseFor, ParseDefinition, ParseArguments, ParseAssignments, ParseComparisons, ParseConditions, ParseParentheses, ParseCall, ParseDecInc, ParseOperators, ParseOperands, handleTwoChildCommands};


void ParserNew::parse()
{
	generateAst();
}

void ParserNew::generateAst()
{	
	for(Token t : Globals::tokens)
	{
		
	}
}