#include "Optimizer.h"

void Optimizer::optimize(TokenTreeNode* root)
{
	removeUnusedVariables(root);
	removeUnusedFunctions(root);
	removeDuplicateReturns(root);
}

bool Optimizer::hasToken(const TokenTreeNode* tempParent, const Token& target)
{
	if(tempParent == nullptr)
		return false;

	if(tempParent->value == target.value && tempParent->type == target.type)
		return true;

	for(const TokenTreeNode* child : tempParent->children)
		if(hasToken(child, target))
			return true;

	return false;
}

void Optimizer::removeUnusedVariables(TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(TokenTreeNode* child : tempParent->children)
		removeUnusedVariables(child);

	if(!tempParent->children.empty() && tempParent->children[0]->is(Variable_Definition))
	{
		const Token& target = Token(tempParent->children[0]->value, 0, Variable);

		bool found = false;
		for(const TokenTreeNode* child : tempParent->parent->children)
			if(child->i != tempParent->i && hasToken(child, target))
				found = true;

		if(!found)
			tempParent->parent->removeAndDelete(tempParent->i);
	}
}

void Optimizer::removeUnusedFunctions(TokenTreeNode* root)
{
	for(const TokenTreeNode* child : root->children)
	{
		if(child->is(Function_Definition) && !child->is("main"))
		{
			bool found = hasToken(child, Token(child->value, 0, Function_Call));

			for(const TokenTreeNode* child1 : root->children)
				if(child1->i != child->i && hasToken(child1, Token(child->value, 0, Function_Call)))
					found = true;

			if(!found)
				root->removeAndDelete(child->i);
		}
	}
}

void Optimizer::removeDuplicateReturns(TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(TokenTreeNode* child : tempParent->children)
		removeDuplicateReturns(child);

	for(const auto* child : tempParent->children)
		if(child != nullptr && child->is("return"))
			for(long long i = child->i + 1; i < tempParent->children.size(); i++)
				if (!tempParent->children[i]->is(Close_Body))
					tempParent->removeAndDelete(i);
}
