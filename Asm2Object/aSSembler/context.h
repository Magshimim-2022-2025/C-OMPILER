#pragma once
#include "aSSembler.h"

class context
{
public:
	static std::list<std::string> filenames;
	static std::map<std::string, bool> params;
	static std::map<std::string, char*> fileContents;
};

void initAssembler();
void parseArgument(std::string);