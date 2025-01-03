#pragma once

#include "Globals.hpp"

class ErrorFinderParser
{
	public:
		static void findErrors(TokenTreeNode* currentParent);

		static void checkParenthesis(void);

	private:
		static void countParenthesis(void);

		static VariableType findOprtatorType(TokenTreeNode* tempParent);
		static void findAssignmentErrors(TokenTreeNode* currentParent, VariableType type);
		static void findOperatorErrors(TokenTreeNode* currentParent);
};

