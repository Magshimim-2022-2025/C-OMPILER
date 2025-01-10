#pragma once

#include "Tokens.hpp"

#include <iostream>
#include <string>
#include <deque>
#include <map>
#include <unordered_map>

struct FunctionInfo
{
	int stage = 1;
	int line = 0;
	std::deque<std::string> arguments;
	VariableType rType = Void;
	TokenTreeNode* start;

	FunctionInfo(int stage = 1, int line = 0, VariableType rType = Void, TokenTreeNode* start = nullptr) : stage(stage), rType(rType), start(start) {}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableStringTypes.at(info.rType) + " }";
		return os;
	}
};

class Globals
{
	public:
		static bool isArgs;
		static bool wasKeyword;
		static bool inFor;
		static int parentheses;
		static int curledParentheses;
		static int brakets;
		static int line;
		static int command;
		static int tabs;
		static int offset;
		static int bodyCount;
		static int tempVars;

		static std::deque<Token> tokens;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;

		static std::map<std::string, FunctionInfo> functions;
		static std::deque<std::string> errors;

		static std::deque<std::string> currentBody;
		static std::deque<std::string> currentContinue;
		static std::unordered_map<std::string, std::string> bodies;
		static std::map<std::string, std::pair<VariableType, int>> variables;
};
