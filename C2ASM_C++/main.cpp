#include "Preprocessor.h"
#include "Lexer.h"
#include "Parser.h"
#include "Synthesizer.h"

#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <cstdlib>

int main(void)
{
	std::string path = "./Tests/entry.c";

	enum Stages { Input, PreProcessor, Lexer, Parser, Optimizer, Synthesizer, Assembler, Linker };
	std::vector<Stages> options = { Stages::Input, Stages::PreProcessor, Stages::Lexer, Stages::Parser, Stages::Synthesizer };
	


	if (Helper::vectorFind(options, Stages::Input))
	{
		std::cout << "\033[36mThe source file:\033[0m" << std::endl;
		std::cout << Helper::fileReader(path) << std::endl << std::endl;
	}

	std::vector<std::string> res = Preprocessor::preparse(Helper::fileReaderLines(path));

	if (Helper::vectorFind(options, Stages::PreProcessor))
	{
		std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << std::endl;

		for (size_t i = 0; i < res.size(); i++)
			std::cout << std::setfill('0') << std::setw(res.size() > 0 ? log10(res.size()) + 1 : 1) << i << "\t" << res[i] << std::endl;

		std::cout << std::endl;
	}
	
	std::string resStr = "";
	for (auto& line : res)
		resStr += line + "\n";

	std::vector<Token> tokens = Lexer::lexicalAnalize(resStr);

	if (Helper::vectorFind(options, Stages::Lexer))
	{
		std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl<< std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}
	
	TokenTreeNode* root = Parser::parse(tokens);
	std::map<std::string, FunctionInfo> functions = Parser::getFunctions();
	std::map<std::string, TokenType> variables = Parser::getVariables();
	std::vector<std::string> errors = Parser::getErrors();

	if (Helper::vectorFind(options, Stages::Parser))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if (root != nullptr)
			root->printTree();

		std::cout << std::endl;

		for (auto& it : variables)
			std::cout << it.first << ": (" << TokenTypestr.at(it.second) << ", " << it.second << ")" << std::endl;

		std::cout << std::endl;
	}

	if (!errors.empty())
	{
		std::cout << "\033[33mCannot generate assembly code, please fix those issues and try again\033[0m" << std::endl;
		Helper::vectorPrint(errors, true, "\033[31m");
		return 0;
	}

	std::string output = Synthesizer::synthesize(variables, root);

	if (Helper::vectorFind(options, Stages::Synthesizer))
	{
		std::cout << "\033[36mThe Synthesizer has generated: \033[0m" << std::endl;
		std::cout << output << std::endl;
	}

	std::ofstream file("Tests/output.S");
	if (file.is_open())
	{
		file << output;
		file.close();
	}
}