#pragma once

#include "SectionLoader.h"
#include "helper.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>

static std::map<std::string, std::vector<Opcode>> opcodes;

class HexGenerator
{
	public:
		static void getOpcodes(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
};

