#pragma once

#include "Tokens.hpp"

class Parser
{
	public:
		static void parse(size_t from = 0, size_t to = -1);

	private:
		static bool handleDefinition(size_t& i);
		static void handleArguments(size_t& i);

		static void handleAssignment(size_t& i);
		static void handleComparison(size_t& i);

		static void handleCondition(size_t& i);

		static void checkParentheses(TokenTreeNode* currentParent);
		static bool handleParentheses(size_t& i);
		static bool handleCall(size_t& i);
		static bool handleOperator(size_t& i);

		static bool handleOperand(size_t& i);
		static void handleAndOperand(size_t& i);
		static void handleOrOperand(size_t& i);

		static bool handleBody(size_t& i);
};

