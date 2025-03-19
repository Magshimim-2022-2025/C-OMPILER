#pragma once
#include "Tokens.hpp"

class Optimizer
{
	public:
		static void optimize(TokenTreeNode* root);

	private:
		static void removeUnusedVariables(TokenTreeNode* root, const TokenTreeNode* tempParent);
		static void removeUnusedFunctions(TokenTreeNode* tempParent);
		static void removeDuplicateReturns(TokenTreeNode* tempParent);
};
