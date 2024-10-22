#include "Preprocessor.h"
#include "Lexer.h"
#include "Parser.h"

#include "Helper.hpp"

#include <filesystem>

int main(void)
{
	std::string path = "./Tests/entry.c";

	enum Stages { Input, PreProcessor, Lexer, Parser, Optimizer, Synthesizer, Assembler, Linker };
	std::vector<Stages> options = { Stages::Input, Stages::PreProcessor, Stages::Lexer, Stages::Parser };
	


	if (Helper::vectorFind(options, Stages::Input))
	{
		std::cout << "\033[36mThe source file:\033[0m" << std::endl;
		std::cout << Helper::fileReader(path) << std::endl << std::endl;
	}

	std::string res = Preprocessor::preparse(Helper::fileReaderLines(path));

	if (Helper::vectorFind(options, Stages::PreProcessor))
	{
		std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << std::endl;
		std::cout << res << std::endl << std::endl;
	}
	
	std::vector<Token> tokens = Lexer::lexicalAnalize(res);

	if (Helper::vectorFind(options, Stages::Lexer))
	{
		std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl<< std::endl;
		Helper::vectorPrint(tokens);
		std::cout << std::endl;
	}
	
	TokenTreeNode* root = Parser::Parse(tokens);

	if (Helper::vectorFind(options, Stages::Parser))
	{
		std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

		if (root != nullptr)
			root->printTree();

		std::cout << std::endl;

		for (auto& it : Parser::variables)
			std::cout << it.first << ": (" << TokenTypestr.at(it.second.first) << ", " << it.second.second << ")" << std::endl;

		Helper::vectorPrint(Parser::errors);
	}
}