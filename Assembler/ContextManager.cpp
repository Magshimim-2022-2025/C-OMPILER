#include "context.h"

std::list<std::string> context::filenames;
std::map<std::string, bool> context::params;
std::map<std::string, asmFile*> context::fileContents;

void initAssembler()
{
	std::cout << "welcome to aSSembler";
}

void parseArgument(std::string arg)
{
	if (arg == "-v")
		context::params["verbose"] = true;
	if (arg == "-G")
		context::params["auto_fail"] = true;
	if (arg == "-h")
		std::cout << "no help, try harder." << std::endl;
}