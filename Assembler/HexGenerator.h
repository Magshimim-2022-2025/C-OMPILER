#pragma once

#include "SectionLoader.h"
#include "Opcode.h"
#include "json.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>

using json = nlohmann::json;

class HexGenerator
{
	private:
		static bool isCommand(std::string command);

		static std::vector<Operand> getOperands(std::stringstream& ss, std::string& word);
		static bool getCorrectOpCodeImm(std::vector<Operand> operands, TableOpcode it, int i);
		static Opcode getCorrectOpCode(std::string command, std::vector<Operand> operands);

		static std::vector<std::string> getAddressContent(std::string str);
		static std::vector<int> parseAddressContent(std::string str);
		static void getAddressModRm(std::vector<int> addressData, std::bitset<2>& mod, std::bitset<3>& rm, int dispSize);
		static std::bitset<3> getCorrectRegOpcode(Opcode& opcode, int i);
		static std::vector<byte> getBitsAddress(Opcode opcode, int i);

		static std::vector<byte> getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols);

	public:
		static std::map<std::string, std::vector<TableOpcode>> opcodes;

		static std::map<std::string, std::vector<TableOpcode>> getOpcodesJson(void);
		static std::map<std::string, std::vector<TableOpcode>> getOpcodesHTML(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
		
};

