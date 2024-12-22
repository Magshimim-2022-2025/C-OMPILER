#pragma once

#include "Globals.hpp"

class ErrorFinderParser
{
	public:
		static void findErrors(TokenTreeNode* currentParent);

		static void checkParenthesis(void);

	private:
		static void countParenthesis(void);

		static TokenType findOprtatorType(TokenTreeNode* tempParent);
		static void findAssignmentErrors(TokenTreeNode* currentParent, TokenType generalType);
		static void findOperatorErrors(TokenTreeNode* currentParent);
};

