#pragma once

#include "Tokens.hpp"
#include "Globals.hpp"

struct FunctionInfo
{
	int stage = 1;
	int line = 0;
	std::deque<std::string> arguments;
	std::map<std::string, VariableType> variables;

	VariableType rType = Void;
	TokenTreeNode* start;

	FunctionInfo(int stage = 1, int line = 0, VariableType rType = Void, TokenTreeNode* start = nullptr) : stage(stage), rType(rType), start(start) {}

	bool hasVariable(const std::string& name) const
	{
		return this->variables.find(name) != this->variables.end();
	}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableStringTypes.at(info.rType) + " }";
		return os;
	}
};

class Parser
{
	private:
		static bool isArgs;
		static bool wasKeyword;
		static bool inFor;
		static int parentheses;
		static int curledParentheses;
		static int brakets;
		static int tempVars;
		static int operandsCounter;

		static std::string currentFunction;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static std::map<std::string, FunctionInfo> functions;

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		static TokenTreeNode* parse(void);
		static const std::map<std::string, VariableType> getVariables(void);

	private:
		static size_t generateAST(size_t from = 0, size_t to = -1);

		static bool functionHasVariable(const std::string & fname, const std::string& vname);
		static VariableType getVariableType(const std::string& fname, const std::string& vname);
		static bool currentFunctionHasVariable(const std::string& vname);
		static VariableType currentFunctionGetVariableType(const std::string& vname);
		static void setVariableType(const std::string& fname, const std::string& vname, VariableType type);
		static void currentFunctionSetVariableType(const std::string& vname, VariableType type);
		static void removeVariable(const std::string& fname, const std::string& vname);
		static void currentFunctionRemoveVariable(const std::string& vname);

		static void handleTwoChildCommands(void);
		static bool handleDefinition(size_t& i);
		static void handleArguments(size_t& i);
		static void handleAssignment(size_t& i);
		static void handleComparison(size_t& i);
		static void handleCondition(size_t& i);
		static bool handleParentheses(size_t& i);
		static bool handleCall(size_t& i);
		static void handleDecInc(size_t& i);
		static bool handleOperator(size_t& i);
		static bool handleOperand(size_t& i);
		static void handleFor(size_t& i);

		static void finalCorrections(void);

		static void removeNoneVariablesArguments(TokenTreeNode* currentParent);
		static void correctMathPriorities(TokenTreeNode* currentParent);
		static void correctParentheses(TokenTreeNode* currentParent);
		static void correctOperands(TokenTreeNode* currentParent);
		static void correctAssignment(TokenTreeNode* currentParent);
		static void correctOneChildCondition(TokenTreeNode* currentParent);
		static void changeValuesToBool(TokenTreeNode* currentParent);
};

