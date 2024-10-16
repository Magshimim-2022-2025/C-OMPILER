#include "Tokenizer.h"

int main(void)
{
	std::string input = "";
	Tokenizer tn(input);
	std::vector<Token> tokens = tn.tokenize();
}