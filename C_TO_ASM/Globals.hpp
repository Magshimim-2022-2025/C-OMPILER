#pragma once

#include "Tokens.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <map>

struct FunctionInfo
{
	int stage = 1;
	int line = 0;
	std::vector<std::string> arguments;
	TokenType rType = TokenType::Void;
	TokenTreeNode* start;

	FunctionInfo(int stage = 1, int line = 0, TokenType rType = TokenType::Void, TokenTreeNode* start = nullptr) : stage(stage), rType(rType), start(start) {}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + stringTypes.at(info.rType) + " }";
		return os;
	}
};

class Globals
{
	public:
		static bool isArgs;
		static bool wasKeyword;
		static int parentheses;
		static int curledParentheses;
		static int brakets;
		static int line;
		static int command;
		static int tabs;
		static int offset;
		static int bodyCount;

		static std::vector<Token> tokens;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;

		static std::map<std::string, FunctionInfo> functions;
		static std::vector<std::string> errors;

		static std::vector<std::string> currentBody;
		static std::vector<std::string> conditionsList;
		static std::map<std::string, std::string> bodies;
		static std::map<std::string, std::pair<TokenType, int>> variables;
};
