#pragma once

#include "Tokens.hpp"

#include <map>
#include <utility>

class Parser
{
	private:
		static void FindErrors(TokenTreeNode* currentParent);
		static TokenType FindOprtatorType(TokenTreeNode* currentParent);
		static void FindAssignmentErrors(TokenTreeNode* currentParent, TokenType type);
		

	public:
		static std::map<std::string, std::pair<enum TokenType, bool>> variables;
		static std::vector<std::string> errors;

		static TokenTreeNode* Parse(std::vector<Token> tokens);
};

