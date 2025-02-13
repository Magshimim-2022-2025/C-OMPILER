#include "Optimizer.h"

void Optimizer::optimize(TokenTreeNode* root)
{
	removeUnusedVariables(root);
	//removeDuplicateReturns(root);
}

bool Optimizer::hasToken(const TokenTreeNode* tempParent, const std::string& target)
{
	if (tempParent == nullptr)
		return false;

	if (tempParent->value == target)
		return true;

	for (const TokenTreeNode* child : tempParent->children)
		if(hasToken(child, target))
			return true;

	return false;
}

void Optimizer::removeUnusedVariables(TokenTreeNode* tempParent)
{
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		removeUnusedVariables(child);

	if (!tempParent->children.empty() && tempParent->children[0]->is(Variable_Definition))
	{
		std::string target = tempParent->children[0]->value;

		bool found = false;
		for (const TokenTreeNode* child : tempParent->parent->children)
			if (child->i != tempParent->i && hasToken(child, target))
				found = true;

		if (!found)
			tempParent->parent->removeAndDelete(tempParent->i);
	}
}

void Optimizer::removeDuplicateReturns(TokenTreeNode* tempParent)
{
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		removeDuplicateReturns(child);

	for (const auto* child : tempParent->children)
		if (child->is("return"))
			for (long long i = child->i + 1; i < tempParent->children.size(); i++)
				tempParent->removeAndDelete(i);



}
