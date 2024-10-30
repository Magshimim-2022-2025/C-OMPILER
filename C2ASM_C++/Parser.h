#pragma once

#include "Tokens.hpp"

#include <map>
#include <utility>

class Parser
{
	private:
		static bool isArgs;
		static bool wasKeyword;
		static int parentheses, curledParentheses, brakets;
		static int line;

		static std::vector<Token> tokens;

		static void findErrors(TokenTreeNode* tempParent);
		static TokenType findOprtatorType(TokenTreeNode* tempParent);
		static void findAssignmentErrors(TokenTreeNode* tempParent, TokenType type);

		static void definitionsHander(int i);
		static void operatorsHandler(int i);
		static void bodiesHandler(int i);
		static void operandsHandler(int i);
		

	public:
		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static std::map<std::string, std::pair<enum TokenType, bool>> variables;
		static std::vector<std::string> errors;

		static TokenTreeNode* parse(std::vector<Token> tokens);
};

