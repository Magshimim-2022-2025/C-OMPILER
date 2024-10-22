#include "Parser.h"

#include "Lexer.h"
#include "Helper.hpp"

std::map<std::string, std::pair<enum Types, bool>> Parser::variables;
std::vector<std::string> Parser::errors;

void Parser::FindErrors(TokenTreeNode* root)
{
	TokenTreeNode* currentParent = root;

	if (Helper::vectorFind(assignmentOperators, currentParent->token.value))
	{
		if (currentParent->children[0]->token.type == TokenType::Variable)
		{
			
		}
		std::vector<std::string> functionDef = { root->token.value.substr(0, root->token.value.find(' ')), root->token.value.substr(root->token.value.find(' ') + 1) };
		
		for (size_t i = 0; i < currentParent->children.size(); i++)
		{
			if (currentParent->children[i]->token.value == "return")
			{
				switch (switch_on)
				{
				default:
					break;
				}
			}
		}
	}

}

TokenTreeNode* Parser::Parse(std::vector<Token> tokens)
{
	TokenTreeNode* root = new TokenTreeNode(TokenType::Unknown, "root", false);
	TokenTreeNode* currentParent = root;

	bool isArgs = false;
	bool wasKeyword = false;
	int parentheses = 0, curledParentheses = 0, brakets = 0;

	for (size_t i = 0; i < tokens.size(); i++)
	{
		if (currentParent == nullptr)
			continue;

		switch (tokens[i].type)
		{
			case TokenType::Open_Body:
				curledParentheses++;
				break;

			case TokenType::Close_Body:
				curledParentheses--;
				break;

			case TokenType::Open_Parentheses:
				parentheses++;
				break;

			case TokenType::Close_Parentheses:
				parentheses--;
				break;

			case TokenType::Open_Bracket:
				brakets++;
				break;

			case TokenType::Close_Bracket:
				brakets--;
				break;

			default:
				break;
		}

		if (i + 2 < tokens.size() && tokens[i].type == TokenType::Type && tokens[i + 1].type == TokenType::Variable)
		{
			std::string value = tokens[i].value + " " + tokens[i + 1].value;
			TokenType type = tokens[i + 2].type == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;

			TokenTreeNode* child = new TokenTreeNode(type, value, isArgs);
			currentParent->addChild(child);

			Parser::variables.insert(std::make_pair(tokens[i + 1].value, std::make_pair(strTypes.at(tokens[i].value), type == TokenType::Function_Definition)));

			if (type == TokenType::Function_Definition)
				currentParent = child;

			i++;
			continue;
		}

		if (Helper::vectorFind({ TokenType::Assignment, TokenType::Comparison, TokenType::Operator }, tokens[i].type))
		{
			TokenTreeNode* temp = currentParent->children.back();
			currentParent->children.pop_back();

			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, isArgs);
			currentParent->addChild(child);
			currentParent = child;

			currentParent->addChild(temp);

			child = new TokenTreeNode(tokens[i + 1].type, tokens[i + 1].value, isArgs);
			currentParent->addChild(child);


			wasKeyword = true;

			if (currentParent->parent->token.type == TokenType::Open_Parentheses)
				currentParent = currentParent->parent;

			i++;
			continue;
		}

		else if (tokens[i].type == TokenType::Line_End && wasKeyword)
		{
			wasKeyword = false;
			currentParent = currentParent->parent;
		}

		else if (tokens[i].type != TokenType::Unknown)
		{
			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, false);
			currentParent->addChild(child);

			if (Helper::vectorFind({ TokenType::Open_Parentheses, TokenType::Open_Body }, tokens[i].type) || Helper::vectorFind(keywords, tokens[i].value))
			{
				currentParent = child;

				if (Helper::vectorFind(keywords, tokens[i].value))
					wasKeyword = true;

				if (child->parent->token.type == TokenType::Function_Definition && child->parent->children[0] == child)
				{
					child->token = Token("", TokenType::Arguments);
					isArgs = true;
				}
			}

			else if (Helper::vectorFind({ TokenType::Close_Parentheses, TokenType::Close_Body }, tokens[i].type))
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
			}
		}
	}

	if (parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? ")" : "(") + " in your code!");

	if (curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? "}" : "{") + " in your code!");

	if (brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? "]" : "[") + " in your code!");

	return root;
}