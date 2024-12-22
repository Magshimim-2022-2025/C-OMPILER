#pragma once

#include "Globals.hpp"

class Parser2
{
	private:
		static void handleIfParentheses(TokenTreeNode* currentParent);

		static bool handleIfDefinition(size_t& i);
		static bool handleIfCall(size_t& i);
		static bool handleIfOperator(size_t& i);
		static bool handleIfBody(size_t& i);

		static bool handleIfAndOperand(size_t& i);
		static bool handleIfOrOperand(size_t& i);
		static bool handleIfOperand(size_t& i);

	public:
		static void parse(size_t from = 0, size_t to = -1);
};