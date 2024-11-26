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

static const std::map<std::string, std::string> x86Registers = {
	{"eax", "32"}, {"ebx", "32"}, {"ecx", "32"}, {"edx", "32"},
	{"esi", "32"}, {"edi", "32"}, {"ebp", "32"}, {"esp", "32"},
	{"ax", "16"}, {"bx", "16"}, {"cx", "16"}, {"dx", "16"},
	{"si", "16"}, {"di", "16"}, {"bp", "16"}, {"sp", "16"},
	{"al", "8"}, {"bl", "8"}, {"cl", "8"}, {"dl", "8"},
	{"ah", "8"}, {"bh", "8"}, {"ch", "8"}, {"dh", "8"},
	{"eip", "32"}, {"eflags", "32"}, {"cs", "16"}, {"ds", "16"},
	{"es", "16"}, {"fs", "16"}, {"gs", "16"}, {"ss", "16"}
};

class HexGenerator
{
	public:
		static void getOpcodes(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
};

