#pragma once
#include "Assembler.h"

class asmFile
{

public:
	std::map<std::string, AsmSection> sections;
	std::map<std::string, CoffSymbol> symbols;

	asmFile(std::string content);

private:
	std::string content;
	void loadAsmFile();	

};