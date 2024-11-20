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
		static std::map<std::string, std::vector<Opcode>> opcodes;
};

/// <summary>
/// This function initiates the assembler.
/// </summary>
void initAssembler();

/// <summary>
/// This function parse the arguments which were passed to the main function.
/// </summary>
/// <param name="arg">:	The current argument</param>
void parseArgument(std::string arg);