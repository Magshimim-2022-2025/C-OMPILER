#pragma once

#include "Tokens.hpp"

#include <map>
#include <utility>

class Parser
{
	private:
		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;

		static bool isArgs;
		static bool wasKeyword;
		static int parentheses, curledParentheses, brakets;
		static int line;

		static std::vector<Token> tokens;

		static void FindErrors(TokenTreeNode* tempParent);
		static TokenType FindOprtatorType(TokenTreeNode* tempParent);
		static void FindAssignmentErrors(TokenTreeNode* tempParent, TokenType type);

		static void DefinitionsHander(int i);
		static void OperatorsHandler(int i);
		static void BodiesHandler(int i);
		static void OperandsHandler(int i);
		

	public:
		static std::map<std::string, std::pair<enum TokenType, bool>> variables;
		static std::vector<std::string> errors;

		static TokenTreeNode* Parse(std::vector<Token> tokens);
};

