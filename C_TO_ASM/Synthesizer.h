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
		static std::string createDataSection();
		static void generateOutput(TokenTreeNode* ttn);
		static std::pair<size_t, bool> getVariableOffset(const std::string& varName);
		static std::string getVariableOffsetStr(const std::string& varName);
		static void addToBody(const std::string &name, const std::string &str) { bodies[name] += str; }
		static void addToCurrentBody(const std::string &str);
		static std::string getBodyName() { return "L" + std::to_string(++bodyCount); }
		static std::string getTokenAsm(TokenTreeNode* ttn);
		static std::string getOpposite(const TokenTreeNode* ttn);
		static size_t getCurrentFunctionOffset(const TokenTreeNode* ttn);

		static void handleFunctionDefinition(TokenTreeNode* ttn);
		static void handleCall(TokenTreeNode* ttn);

		static TokenTreeNode* handleAssignment(TokenTreeNode* ttn);
		static void handleAddSub(TokenTreeNode* ttn);
		static void handleMulDiv(TokenTreeNode* ttn);
		static void handleModulo(TokenTreeNode* ttn);
		static void handleBitwise(TokenTreeNode* ttn);
		static void handleFloatOp(TokenTreeNode* ttn);
		static TokenTreeNode* handleMath(TokenTreeNode* ttn);
		static std::string handleMathOpFloat(TokenTreeNode* ttn);;
		static void handleOrAnd(TokenTreeNode* ttn, bool isAnd);
		static void handleComparison(TokenTreeNode* ttn);
		static TokenTreeNode* handleLoopFor(TokenTreeNode* ttn);
		static TokenTreeNode* handleLoopWhile(TokenTreeNode* ttn);
		static TokenTreeNode* handleLoopDoWhile(TokenTreeNode* ttn);
		static TokenTreeNode* handleTermCondition(TokenTreeNode* ttn);
		static void handleTermLoop(TokenTreeNode* ttn, const std::string& targetName);
};

