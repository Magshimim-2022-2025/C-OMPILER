#include "Preprocessor.h"
#include "Tokenizer.h"

int main(int argc, char* argv[])
{
	if (argc < 1)
		return 0;

	std::string path = argv[1];

	std::string res = Preprocessor::preparse(path);
	std::cout << "\033[36mThe Preprocessor has generated: \033[0m" << res << std::endl << std::endl;

	std::vector<Token> tokens = Tokenizer::tokenize(res);
	std::cout << "\033[36mThe Tokenizer has generated: \033[0m" << std::endl;

	for (auto& token : tokens)
		std::cout << "{" << TokenTypeStr[token.type] << ", " << token.value << "}, ";
}