#include "Preprocessor.h"
#include "Tokenizer.h"
#include "Lexer.h"
#include "Parser.h"
#include "Synthesizer.h"

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>

std::deque<std::string> Globals::errors;
std::map<std::string, FunctionInfo> Globals::functions = { {"", FunctionInfo()}};
std::map<const std::string, std::deque<Token>> Globals::dataSection;



void printOriginalFile(const std::string &path);
std::string preprocess(const std::string& path);
std::deque<Token> tokenize(const std::string& res);
void lexicalAnalyze(std::deque<Token>& tokens);
TokenTreeNode* parse(std::deque<Token>& tokens);

std::string generateCode(TokenTreeNode *root);


enum Stages { Input, PreProcessor, Tokenizer, Lexer, Parser, Optimizer, Synthesizer, Assembler, Linker };
std::deque<Stages> options = { Input, PreProcessor, Tokenizer, Lexer, Parser, Synthesizer };


int main()
{
	std::string path = "./Tests/entry.c";

	if (std::filesystem::current_path().string().ends_with("cmake-build-debug"))
		path = std::filesystem::current_path().parent_path().string() + R"(\C_TO_ASM\Tests\entry.c)";

	std::system("cls");
	std::cout << std::filesystem::current_path().parent_path().string() << std::endl;
	if (Helper::vectorFind(options, Input))
		printOriginalFile(path);

	const std::string& res = preprocess(path);
	std::deque<Token> tokens = tokenize(res);

	lexicalAnalyze(tokens);
	TokenTreeNode* root = parse(tokens);

	if (!Globals::errors.empty())
	{
		std::cout << "\033[33mCannot generate assembly code, please fix those issues and try again\033[0m" << std::endl;
		Helper::vectorPrint(Globals::errors, true, "\033[31m");
		return 0;
	}

	std::ofstream file(std::filesystem::path(path).parent_path().string() + "\\output.S");
	file << generateCode(root);
	file.close();
}

void printOriginalFile(const std::string &path)
{
	std::cout << "\033[36mThe source file:\033[0m" << std::endl;
	std::cout << Helper::fileReader(path) << std::endl << std::endl;
}

std::string preprocess(const std::string& path)
{
	const std::deque<std::string> res = Preprocessor::preparse(Helper::fileReaderLines(path));

	if (Helper::vectorFind(options, PreProcessor))
	{
		std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << std::endl;

		const size_t width = std::string(std::to_string(res.size())).length();
		for (size_t i = 0; i < res.size(); i++)
			std::cout << std::setfill('0') << std::setw(static_cast<int>(width)) << (i + 1) << '\t' << res[i] << '\n';

		std::cout << std::endl;
	}

	std::string resStr;
	for (const std::string& line : res)
		resStr += line + "\n";

	return resStr;
}

std::deque<Token> tokenize(const std::string& res)
{
	std::deque<Token> tokens = Tokenizer::tokenize(res);

	if (Helper::vectorFind(options, Tokenizer))
	{
		std::cout << "\033[36mThe Tokenizer has generated: \033[0m" << std::endl << std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}

	return tokens;
}

void lexicalAnalyze(std::deque<Token> &tokens)
{
	tokens = Lexer::lexicalAnalyze(tokens);

	if (Helper::vectorFind(options, Lexer))
	{
		std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl << std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}
}

TokenTreeNode* parse(std::deque<Token>& tokens)
{
	TokenTreeNode * root = Parser::parse(tokens);

	if (Helper::vectorFind(options, Parser))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if (root != nullptr)
			root->printTree();

		std::cout << std::endl;
	}

	return root;
}

std::string generateCode(TokenTreeNode *root)
{
	std::string output = Synthesizer::synthesize(root);

	if (Helper::vectorFind(options, Synthesizer))
	{
		std::cout << "\033[36mThe Synthesizer has generated: \033[0m" << std::endl;

		for (auto& [funcName, funcInfo] : Globals::functions)
			for (auto& [varName, varInfo] : funcInfo.variables)
				std::cout << varName << ": " << variableStringTypes.at(varInfo.type) << ", " << varInfo.offset << ", " << varInfo.isArg << ")" << std::endl;

		std::cout << std::endl << output << std::endl;
	}

	return output;
}
