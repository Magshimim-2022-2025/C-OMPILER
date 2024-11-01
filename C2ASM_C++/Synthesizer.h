#pragma once

#include "Tokens.hpp"
#include "Helper.hpp"
#include "Parser.h"

#include <string>
#include <vector>
#include <unordered_map>

static std::map<TokenType, int> bytes = {
	{ TokenType::Int, 4 },
	{ TokenType::Float, 4 },
	{ TokenType::Double, 8 },
	{ TokenType::Char, 1 },
	{ TokenType::Bool, 1 },
	{ TokenType::Short, 2 },
	{ TokenType::Long, 4 },
	{ TokenType::LongLong, 8 },
	{ TokenType::LongDouble, 8 }
};

static std::vector<std::string> commands = {
	"movl", "pushl", "popl", "leal", "xchgl", "addl", "subl", "imull", "idivl", "adcl", "sbbl", "andl", "orl", "xorl", "notl", "shll", "shrl", "cmpl", "testl", "jmpl", "je", "jne", "jgl", "jll", "call", "ret", "movsb", "movsw", "repe"
};

class Synthesizer
{
	private:
		static int command;
		static int tabs;
		static int offset;
		static int bodyCount;

		static TokenTreeNode* root;
		static TokenTreeNode* currentParent;

		static std::vector<std::string> currentBody;
		static std::unordered_map<std::string, std::string> bodies;
		static std::unordered_map<std::string, std::pair<TokenType, int>> variables;

		static void addToCurrentBody(std::string name, std::string str);
		static std::string generateOpCodes(TokenTreeNode* token);
		static std::string getBodyName(void);
		static void generateOutput(TokenTreeNode* ttn);

	public:
		static std::string synthesize(void);
		
};

