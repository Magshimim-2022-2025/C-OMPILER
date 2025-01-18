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

std::deque<Token> Globals::tokens;
std::deque<std::string> Globals::errors;
std::map<std::string, FunctionInfo> Globals::functions = { {"", FunctionInfo()} };


void printOriginalFile(const std::string path);
std::string preprocess(const std::string& path);
std::deque<Token> tokenize(const std::string& res);
void lexicalAnalize(std::deque<Token> tokens);
TokenTreeNode* parse(void);
const std::string generateCode(TokenTreeNode* root);


enum Stages { Input, PreProcessor, Tokenizer, Lexer, Parser, Optimizer, Synthesizer, Assembler, Linker };
std::deque<Stages> options = { Stages::Input, Stages::PreProcessor, Stages::Tokenizer, Stages::Lexer, Stages::Parser, Stages::Synthesizer };


int main(void)
{
	std::string path = "./Tests/entry.c";


	if (Helper::vectorFind(options, Stages::Input))
		printOriginalFile(path);

	const std::string& res = preprocess(path);
	std::deque<Token> tokens = tokenize(res);

	lexicalAnalize(tokens);
	TokenTreeNode* root = parse();

	if (!Globals::errors.empty())
	{
		std::cout << "\033[33mCannot generate assembly code, please fix those issues and try again\033[0m" << std::endl;
		Helper::vectorPrint(Globals::errors, true, "\033[31m");
		return 0;
	}

	const std::string& output = generateCode(root);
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
			std::cout << std::setfill('0') << std::setw(res.size() >(size_t)0 ? static_cast<std::streamsize>((int)log10(res.size())) + 1 : 1) << i << "\t" << res[i] << std::endl;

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

TokenTreeNode* parse(void)
{
	TokenTreeNode * root = Parser::parse();

	if (Helper::vectorFind(options, Stages::Parser))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if (root != nullptr)
			root->printTree();

		std::cout << std::endl;
	}

	return root;
}

const std::string generateCode(TokenTreeNode* root)
{
	std::string output = Synthesizer::synthesize(root);

	if (Helper::vectorFind(options, Stages::Synthesizer))
	{
		std::cout << "\033[36mThe Synthesizer has generated: \033[0m" << std::endl;
		for (auto& func : Globals::functions)
			for (auto& var : func.second.variables)
				std::cout << var.first << ": " << variableStringTypes.at(var.second.type) << ", " << var.second.offset << ", " << var.second.isArg << ")" << std::endl;

		std::cout << std::endl;

		std::cout << output << std::endl;
	}

	return output;
}