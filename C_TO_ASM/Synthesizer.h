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
		static std::map<TokenType, std::function<TokenTreeNode* ( TokenTreeNode* )>> heatmap;

	public:
		static std::string synthesize ( TokenTreeNode* root );

	private:
		static void generateOutput ( TokenTreeNode* ttn );
		static std::pair<size_t, bool> getVariableOffset ( const std::string& varName );
		static std::string getVariableOffsetStr ( const std::string& varName );
		static void addToBody ( const std::string& name, const std::string& str ) { bodies[name] += str; }
		static void addToCurrentBody ( const std::string& str );
		static std::string getBodyName () { return "L" + std::to_string ( ++bodyCount ); }
		static std::string getTokenAsm ( const TokenTreeNode* ttn );
		static size_t getCurrentFunctionOffset ( const TokenTreeNode* ttn );

		static TokenTreeNode* handleFunctionDefinition ( TokenTreeNode* ttn );
		static TokenTreeNode* handleCall ( TokenTreeNode* ttn );

		static TokenTreeNode* handleVariableAssignment ( TokenTreeNode* ttn );
		static void handleAddSub ( const TokenTreeNode* ttn );
		static void handleMulDiv ( const TokenTreeNode* ttn );
		static void handleModulo ( TokenTreeNode* ttn );
		static void handleBitwise ( const TokenTreeNode* ttn );
		static void handleFloatOp ( const TokenTreeNode* ttn );
		static TokenTreeNode* handleMath ( TokenTreeNode* ttn );
		static std::string handleMathOpFloat ( const TokenTreeNode* ttn );;
		static void handleOrAnd ( const TokenTreeNode* ttn, bool isAnd );
		static void handleComparison ( const TokenTreeNode* ttn );
		static TokenTreeNode* handleCloseBody ( TokenTreeNode* ttn );

		static TokenTreeNode* handleKeyword ( TokenTreeNode* ttn );
		static TokenTreeNode* handleLoopFor ( const TokenTreeNode* ttn );
		static TokenTreeNode* handleLoopWhile ( TokenTreeNode* ttn );
		static TokenTreeNode* handleLoopDoWhile ( const TokenTreeNode* ttn );
		static TokenTreeNode* handleLoop ( TokenTreeNode* ttn );
		static TokenTreeNode* handleTermCondition ( TokenTreeNode* ttn );
		static void handleTermLoop ( const TokenTreeNode* ttn, const std::string& targetName );
};
