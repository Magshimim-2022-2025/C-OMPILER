#include "Preprocessor.h"
#include "Tokenizer.h"
#include "Lexer.h"
#include "Parser.h"
#include "Synthesizer.h"

#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <cstdlib>

bool Globals::isArgs = false;
bool Globals::wasKeyword = false;
bool Globals::inFor = false;
int Globals::parentheses = 0;
int Globals::curledParentheses = 0;
int Globals::brakets = 0;
int Globals::line = 0;
int Globals::command = 0;
int Globals::tabs = 0;
int Globals::offset = 0;
int Globals::bodyCount = 0;
int Globals::tempVars = 0;

std::deque<Token> Globals::tokens;

TokenTreeNode* Globals::root = new TokenTreeNode(Token("root", 0), false, false);
TokenTreeNode* Globals::currentParent = root;

std::map<std::string, FunctionInfo> Globals::functions;
std::deque<std::string> Globals::errors;

std::deque<std::string> Globals::currentBody;
std::unordered_map<std::string, std::string> Globals::bodies;
std::map<std::string, std::pair<VariableType, int>> Globals::variables;


void printOriginalFile(const std::string path);
std::string preprocess(const std::string& path);
std::deque<Token> tokenize(const std::string& res);
void lexicalAnalize(std::deque<Token> tokens);
void parse(void);
const std::string& generateCode(void);


enum Stages { Input, PreProcessor, Tokenizer, Lexer, Parser2, Optimizer, Synthesizer, Assembler, Linker };
std::deque<Stages> options = { Stages::Input, Stages::PreProcessor, Stages::Tokenizer, Stages::Lexer, Stages::Parser2, Stages::Synthesizer };


int main(void)
{
	std::string path = "./Tests/entry.c";


	if (Helper::vectorFind(options, Stages::Input))
		printOriginalFile(path);

	const std::string& res = preprocess(path);
	std::deque<Token> tokens = tokenize(res);

	lexicalAnalize(tokens);
	parse();

	if (!Globals::errors.empty())
	{
		std::cout << "\033[33mCannot generate assembly code, please fix those issues and try again\033[0m" << std::endl;
		Helper::vectorPrint(Globals::errors, true, "\033[31m");
		return 0;
	}

	const std::string& output = generateCode();
}

void printOriginalFile(const std::string path)
{
	std::cout << "\033[36mThe source file:\033[0m" << std::endl;
	std::cout << Helper::fileReader(path) << std::endl << std::endl;
}

std::string preprocess(const std::string& path)
{
	std::deque<std::string> res = Preprocessor::preparse(Helper::fileReaderLines(path));

	if (Helper::vectorFind(options, Stages::PreProcessor))
	{
		std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << std::endl;

		for (size_t i = 0; i < res.size(); i++)
			std::cout << std::setfill('0') << std::setw(res.size() > (size_t)0 ? log10(res.size()) + 1 : 1) << i << "\t" << res[i] << std::endl;

		std::cout << std::endl;
	}

	std::string resStr = "";
	for (const std::string& line : res)
		resStr += line + "\n";

	return resStr;
}

std::deque<Token> tokenize(const std::string& res)
{
	std::deque<Token> tokens = Tokenizer::tokenize(res);

	if (Helper::vectorFind(options, Stages::Tokenizer))
	{
		std::cout << "\033[36mThe Tokenizer has generated: \033[0m" << std::endl << std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}

	return tokens;
}

void lexicalAnalize(std::deque<Token> tokens)
{
	Globals::tokens = Lexer::lexicalAnalize(tokens);

	if (Helper::vectorFind(options, Stages::Lexer))
	{
		std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl << std::endl;
		Helper::vectorPrint(Globals::tokens);
		std::cout << std::endl;
	}
}

void parse(void)
{
	Parser::parse();

	if (Helper::vectorFind(options, Stages::Parser2))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if (Globals::root != nullptr)
			Globals::root->
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			();

		std::cout << std::endl;

		for (std::pair<std::string, std::pair<VariableType, int>> it : Globals::variables)
			std::cout << it.first << ": (" << variableStringTypes.at(it.second.first) << ", " << it.second.second << ")" << std::endl;

		std::cout << std::endl;
	}
}

const std::string& generateCode(void)
{
	std::string output = Synthesizer::synthesize();

	if (Helper::vectorFind(options, Stages::Synthesizer))
	{
		std::cout << "\033[36mThe Synthesizer has generated: \033[0m" << std::endl;
		std::cout << output << std::endl;
	}

	return output;
}