#pragma once
#include "Tokens.hpp"
#include "Globals.hpp"

#include <functional>

class Parser
{
	private:
		static size_t tempVars;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static TokenTreeNode* currentAction;
		static std::map<TokenType, std::function<void ( size_t& )>> heatmap;

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		static TokenTreeNode* parse ();

	private:
		static size_t generateAST ( size_t from = 0, size_t to = tokens.size () );

		static std::string getCurrentFunction ( TokenTreeNode* tempParent = currentParent );
		static bool functionHasVariable ( const std::string& funcName, const std::string& varName );
		static VariableType getVariableType ( const std::string& funcName, const std::string& varName );
		static bool currentFunctionHasVariable ( const std::string& varName );
		static VariableType currentFunctionGetVariableType ( const std::string& varName );
		static void setVariableType ( const std::string& funcName, const std::string& varName, VariableType additionalType );
		static void currentFunctionSetVariableType ( const std::string& varName, VariableType additionalType );
		static void removeVariable ( const std::string& funcName, const std::string& varName );
		static void currentFunctionRemoveVariable ( const std::string& varName );

		static void handleParentheses ( size_t& i, bool hasOpen = true );
		static void handlePBC ( const size_t& i );
		static void handleArguments ( size_t& i );
		static void handleVariableDefinition ( const size_t& i );
		static void handleFunctionDefinition ( size_t& i );
		static void handleAssignmentWithOperator ( const size_t& i, TokenTreeNode* temp );
		static void handleAssignment ( size_t& i );
		static void handleBitMathOperator ( size_t& i );
		static void handleCall ( size_t& i );
		static void handleReturn ( size_t& i );
		static void handleKeyword ( size_t& i );

		static void handleComparison ( size_t& i );
		static void handleLogicalOperand ( const size_t& i );
		static void handleCondition ( size_t& i );
		static size_t getTernaryDividor ( const size_t& i );
		static size_t getTernaryEnd ( size_t dividor );
		static void handleCallTernary ( size_t& i, size_t dividor, size_t end );
		static void handleTernary ( size_t& i );

		static size_t findNextSemicolon ( size_t i );
		static void handleFor ( size_t& i );
		static void handleWhile ( size_t& i );
		static void handleDoWhile ( size_t& i );
		static void handleLoop ( size_t& i );

		static void finalCorrections ();
		static void correctMathPriorities ( TokenTreeNode* tempParent );
		static void correctParentheses ( TokenTreeNode* tempParent );
		static void removeNoneVariablesArguments ();
		static void fixVariables ( TokenTreeNode* tempParent, const std::string& target, const std::string& replace );
		static void correctOperands ( TokenTreeNode* tempParent );
		static void correctAssignment ( TokenTreeNode* tempParent );
		static void correctOneChildCondition ( TokenTreeNode* tempParent );
		static void changeValuesToBool ( TokenTreeNode* tempParent );
};
