#pragma once

#include "SectionLoader.h"
#include "Opcode.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>

static std::map<std::string, std::vector<Opcode>> opcodes;

class HexGenerator
{
	private:
		static std::vector<Operand> getParameters(std::stringstream& ss, std::string& word);
		static int getAddressType(std::vector<std::string> operands, int j);
		static Opcode getCorrectOpCode(std::string command, std::vector<Operand> operands);
		static std::vector<std::bitset<8>> getCommandBits(Opcode opcode);

	public:
		static void getOpcodes(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
};

