#include "Optimizer.h"
#include "Parser.h"

void Optimizer::optimize(TokenTreeNode* root)
{
	removeUnusedVariables(root, root);
	removeUnusedFunctions(root);
	removeDuplicateReturns(root);
}

void Optimizer::removeUnusedVariables(TokenTreeNode* root, const TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(const TokenTreeNode* child : tempParent->children)
		removeUnusedVariables(root, child);

	if (!tempParent->children.empty() && tempParent->children[0]->is(Variable_Definition))
	{
		if (!root->hasToken(Token(tempParent->children[0]->value, 0, Variable)))
		{
			Parser::removeVariable(Parser::getCurrentFunction(tempParent->children[0]).name, tempParent->children[0]->value);
			functions.at(Parser::getCurrentFunction(tempParent->children[0]).name).currentOffset -= typeByteSize.at(tempParent->children[0]->additionalType);
			
			tempParent->parent->removeAndDelete(tempParent->i);
		}
	}
}

void Optimizer::removeUnusedFunctions(TokenTreeNode* root)
{

	for (const TokenTreeNode* child : root->children)
	{
		if (child->is(Function_Definition) && !child->is("main"))
		{
			bool found = false;

			for (const TokenTreeNode* child2 : root->children)
				if (child2->hasToken(Token(child->value, 0, Function_Call)))
					found = true;

			if (!found)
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
