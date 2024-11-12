#pragma once
#include "aSSembler.h"
#include "AsmFile.h"

class context
{
public:
	static list<string> filenames;
	static map<string, bool> params;
	static map<string, asmFile*> fileContents;
};

void initAssembler();
void parseArgument(string);