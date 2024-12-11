#pragma once

#include "Globals.hpp"

#include <utility>

class Parser
{
	private:
		static void findErrors(TokenTreeNode* tempParent);
		static TokenType findOprtatorType(TokenTreeNode* tempParent);
		static void findAssignmentErrors(TokenTreeNode* tempParent, TokenType generalType);

		static void definitionsHander(size_t i);
		static void callingHandler(size_t i);
		static void operatorsHandler(size_t i);
		static void bodiesHandler(size_t i);

		static void handleAndOperand(size_t i);
		static void handleOrOperand(size_t& i);
		static void operandsHandler(size_t& i);

		static void hasAllParentheses(void);

	public:
		static void parse(size_t from = 0, size_t to = -1);
};

