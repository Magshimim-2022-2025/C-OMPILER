#include "Parser.h"

#include "Lexer.h"
#include "Helper.hpp"

std::map<std::string, std::pair<enum TokenType, bool>> Parser::variables;
std::vector<std::string> Parser::errors;

void Parser::FindErrors(TokenTreeNode* currentParent)
{
	for (auto* child : currentParent->children)
	{
		Parser::FindErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->token.value) || Helper::vectorFind(assignmentOperators, child->token.value) || Helper::vectorFind(comparisonOperators, child->token.value))
			Parser::FindAssignmentErrors(child, Parser::FindOprtatorType(child));
	}
}

TokenType Parser::FindOprtatorType(TokenTreeNode* currentParent)
{
	if (currentParent->children[0]->token.type == TokenType::Variable_Definition)
		return strTypes.at(currentParent->children[0]->token.value.substr(0, currentParent->children[0]->token.value.find(' ')));

	if (currentParent->children[0]->token.type == TokenType::Variable)
		return Parser::variables.at(currentParent->children[0]->token.value).first;

	if (!Helper::vectorFind({ TokenType::Bool, TokenType::Char, TokenType::Int, TokenType::Double, TokenType::Float, TokenType::Void, TokenType::Struct, TokenType::String }, currentParent->children[0]->token.type))
	{
		Parser::errors.push_back("Assignment or mathematical functions must start with a value or a variable! ( line " + std::to_string(currentParent->children[0]->line) + " )");
		return TokenType::Unknown;
	}

	return currentParent->children[0]->token.type;
}

void Parser::FindAssignmentErrors(TokenTreeNode* currentParent, TokenType type)
{
	if (currentParent == nullptr)
		return;

	TokenTreeNode* first = currentParent->children[0];
	TokenTreeNode* second = currentParent->children[1];

	TokenType firstTp = first->token.type, secondTp = second->token.type;

	if (firstTp == TokenType::Variable_Definition)
		 firstTp = strTypes.at(first->token.value.substr(0, first->token.value.find(' ')));
		
	if (firstTp == TokenType::Variable)
		firstTp = Parser::variables.at(first->token.value).first;

	if (secondTp == TokenType::Variable)
		secondTp = Parser::variables.at(first->token.value).first;

	if (Helper::vectorFind(arithmeticOperators, second->token.value) || Helper::vectorFind(assignmentOperators, second->token.value) || Helper::vectorFind(comparisonOperators, second->token.value))
		Parser::FindAssignmentErrors(second, type);

	if (firstTp != type)
		Parser::errors.push_back("Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(firstTp) + " ( line " + std::to_string(currentParent->children[0]->line) + ")");

	if (secondTp != type)
		Parser::errors.push_back("Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(secondTp) + " ( line " + std::to_string(currentParent->children[0]->line) + ")");

}

TokenTreeNode* Parser::Parse(std::vector<Token> tokens)
{
	TokenTreeNode* root = new TokenTreeNode(TokenType::Unknown, "root", false, 0);
	TokenTreeNode* currentParent = root;

	bool isArgs = false;
	bool wasKeyword = false;
	int parentheses = 0, curledParentheses = 0, brakets = 0;
	int line = 0;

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

		if (tokens[i].value == "\\n")
			line++;

		if (i + 2 < tokens.size() && tokens[i].type == TokenType::Type && tokens[i + 1].type == TokenType::Variable)
		{
			std::string value = tokens[i].value + " " + tokens[i + 1].value;
			TokenType type = tokens[i + 2].type == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;

			TokenTreeNode* child = new TokenTreeNode(type, value, isArgs, line);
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

			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, isArgs, line);
			currentParent->addChild(child);
			currentParent = child;

			currentParent->addChild(temp);

			child = new TokenTreeNode(tokens[i + 1].type, tokens[i + 1].value, isArgs, line);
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
			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, false, line);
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

	Parser::FindErrors(root);
	return root;
}