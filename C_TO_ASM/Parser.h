#pragma once
#include "Tokens.hpp"
#include "Globals.hpp"
class Parser
{
	private:
		static size_t tempVars;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static TokenTreeNode* currentAction;

	public:
		static TokenTreeNode* parse();

	private:
		static size_t generateAST(size_t from = 0, size_t to = tokens.size());

		static std::string getCurrentFunction(TokenTreeNode* tempParent = Parser::currentParent);
		static bool functionHasVariable(const std::string& funcName, const std::string& varName);
		static VariableType getVariableType(const std::string& funcName, const std::string& varName);
		static bool currentFunctionHasVariable(const std::string& varName);
		static VariableType currentFunctionGetVariableType(const std::string& varName);
		static void setVariableType(const std::string& funcName, const std::string& varName, VariableType additionalType);
		static void currentFunctionSetVariableType(const std::string& varName, VariableType additionalType);
		static void removeVariable(const std::string& funcName, const std::string& varName);
		static void currentFunctionRemoveVariable(const std::string& varName);
};

