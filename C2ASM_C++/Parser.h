#pragma once

#include "Tokens.hpp"

#include <map>
#include <utility>

struct FunctionInfo
{
	int stage = 1;
	int line = 0;
	std::vector<std::string> arguments;
	TokenType rType = TokenType::Void;
	TokenTreeNode* start;

	FunctionInfo (int stage = 1, int line = 0, TokenType rType = TokenType::Void, TokenTreeNode* start = nullptr) : stage(stage), rType(rType), start(start) {}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + TokenTypestr.at(info.rType) + " }";
		return os;
	}
};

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

		static std::map<std::string, FunctionInfo> functions;
		static std::map<std::string, TokenType> variables;
		static std::vector<std::string> errors;

		static TokenTreeNode* parse(std::vector<Token> tokens);
};

