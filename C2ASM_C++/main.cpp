#include "Preprocessor.h"
#include "Tokenizer.h"
#include "Lexer.h"

int main(int argc, char* argv[])
{
	if (argc < 1)
		return 0;

	std::string path = argv[1];

	std::string res = Preprocessor::preparse(path);

	std::cout << std::endl;
	std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << res << std::endl;

	std::vector<Token> tokens = Tokenizer::tokenize(res);
	std::cout << "\033[36mThe Tokenizer has generated: \033[0m" << std::endl;

	for (auto& token : tokens)
		std::cout << "{" << TokenTypeStr[token.type] << ", " << token.value << "}, ";

	std::cout << std::endl << std::endl;

	TokenTreeNode* root = Lexer::lexicalAnalize(tokens);
	std::cout << "\033[36mThe Lexer has generated: \033[0m" << std::endl;

	if (root != nullptr)
		root->printTree();
}