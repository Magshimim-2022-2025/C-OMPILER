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

			TokenTreeNode* child = new TokenTreeNode(type, value, false);
			currentParent->addChild(child);

			if (type == TokenType::Function_Definition)
			{
				currentParent = child;
				tabs++;
			}

			i += 2;
			continue;
		}

		if (tokens[i].type != TokenType::Unknown)
		{
			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, false);
			currentParent->addChild(child);

			if (tokens[i].type == TokenType::Open_Parentheses || tokens[i].type == TokenType::Open_Body || Helper::vectorFind({ "if", "while", "for", "else", "else if" }, tokens[i].value))
			{
				currentParent = child;
				tabs++;

				isArgs = tokens[i].type == TokenType::Open_Parentheses;
			}

			else if (tokens[i].type == TokenType::Close_Parentheses || tokens[i].type == TokenType::Close_Body)
			{
				currentParent = currentParent->parent;

				if (tokens[i].type == TokenType::Close_Body)
					currentParent = currentParent->parent;

				tabs--;

				isArgs = tokens[i].type == TokenType::Close_Parentheses;
			}
		}
	}

	return root;
}