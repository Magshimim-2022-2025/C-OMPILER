#pragma once
#include "aSSembler.h"

class asmFile
{

public:
	map<string, AsmSection> sections;
	map<string, CoffSymbol> symbols;

	asmFile(char* content);
private:
	string content;
	void loadAsmFile();	

};