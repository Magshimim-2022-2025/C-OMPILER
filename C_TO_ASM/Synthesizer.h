#pragma once

#include "Globals.hpp"
#include "BodiesHandler.h"

#include <functional>
static const std::map<VariableType, int> bytes = { { Int, 4 }, { Float, 4 }, { Double, 8 }, { Char, 1 }, { Short, 2 }, { Long, 4 }, { LongLong, 8 }, { LongDouble, 8 } };
static const std::map<std::string, std::string> comparisons = { { "==", "JE" }, { "!=", "JNE" }, { "<", "JL" }, { "<=", "JLE" }, { ">", "JG" }, { ">=", "JGE" } };
static const std::map<std::string, std::string> math = { { "+", "ADD" }, { "-", "SUB" }, { "*", "IMUL" }, { "/", "IDIV" }, { "%", "IDIV" }, { "&", "AND" }, { "|", "OR" }, { "^", "XOR" }, { "~", "NOT" }, { "<<", "SHL" }, { ">>", "SHR" } };
static const std::map<std::string, std::string> fmath = { { "+", "FADD" }, { "-", "FSUB" }, { "*", "FMUL" }, { "/", "FDIV" } };

class Synthesizer
{
	private:
		static size_t offset;
		static size_t bodyCount;

		static BodiesHandler bodies;
		static std::map<TokenType, std::function<TokenTreeNode*(TokenTreeNode*)>> heatmap;

	public:
		/// <summary>
		/// A function which creates .S file from the AST Token tree.
		/// </summary>
		/// <param name="root">The first Token in the AST Token tree</param>
		/// <param name="path">The path of the output file.</param>
		/// <returns>The content of the .S file</returns>
		static std::string synthesize(TokenTreeNode* root, const std::string& path);

	private:
		static std::string createDataSection();

		/// <summary>
		/// A function which goes over the AST Token tree and generates the assembly of it.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		static void generateOutput(TokenTreeNode* ttn);

		/// <summary>
		/// A function which returns a given variable's offset
		/// </summary>
		/// <param name="varName">The variable's name</param>
		/// <returns>The offset</returns>
		static size_t getVariableOffset(const std::string& varName);

		/// <summary>
		/// A function which returns a given variable's offset as string.
		/// </summary>
		/// <param name="varName">The variable's name</param>
		/// <returns>The offset as string</returns>
		static std::string getVariableOffsetStr(const std::string& varName);

		/// <summary>
		/// A function which adds a given string to a given body
		/// </summary>
		/// <param name="name">The body's name</param>
		/// <param name="str">The content to add</param>
		static void addToBody(const std::string& name, const std::string& str) { bodies[name] += str; }

		/// <summary>
		/// A function which adds to the current body a string.
		/// </summary>
		/// <param name="str">The content to add</param>
		static void addToCurrentBody(const std::string& str);

		/// <summary>
		/// A function which returns a new valid name for a new body.
		/// </summary>
		/// <returns>A new body name</returns>
		static std::string getBodyName() { return "L" + std::to_string(++bodyCount); }

		/// <summary>
		/// A function which returns the generated assembly of a given Token.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The assembly of the current parent</returns>
		static std::string getTokenAsm(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which returns the offset of a parent function of a Token.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The current Token's parent function offset</returns>
		static size_t getCurrentFunctionOffset(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Variables Definitions within the AST.
		/// </summary>
		/// <param name="ttn"></param>
		/// <returns></returns>
		static TokenTreeNode* handleVariableDefinition(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Function Definitions within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleFunctionDefinition(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Function Calls within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleCall(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Assignments within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleVariableAssignment(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles floats math within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		static void handleFloatOp(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles bit / math operators within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleMath(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles LogOP within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		static void handleOrAnd(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Comparisons within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		static void handleComparison(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which adds RET command in case of void functions.
		/// </summary>
		/// <param name="ttn">the current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleCloseBody(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Keywords within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleKeyword(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles For Loops within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleLoopFor(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles While Loops within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleLoopWhile(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Do While Loops within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleLoopDoWhile(const TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Loops within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleLoop(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles Conditions within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <returns>The new current parent</returns>
		static TokenTreeNode* handleTermCondition(TokenTreeNode* ttn);

		/// <summary>
		/// A function which handles terms of for loop within the AST.
		/// </summary>
		/// <param name="ttn">The current parent</param>
		/// <param name="targetName">The current loop name</param>
		static void handleTermLoop(const TokenTreeNode* ttn, const std::string& targetName);
};
