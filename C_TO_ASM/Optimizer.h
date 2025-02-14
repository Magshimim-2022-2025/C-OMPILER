#pragma once
#include "Tokens.hpp"

class Optimizer
{
	public:
		static void optimize(TokenTreeNode* root);

	private:
		static bool hasToken(const TokenTreeNode* tempParent, const Token& target);
		static void removeUnusedVariables(TokenTreeNode* tempParent);
		static void removeUnusedFunctions(TokenTreeNode* tempParent);
		static void removeDuplicateReturns(TokenTreeNode* tempParent);
};
