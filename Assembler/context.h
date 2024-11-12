#pragma once
#include "Assembler.h"
#include "AsmFile.h"

class context
{
	public:
		static std::list<std::string> filenames;
		static std::map<std::string, bool> params;
		static std::map<std::string, asmFile*> fileContents;
};

void initAssembler();
void parseArgument(std::string);