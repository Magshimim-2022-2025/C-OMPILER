#pragma once
#include "aSSembler.h"

class context
{
public:
	static list<string> filenames;
	static map<string, bool> params;
	static map<string, char*> fileContents;
};

void initAssembler();
void parseArgument(string);