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
		static int offset;
		static int bodyCount;

		static std::deque<std::string> currentBody;
		static std::deque<std::string> currentContinue;
		static BodiesHandler bodies;
		static std::map<std::string, std::pair<VariableType, int>> variables;

	public:
		static std::string synthesize(TokenTreeNode* root);
		static const std::map<std::string, std::pair<VariableType, int>> getVariables(void) { return Synthesizer::variables; }

	private:
		static void generateOutput(TokenTreeNode* ttn);
		static std::string getVariableOffset(const std::string& vname);
		static void addToBody(std::string name, std::string str) { Synthesizer::bodies.addToBody(name, str); }
		static void addToCurrentBody(std::string str);
		static std::string getBodyName(void) { return "L" + std::to_string(++Synthesizer::bodyCount); }
		static std::string getTokenAsm(TokenTreeNode* ttn);
		static std::string getOpposite(TokenTreeNode* ttn);

		static void fixOffsets(void);

		static void handleFunctionDefinition(TokenTreeNode* ttn);
		static void handleCall(TokenTreeNode* ttn);
		static void handleAssignment(TokenTreeNode* ttn);
		static void handleAddSub(TokenTreeNode* ttn);
		static void handleMulDiv(TokenTreeNode* ttn);
		static void handleModulo(TokenTreeNode* ttn);
		static void handleBitwise(TokenTreeNode* ttn);
		static void handleMath(TokenTreeNode* ttn);
		static void handleAnd(TokenTreeNode* ttn);
		static void handleOr(TokenTreeNode* ttn);
		static void handleComparison(TokenTreeNode* ttn);
		static TokenTreeNode* handleTerms(TokenTreeNode* ttn);
};

