#include <iostream>
#include "context.h"


int main(int argc, char** argv)
{
	// to do: 
	// parse launch params
	// open asm files
	//  parse them
		
	// arg parsing

	initAssembler();



	//	Starting from the second argument because the first argument is the full or partitial part of the program's path.
	for(int i = 1; i < argc; i++)
	{
		if (argv[i][0] != '-')
			context::filenames.push_back(argv[i]);

		else
			parseArgument(argv[i]);
	}

	if (argc == 1)
		context::filenames.push_back("testFiles/test1.s");

	//	Parsing each file which where received as argument
	for(std::string str : context::filenames)
	{
		std::cout << "parsing " << str << std::endl;

		std::ifstream file(str, std::ios::in | std::ios::binary);
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

		context::fileContents[str] = new asmFile(content);
	}
}
