#pragma once
#include <list>
#include <string>
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
#include "helper.h"

typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned char byte;

struct CoffSymbol
{
	std::string	symName;
	uint	symValue;
	ushort	sectNum;
	ushort	symType;
	byte	symClass;
	byte	numAux;

	CoffSymbol(std::string name = "", uint value = 0, ushort num = 0, ushort type = 0, byte symclass = 0, byte aux = 0) : symName(name), symValue(value), sectNum(num), symType(type), symClass(symclass), numAux(aux) {}
};

struct CoffRelocation
{ 
	uint	virtAddr;
	uint	SymInx;
	ushort 	type;
};

struct AsmSection
{
	char* content;
	
	// map<string, CoffRelocation> relocations;
};



