#pragma once
#include "Assembler.h"
#include "AsmFile.h"

// trust me, bro
class asmFile;

#define DEBUG context::params["verbose"] == true

class context
{
	public:
		static std::list<std::string> filenames;
		static std::map<std::string, bool> params;
		static std::map<std::string, asmFile*> fileContents;
};

void initAssembler();
void parseArgument(std::string);