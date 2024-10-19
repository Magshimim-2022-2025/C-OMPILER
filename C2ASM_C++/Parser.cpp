#include "Helper.hpp"
#include "Parser.h"

TokenTreeNode* Parser::Parse(std::vector<Token> tokens)
{
	TokenTreeNode* root = new TokenTreeNode(TokenType::Unknown, "root", false);
	TokenTreeNode* currentParent = root;

	int tabs = 0;
	bool isArgs = false;

	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (currentParent == nullptr)
			continue;

		if (i + 2 < tokens.size() && tokens[i].type == TokenType::Type && tokens[i + 1].type == TokenType::Variable)
		{
			std::string value = tokens[i].value + " " + tokens[i + 1].value;
			TokenType type = tokens[i + 2].type == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;

			TokenTreeNode* child = new TokenTreeNode(type, value, isArgs);
			currentParent->addChild(child);

			if (type == TokenType::Function_Definition)
			{
				currentParent = child;
				tabs++;
			}

			i++;
			continue;
		}

		if (tokens[i].type == TokenType::Assignment)
		{
			TokenTreeNode* temp = currentParent->children.back();
			currentParent->children.pop_back();

			TokenTreeNode* child = new TokenTreeNode(TokenType::Assignment, tokens[i].value, isArgs);
			currentParent = child;

			child = new TokenTreeNode(tokens[i + 1].type, tokens[i + 1].value, isArgs);
			currentParent->addChild(child);
			currentParent->addChild(temp);

			currentParent = currentParent->parent;

			continue;
		}

		else if (tokens[i].type != TokenType::Unknown)
		{
			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, false);
			currentParent->addChild(child);

			if (tokens[i].type == TokenType::Open_Parentheses || tokens[i].type == TokenType::Open_Body || Helper::vectorFind({ "if", "while", "for", "else", "else if" }, tokens[i].value))
			{
				currentParent = child;
				tabs++;

				if (child->parent->token.type == TokenType::Function_Definition && child->parent->children[0] == child)
				{
					child->token = Token("", TokenType::Arguments);
					isArgs = true;
				}
			}

			else if (tokens[i].type == TokenType::Close_Parentheses || tokens[i].type == TokenType::Close_Body)
			{
				if (tokens[i].type == TokenType::Close_Parentheses)
				{
					delete currentParent->children[currentParent->children.size() - 1];
					currentParent->children.pop_back();
					isArgs = false;
				}

				currentParent = currentParent->parent;

				if (tokens[i].type == TokenType::Close_Body)
					currentParent = currentParent->parent;

				tabs--;
			}
		}
	}

	return root;
}