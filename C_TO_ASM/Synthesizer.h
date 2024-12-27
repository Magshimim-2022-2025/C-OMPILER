#pragma once

#include "Globals.hpp"

#include <sstream>

static std::map<TokenType, int> bytes = {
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

static std::deque<std::string> commands = {
	"movl", "pushl", "popl", "leal", "xchgl", "addl", "subl", "imull", "idivl", "adcl", "sbbl", "andl", "orl", "xorl", "notl", "shll", "shrl", "cmpl", "testl", "jmpl", "je", "jne", "jgl", "jll", "call", "ret", "movsb", "movsw", "repe"
};

class Synthesizer
{
	private:
		static void addToCurrentBody(std::string name, std::string str);
		static std::string generateOpCodes(TokenTreeNode* token, std::deque<std::string> currentBody);
		static std::string getBodyName(std::string value);
		static void generateOutput(TokenTreeNode* ttn, std::deque<std::string> currentBody);

	public:
		static std::string synthesize(void);
		
};

