#pragma once

#include "Tokens.hpp"
#include "Globals.hpp"

class Parser1
{
	private:
		static size_t tempVars;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static TokenTreeNode* currentAction;

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		static TokenTreeNode* parse();

	private:
		static size_t generateAST(size_t from = 0, size_t to = -1);

		static std::string getCurrentFunction(TokenTreeNode* tempParent = Parser1::currentParent);
		static bool functionHasVariable(const std::string & funcName, const std::string& varName);
		static VariableType getVariableType(const std::string& funcName, const std::string& varName);
		static bool currentFunctionHasVariable(const std::string& varName);
		static VariableType currentFunctionGetVariableType(const std::string& varName);
		static void setVariableType(const std::string& funcName, const std::string& varName, VariableType additionalType);
		static void currentFunctionSetVariableType(const std::string& varName, VariableType additionalType);
		static void removeVariable(const std::string& funcName, const std::string& varName);
		static void currentFunctionRemoveVariable(const std::string& varName);

		static void handleTwoChildCommands();
		static bool handleDefinition(size_t& i);//
		static void handleArguments(size_t& i);//
		static void handleAssignment(size_t& i);//
		static void handleComparison(size_t& i);//
		static void handleCondition(size_t& i);//
		static void handleCallTernary(size_t& i, size_t j, size_t lineEnd);//
		static void handleTernary(size_t& i);//
		static bool handleParentheses(size_t& i, bool hasOpen = true);//
		static bool handleCall(size_t& i);//
		static void handleDecInc(size_t& i);//
		static bool handleOperator(size_t& i);//
		static bool handleOperand(const size_t& i);//
		static void handleFor(size_t& i);//
		static void handleWhile(size_t& i);//
		static void handleDoWhile(size_t& i);//
		static void handleReturn(size_t& i);//

		static void finalCorrections();

		static void correctMathPriorities(TokenTreeNode* currentParent);
		static void correctParentheses(TokenTreeNode* currentParent);
		static void removeNoneVariablesArguments();
		static void fixVariables(TokenTreeNode* currentParent, const std::string& target, const std::string& replace);
		static void correctOperands(TokenTreeNode* currentParent);
		static void correctAssignment(TokenTreeNode* currentParent);
		static void correctOneChildCondition(TokenTreeNode* currentParent);
		static void changeValuesToBool(TokenTreeNode* currentParent);
};