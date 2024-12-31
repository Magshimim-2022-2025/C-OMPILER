#pragma once

#include "Tokens.hpp"

class Parser
{
	public:
		static void parse(void);

	private:
		static size_t operandsCounter;

		static void generateAST(size_t from = 0, size_t to = -1);

		static bool handleDefinition(size_t& i);
		static void handleArguments(size_t& i);
		static void handleAssignment(size_t& i);
		static void handleComparison(size_t& i);
		static void handleCondition(size_t& i);
		static bool handleParentheses(size_t& i);
		static bool handleCall(size_t& i);
		static bool handleOperator(size_t& i);
		static bool handleOperand(size_t& i);
		static void handleFor(size_t& i);

		static void finalCorrections(void);

		static void correctParentheses(TokenTreeNode* currentParent);
		static void correctOperands(TokenTreeNode* currentParent);
		static void correctAssignment(TokenTreeNode* currentParent);
		static void correctOperandsMoreTerms(TokenTreeNode* currentParent);
		static TokenTreeNode* correctAnd(TokenTreeNode* currentParent, size_t i);
		static TokenTreeNode* correctOr(TokenTreeNode* currentParent, size_t i);
		static void correctOneChildCondition(TokenTreeNode* currentParent);
		static void correctParents(TokenTreeNode* currentParent);
};

