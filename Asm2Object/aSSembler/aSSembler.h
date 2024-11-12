#pragma once
#include <list>
#include <string>
#include <map>
#include <iostream>
#include <fstream>
using namespace std;


struct symbol
{

};

struct relocation
{
	
};

struct section
{
	char* content;
	map<string, relocation> relocations;
};


