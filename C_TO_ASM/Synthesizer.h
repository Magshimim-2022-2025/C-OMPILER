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
		static void generateOffsets(std::map<std::string, TokenType> parserVariables);
		static void addToCurrentBody(std::string name, std::string str);
		static std::string generateOpCodes(TokenTreeNode* token);
		static std::string getBodyName(std::string value);
		static void generateOutput(TokenTreeNode* ttn, int i);

	public:
		static std::string synthesize(std::map<std::string, TokenType> parserVariables, TokenTreeNode* ttn);
		
};

