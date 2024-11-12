#pragma once
#include "aSSembler.h"
using namespace std;



class asmFile
{
public:
	map<string, section> sections;
	map<string, symbol> symbols;
};