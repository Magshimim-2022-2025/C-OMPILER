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
		static Opcode getCorrectOpCode(std::string command, std::vector<Operand> operands);

		static std::vector<byte> getBitsImmediate(std::vector<Operand> operands, int i);

		static std::vector<std::string> getAddressContent(std::string str);
		static std::vector<int> parseAddressContent(std::vector<std::string> content);
		static void decideModRM(std::bitset<8>);
		static std::vector<byte> getBitsAddress(Opcode opcode, int i);

		static std::vector<byte> getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols);

	public:
		static std::unordered_map<std::string, std::vector<TableOpcode>> opcodes;

		static std::unordered_map<std::string, std::vector<TableOpcode>> getOpcodesJson(void);
		static std::unordered_map<std::string, std::vector<TableOpcode>> getOpcodesHTML(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
		
};

