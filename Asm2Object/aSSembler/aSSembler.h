#pragma once
#include <list>
#include <string>
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;


typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned char byte;

struct CoffSymbol
{
	char* symName;
	uint	symValue;
	ushort	sectNum;
	ushort	symType;
	byte	symClass;
	byte	numAux;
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


