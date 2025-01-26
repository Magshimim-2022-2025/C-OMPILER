#pragma once

#include "Tokens.hpp"

class Parser
{
	private:
		static bool isArgs;
		static bool wasKeyword;
		static bool inFor;
		static size_t parentheses;
		static size_t curledParentheses;
		static size_t brakets;
		static size_t tempVars;
		static size_t operandsCounter;

		static std::string currentFunction;
		static std::deque<Token> tokens;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		static TokenTreeNode* parse(const std::deque<Token>& tokens);

	private:
		static size_t generateAST(size_t from = 0, size_t to = -1);

		static bool functionHasVariable(const std::string & funcName, const std::string& varName);
		static VariableType getVariableType(const std::string& funcName, const std::string& varName);
		static bool currentFunctionHasVariable(const std::string& varName);
		static VariableType currentFunctionGetVariableType(const std::string& varName);
		static void setVariableType(const std::string& funcName, const std::string& varName, VariableType type, bool isArg);
		static void currentFunctionSetVariableType(const std::string& varName, VariableType type, bool isArg);
		static void removeVariable(const std::string& funcName, const std::string& varName);
		static void currentFunctionRemoveVariable(const std::string& varName);

		static void handleTwoChildCommands();
		static bool handleDefinition(size_t& i);
		static void handleArguments(size_t& i);
		static void handleAssignment(size_t& i);
		static void handleComparison(size_t& i);
		static void handleCondition(size_t& i);
		static void handleArgumentTernary(size_t& i);
		static void handleAssignmentTernary(size_t& i, TokenTreeNode* value1, TokenTreeNode* value2);
		static void handleNormalTernary(size_t& i);
		static void handleTernary(size_t& i);
		static bool handleParentheses(size_t& i);
		static bool handleCall(size_t& i);
		static void handleDecInc(size_t& i);
		static bool handleOperator(size_t& i);
		static bool handleOperand(const size_t& i);
		static void handleFor(size_t& i);
		static void handleWhile(size_t& i);
		static void handleDoWhile(size_t& i);

		static void finalCorrections();

		static void removeNoneVariablesArguments();
		static void correctMathPriorities(TokenTreeNode* currentParent);
		static void correctParentheses(TokenTreeNode* currentParent);
		static void fixVariablesNames(TokenTreeNode* currentParent, const std::string& target, const std::string& replace);
		static void correctOperands(TokenTreeNode* currentParent);
		static void correctAssignment(TokenTreeNode* currentParent);
		static void correctOneChildCondition(TokenTreeNode* currentParent);
		static void changeValuesToBool(TokenTreeNode* currentParent);
};