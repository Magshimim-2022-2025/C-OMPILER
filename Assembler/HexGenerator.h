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
	private:
		static std::vector<std::string> getParameters(std::stringstream& ss, std::string& word);
		static std::vector<std::string> getParametersTypes(std::stringstream& ss, std::string& word, std::vector<std::string> operands);
		static Opcode getCorrectOpCode(std::string command, std::vector<std::string> operands, std::vector<std::string> types);
		static std::vector<std::bitset<8>> getCommandBits(Opcode opcode);

	public:
		static void getOpcodes(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
};

