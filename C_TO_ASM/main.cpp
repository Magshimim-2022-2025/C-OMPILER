#include "Preprocessor.h"
#include "Tokenizer.h"
#include "Lexer.h"
#include "parser.h"
#include "Optimizer.h"
#include "Synthesizer.h"

#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <ranges>

#include "SemanticAnalyzer.h"

void printOriginalFile(const std::string& path);
std::string preprocess(const std::string& path);
void tokenize(const std::string& res);
void lexicalAnalyze();
bool semanticAnalyze();
TokenTreeNode* parse();
void optimize(TokenTreeNode* root);
void generateCode(TokenTreeNode* root, const std::string& path);

enum Stages { Input, PreProcessor, Tokenizer, Lexer, Semantic, Parser, Optimizer, Synthesizer, Assembler, Linker };

std::deque<Stages> options = { Input, PreProcessor, Tokenizer, Lexer, Parser, Synthesizer, Assembler, Linker };

int main(int argc, char* argv[])
{
	functions[""] = FunctionInfo();
	std::string path = "./Tests/entry.c";

	if (argc != 1)
		path = std::string(argv[1]);

	std::cout << (1 && 2) << std::endl;
	if (std::filesystem::current_path().string().ends_with("cmake-build-debug"))
		path = std::filesystem::current_path().parent_path().string() + R"(\Tests\entry.c)";

	std::system("cls");
	std::cout << std::filesystem::current_path().parent_path().string() << std::endl;
	if (Helper::vectorFind(options, Input))
		printOriginalFile(path);

	const std::string& res = preprocess(path);
	tokenize(res);
	lexicalAnalyze();

	if (Helper::vectorFind(options, Semantic) && semanticAnalyze())
	{
		TokenTreeNode* root = parse();

		if (Helper::vectorFind(options, Optimizer))
			optimize(root);

		generateCode(root, path);
	}

	else if (!Helper::vectorFind(options, Semantic))
	{
		TokenTreeNode* root = parse();

		if (Helper::vectorFind(options, Optimizer))
			optimize(root);

		generateCode(root, path);
	}
}

void printOriginalFile(const std::string& path)
{
	std::cout << "\033[36mThe source file:\033[0m" << std::endl;
	std::cout << Helper::fileReader(path) << std::endl << std::endl;
}

std::string preprocess(const std::string& path)
{
	const std::deque<std::string> res = Preprocessor::preparse(Helper::fileReaderLines(path));

	if(Helper::vectorFind(options, PreProcessor))
	{
		std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << std::endl;

		const size_t width = std::string(std::to_string(res.size())).length();
		for(size_t i = 0; i < res.size(); i++)
			std::cout << std::setfill('0') << std::setw(static_cast<int>(width)) << (i + 1) << '\t' << res[i] << '\n';

		std::cout << std::endl;
	}

	std::string resStr;
	for(const std::string& line : res)
		resStr += line + "\n";

	return resStr;
}

void tokenize(const std::string& res)
{
	Tokenizer::tokenize(res);

	if(Helper::vectorFind(options, Tokenizer))
	{
		std::cout << "\033[36mThe Tokenizer has generated: \033[0m" << std::endl << std::endl;

		for(const Token& token : tokens)
			std::cout << "[ " << token.value << " ] ";

		std::cout << std::endl;
	}
}

void lexicalAnalyze()
{
	Lexer::lexicalAnalyze();

	if(Helper::vectorFind(options, Lexer))
	{
		std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl << std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}
}

bool semanticAnalyze()
{
	SemanticAnalyzer::analyze();

	std::cout << "\033[33mThe following warnings must be corrected in order to compile the code correctly!\033[0m" << std::endl;

	for(const ErrorInfo& errorInfo : errors)
		std::cout << "\033[31m" << errorInfo.line << ":\t" << errorInfo.message << "\033[0m" << std::endl;

	return errors.empty();
}

TokenTreeNode* parse()
{
	TokenTreeNode* root = Parser::parse();

	if(Helper::vectorFind(options, Parser))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if(root != nullptr)
			root->printTree();

		std::cout << std::endl;
	}

	return root;
}

void optimize(TokenTreeNode* root)
{
	Optimizer::optimize(root);

	if(Helper::vectorFind(options, Optimizer))
	{
		std::cout << "\033[36mThe Optimizer has generated: \033[0m" << std::endl;

		if(root != nullptr)
			root->printTree();

		std::cout << std::endl;
	}
}

void generateCode(TokenTreeNode* root, const std::string& path)
{
	int nameStart = path.find_last_of('/');
	std::string filename = "./" + path.substr(nameStart + 1, path.find_last_of(".") - nameStart - 1) + ".S";
	std::string output = Synthesizer::synthesize(root, filename);

	if(Helper::vectorFind(options, Synthesizer))
	{
		std::cout << "\033[36mThe Synthesizer has generated: \033[0m" << std::endl;

		for(const auto& funcInfo : functions | std::views::values)
			for(const auto& [varName, varInfo] : funcInfo.variables)
				std::cout << varName << ": " << variableTypeString[varInfo.additionalType] << ", " << varInfo.offset << ", " << varInfo.isArg << ")" << std::endl;

		std::cout << std::endl << output << std::endl;
	}

	std::ofstream myFile(filename);
	myFile << output;
	myFile.close();
	
	std::cout << "wrote output to " << filename << std::endl;
}
