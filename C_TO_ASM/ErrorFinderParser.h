#pragma once

#include "parser.h"

class ErrorFinderParser
{
	public:
		static void findErrors ( const TokenTreeNode* tempParent );

		static void checkParenthesis ();

	private:
		static VariableType findOperatorType ( const TokenTreeNode* tempParent );
		static void findAssignmentErrors ( const TokenTreeNode* tempParent, VariableType additionalType );
		static void findOperatorErrors ( const TokenTreeNode* tempParent );
};
