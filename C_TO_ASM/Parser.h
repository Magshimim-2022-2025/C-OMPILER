#pragma once

#include "Tokens.hpp"
#include "Globals.hpp"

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

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		static TokenTreeNode* parse(void);
		static const std::map<std::string, std::pair<VariableType, int>> getVariables(void);

	private:
		static int generateAST(int from = 0, int to = -1);

		static bool functionHasVariable(const std::string & fname, const std::string& vname);
		static VariableType getVariableType(const std::string& fname, const std::string& vname);
		static bool currentFunctionHasVariable(const std::string& vname);
		static VariableType currentFunctionGetVariableType(const std::string& vname);
		static void setVariableType(const std::string& fname, const std::string& vname, VariableType type, bool isArg);
		static void currentFunctionSetVariableType(const std::string& vname, VariableType type, bool isArg);
		static void removeVariable(const std::string& fname, const std::string& vname);
		static void currentFunctionRemoveVariable(const std::string& vname);

		static void handleTwoChildCommands(void);
		static bool handleDefinition(int& i);
		static void handleArguments(int& i);
		static void handleAssignment(int& i);
		static void handleComparison(int& i);
		static void handleCondition(int& i);
		static bool handleParentheses(int& i);
		static bool handleCall(int& i);
		static void handleDecInc(int& i);
		static bool handleOperator(int& i);
		static bool handleOperand(int& i);
		static void handleFor(int& i);

		static void finalCorrections(void);

		static void removeNoneVariablesArguments(TokenTreeNode* currentParent);
		static void correctMathPriorities(TokenTreeNode* currentParent);
		static void correctParentheses(TokenTreeNode* currentParent);
		static void correctOperands(TokenTreeNode* currentParent);
		static void correctAssignment(TokenTreeNode* currentParent);
		static void correctOneChildCondition(TokenTreeNode* currentParent);
		static void changeValuesToBool(TokenTreeNode* currentParent);
};

