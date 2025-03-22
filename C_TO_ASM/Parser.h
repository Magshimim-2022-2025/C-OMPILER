#pragma once
#include "Tokens.hpp"
#include "Globals.hpp"

#include <functional>

class Parser
{
	private:
		static size_t tempVars;
		static size_t varCounter;
		static size_t funcCounter;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;
		static TokenTreeNode* currentAction;
		static std::deque<TokenTreeNode*> lastPBC;

		static std::map<TokenType, std::function<void (size_t&)>> heatmap;

		friend class ErrorFinderParser;
		friend class Synthesizer;

	public:
		/// <summary>
		/// A function which generates an AST Token tree from all tokens.
		/// </summary>
		/// <returns>The root of the generated AST Token tree</returns>
		static TokenTreeNode* parse();

	private:
		/// <summary>
		/// A function which generates an AST Token tree within the given range.
		/// </summary>
		/// <param name="from"></param>
		/// <param name="to"></param>
		/// <returns></returns>
		static size_t generateAST(size_t from = 0, size_t to = tokens.size());

	public:
		/// <summary>
		/// A function which returns the parent function's name and rtype to the given token.
		/// </summary>
		/// <param name="tempParent">The token to look for the parent function</param>
		/// <returns>The parent function's name and rtype</returns>
		static FunctionHeader getCurrentFunction(TokenTreeNode* tempParent = currentParent);

	private:
		/// <summary>
		/// A function which returns whether a given function has a given variable.
		/// </summary>
		/// <param name="funcName">The function's name</param>
		/// <param name="varName">The variable's name</param>
		/// <returns>Whether the given function has the given variable</returns>
		static bool functionHasVariable(const std::string& funcName, const std::string& varName);

		/// <summary>
		/// A function which returns the type of the given variable ( If exists )
		/// </summary>
		/// <param name="funcName">The function's name</param>
		/// <param name="varName">The variable's name</param>
		/// <returns>The variable's type ( If exists )</returns>
		static VariableType getVariableType(const std::string& funcName, const std::string& varName);

		/// <summary>
		/// A function which returns whether the current function has a given variable.
		/// </summary>
		/// <param name="varName">The variable's name</param>
		/// <returns>Whether the current function has the given variable</returns>
		static bool currentFunctionHasVariable(const std::string& varName);

		/// <summary>
		/// A function which returns the type of a given variable.
		/// </summary>The variable's type
		/// <param name="varName">The variable's name</param>
		/// <returns></returns>
		static VariableType currentFunctionGetVariableType(const std::string& varName);

		/// <summary>
		/// A function which sets adds a given variable to a given function.
		/// </summary>
		/// <param name="funcName">The function's name</param>
		/// <param name="varName">The variable's name</param>
		/// <param name="additionalType">The variable's type</param>
		static void setVariableType(const std::string& funcName, const std::string& varName, VariableType additionalType);

		/// <summary>
		/// A function which resets a given variable's type.
		/// </summary>
		/// <param name="varName">The variable's name</param>
		/// <param name="additionalType">The variable's type</param>
		static void currentFunctionSetVariableType(const std::string& varName, VariableType additionalType);

	public:
		/// <summary>
		/// A function which removes a given variable from a given function.
		/// </summary>
		/// <param name="funcName">The function's name</param>
		/// <param name="varName">The variable's name</param>
		static void removeVariable(const std::string& funcName, const std::string& varName);

		/// <summary>
		/// A function which removes a given variable from the current function.
		/// </summary>
		/// <param name="varName">The variable's name</param>
		static void currentFunctionRemoveVariable(const std::string& varName);

	public:
		/// <summary>
		/// A function which handles Parentheses within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		/// <param name="hasOpen">Whether the check starts with (</param>
		static void handleParentheses(size_t& i, bool hasOpen = true);

		/// <summary>
		/// A function which handles Parentheses, Brackets, Curled Parentheses within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handlePBC(const size_t& i);

		/// <summary>
		/// A function which handles Function Definition's and Function Call's arguments within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleArguments(size_t& i);

		/// <summary>
		/// A function which handles Variable Definitions within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleVariableDefinition(const size_t& i);

		/// <summary>
		/// A function which handles Function Definitions within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleFunctionDefinition(size_t& i);

