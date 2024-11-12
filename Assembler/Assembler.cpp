#include <iostream>
#include "context.h"


int main(int argc, char** argv)
{
	// to do: 
	// parse launch params
	// open asm files
	//  parse them
		
	// arg parsing

	for(int i = 1; i < argc; i++)
	{
		if (argv[i][0] != '-')
			context::filenames.push_back(argv[i]);

		else
			parseArgument(argv[i]);
	}

	// file content parsing and saving
	for(std::string str : context::filenames)
	{
		std::cout << "parsing " << str << std::endl;

		std::ifstream file(str, std::ios::in | std::ios::binary);
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
		std::cout << content;

		context::fileContents[str] = new asmFile(content);
	}
}
