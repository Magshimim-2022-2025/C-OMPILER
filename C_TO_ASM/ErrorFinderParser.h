#pragma once

#include "Parser.h"

class ErrorFinderParser
{
	public:
		static void findErrors(const TokenTreeNode* currentParent);

		static void checkParenthesis();

	private:
		static void countParenthesis();

		static VariableType findOperatorType(const TokenTreeNode* tempParent);
		static void findAssignmentErrors(const TokenTreeNode* currentParent, VariableType type);
		static void findOperatorErrors(const TokenTreeNode* currentParent);
};

