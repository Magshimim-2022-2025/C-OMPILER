#pragma once

#include "Globals.hpp"
#include "BodiesHandler.h"

#include <sstream>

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

static const std::deque<std::string> commands = {
	"movl", "pushl", "popl", "leal", "xchgl", "addl", "subl", "imull", "idivl", "adcl", "sbbl", "andl", "orl", "xorl", "notl", "shll", "shrl", "cmpl", "testl", "jmpl", "je", "jne", "jgl", "jll", "call", "ret", "movsb", "movsw", "repe"
};

class Synthesizer
{
	private:
		static int bodyCount;

		static BodiesHandler bodies;

	public:
		static std::string synthesize(TokenTreeNode* root);

	private:
		static void generateOutput(TokenTreeNode* ttn);
		static int getVariableOffset(const std::string& vname);
		static std::string getVariableOffsetStr(const std::string& vname);
		static void addToBody(std::string name, std::string str) { Synthesizer::bodies.addToBody(name, str); }
		static void addToCurrentBody(std::string str);
		static std::string getBodyName(void) { return "L" + std::to_string(++Synthesizer::bodyCount); }
		static std::string getTokenAsm(TokenTreeNode* ttn);
		static std::string getOpposite(TokenTreeNode* ttn);
		static int getCurrentFunctionOffset(TokenTreeNode* ttn);

		static void handleFunctionDefinition(TokenTreeNode* ttn);
		static void handleCall(TokenTreeNode* ttn);
		static TokenTreeNode * handleLoopFor(TokenTreeNode* ttn);
		static TokenTreeNode * handleLoopWhile(TokenTreeNode* ttn);
		static TokenTreeNode* handleAssignment(TokenTreeNode* ttn);
		static void handleAddSub(TokenTreeNode* ttn);
		static void handleMulDiv(TokenTreeNode* ttn);
		static void handleModulo(TokenTreeNode* ttn);
		static void handleBitwise(TokenTreeNode* ttn);
		static TokenTreeNode* handleMath(TokenTreeNode* ttn);
		static void handleOrAnd(TokenTreeNode* ttn, bool isAnd);
		static void handleComparison(TokenTreeNode* ttn);
		static TokenTreeNode * handleTermCondition(TokenTreeNode* ttn);
		static TokenTreeNode * handleTermFor(TokenTreeNode* ttn);
};

