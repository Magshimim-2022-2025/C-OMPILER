#pragma once

#include "Globals.hpp"
#include "BodiesHandler.h"

static const std::map<VariableType, int> bytes = {
	{ Int, 4 },
	{ Float, 4 },
	{ Double, 8 },
	{ Char, 1 },
	{ Bool, 1 },
	{ Short, 2 },
	{ Long, 4 },
	{ LongLong, 8 },
	{ LongDouble, 8 }
};


class Synthesizer
{
	private:
		static size_t offset;
		static size_t bodyCount;

		static BodiesHandler bodies;

	public:
		static std::string synthesize(TokenTreeNode* root);

	private:
		static void generateOutput(TokenTreeNode* ttn);
		static std::pair<size_t, bool> getVariableOffset(const std::string& varName);
		static std::string getVariableOffsetStr(const std::string& varName);
		static void addToBody(const std::string &name, const std::string &str) { Synthesizer::bodies[name] += str; }
		static void addToCurrentBody(const std::string &str);
		static std::string getBodyName() { return "L" + std::to_string(++Synthesizer::bodyCount); }
		static std::string getTokenAsm(TokenTreeNode* ttn);
		static std::string getOpposite(const TokenTreeNode* ttn);
		static size_t getCurrentFunctionOffset(const TokenTreeNode* ttn);

		static void handleFunctionDefinition(const TokenTreeNode* ttn);
		static void handleCall(const TokenTreeNode* ttn);
		static TokenTreeNode * handleLoopFor(const TokenTreeNode* ttn);
		static TokenTreeNode * handleLoopWhile(TokenTreeNode* ttn);
		static TokenTreeNode* handleAssignment(TokenTreeNode* ttn);
		static void handleAddSub(const TokenTreeNode* ttn);
		static void handleMulDiv(const TokenTreeNode* ttn);
		static void handleModulo(TokenTreeNode* ttn);
		static void handleBitwise(const TokenTreeNode* ttn);
		static void handleFloatOp(const TokenTreeNode* ttn);
		static TokenTreeNode* handleMath(TokenTreeNode* ttn);
		static std::string handleMathOpFloat(const TokenTreeNode* ttn);;
		static void handleOrAnd(const TokenTreeNode* ttn, bool isAnd);
		static void handleComparison(const TokenTreeNode* ttn);
		static TokenTreeNode * handleTermCondition(TokenTreeNode* ttn);
		static TokenTreeNode * handleTermFor(TokenTreeNode* ttn);
};

