#include "Preprocessor.h"
#include "Lexer.h"
#include "Parser.h"

#include "Helper.hpp"

int main(int argc, char* argv[])
{
	if (argc < 1)
		return 0;

	std::string path = argv[1];

	std::string res = Preprocessor::preparse(path);

	std::cout << std::endl;
	std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << res << std::endl;

	std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl;
	std::vector<Token> tokens = Lexer::lexicalAnalize(res);

	Helper::vectorPrint(tokens);


	std::cout << "\033[36mThe Parser has generated: \033[0m" << std::endl;

	TokenTreeNode* root = Parser::Parse(tokens);
	if (root != nullptr)
		root->printTree();

	std::cout << std::endl << std::endl;
}