		/// <summary>
		/// A function which handles Assignments with bit / math operators within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleAssignmentWithOperator(const size_t& i);

		/// <summary>
		/// A function which handle Assignments within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleAssignment(size_t& i);

		/// <summary>
		/// A function which handles bit / math operators within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleBitMathOperator(size_t& i);

		/// <summary>
		/// A function which handles Function Calls within the tokens list.
		/// </summary>
		/// <param name="i">the start index</param>
		static void handleCall(size_t& i);

		/// <summary>
		/// A function which handles "return"s within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleReturn(size_t& i);

		/// <summary>
		/// A function which handles Keywords within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleKeyword(size_t& i);

		/// <summary>
		/// A function which handles Comparisons within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleComparison(size_t& i);

		/// <summary>
		/// A function which handles LogOPs within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleLogicalOperand(const size_t& i);

		/// <summary>
		/// A function which handles Conditions within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleCondition(size_t& i);

		/// <summary>
		/// A function which returns the index of the next ternary dividor :.
		/// </summary>
		/// <param name="i">The start index</param>
		/// <returns>The index of the next ternary dividor</returns>
		static size_t getTernaryDividor(const size_t& i);

		/// <summary>
		/// A function which returns the index of the end of a C Ternary Term
		/// </summary>
		/// <param name="dividor">The start index</param>
		/// <returns>The index of the end of the ternary</returns>
		static size_t getTernaryEnd(size_t dividor);

		/// <summary>
		/// A function which handles a Function Call which has C Ternary Terms within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		/// <param name="dividor">The ternary dividor index</param>
		/// <param name="end">The ternary end dividor</param>
		static void handleCallTernary(size_t& i, size_t dividor, size_t end);

		/// <summary>
		/// A function which handles a C Ternary Term within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleTernary(size_t& i);

		/// <summary>
		/// A function which returns the index of the next semicolon.
		/// </summary>
		/// <param name="i">The start index</param>
		/// <returns>The index of the next semicolon</returns>
		static size_t findNextSemicolon(size_t i);

		/// <summary>
		/// A function which handles For Loops within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleFor(size_t& i);

		/// <summary>
		/// A function which handles While Loops within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleWhile(size_t& i);

		/// <summary>
		/// A function which handles Do While Loops within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleDoWhile(size_t& i);

		/// <summary>
		/// A function which handles Loops within the tokens list.
		/// </summary>
		/// <param name="i">The start index</param>
		static void handleLoop(size_t& i);

		/// <summary>
		/// A function which calls all the corrective functions.
		/// </summary>
		static void finalCorrections();

		/// <summary>
		/// A function which corrects and removes parentheses within the AST Token tree.
		/// </summary>
		/// <param name="tempParent">The current parent</param>
		static void correctParentheses(TokenTreeNode* tempParent);

		/// <summary>
		/// A function which removes arguments which aren't variables definition from arguments
		/// </summary>
		static void removeNoneVariablesArguments();

		/// <summary>
		/// A function which adds operands into temporary assignment for easier handling.
		/// </summary>
		/// <param name="tempParent">The current parent</param>
		static void correctOperands(TokenTreeNode* tempParent);

		/// <summary>
		/// A function which handles assignments within the AST Token tree.
		/// </summary>
		/// <param name="tempParent">The current parent</param>
		static void correctAssignment(TokenTreeNode* tempParent);

		/// <summary>
		/// A function which converts one child terms to comparison.
		/// </summary>
		/// <param name="tempParent">The current parent</param>
		static void correctOneChildCondition(TokenTreeNode* tempParent);

		/// <summary>
		/// A function which moves function call to a different variable assignment in order to prevent problems.
		/// </summary>
		/// <param name="tempParent"The current parent></param>
		static void correctFunctionCallUsage(TokenTreeNode* tempParent);

		/// <summary>
		/// A function which changes all functions' and variables' names to a serial number.
		/// </summary>
		static void fixNames();

		/// <summary>
		/// A function which changes a specific variable's name to a given name.
		/// </summary>
		/// <param name="tempParent"></param>
		/// <param name="name"></param>
		static void fixName(TokenTreeNode* tempParent, std::string name);
};
