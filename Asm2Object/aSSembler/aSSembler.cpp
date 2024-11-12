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
	for(string str : context::filenames)
	{
		std::cout << "parsing " << str << std::endl;
		
		long fileLength = 0l;
		char* content;

		std::fstream file;
		file.open(str);

		file.seekg(0, std::ios::end);
		fileLength = file.tellp();
		file.seekg(0, std::ios::beg);

		content = new char[fileLength];

		file.read(content, fileLength);
		std::cout << content << std::endl;

		context::fileContents[str] = new asmFile(content);
	}
}
