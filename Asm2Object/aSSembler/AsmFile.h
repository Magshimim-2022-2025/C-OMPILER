#pragma once
#include "aSSembler.h"

class asmFile
{
public:
	map<string, AsmSection> sections;
	map<string, CoffSymbol> symbols;
};