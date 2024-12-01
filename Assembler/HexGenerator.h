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
		static bool isCommandOrGasName(std::string command);

		static bool isCommand(std::string command);
		static bool isGasName(std::string gasName);
		static std::string getParentCommand(std::string gasName);

		static std::vector<Operand> getOperands(std::stringstream& ss, std::string& word);
		static Opcode getCorrectOpCode(std::string command, std::string gasName, std::vector<Operand> operands);
		static std::vector<byte> getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols);

	public:
		static std::map<std::string, std::vector<TableOpcode>> opcodes;

		static std::map<std::string, std::vector<TableOpcode>> getOpcodesJson(void);
		static std::map<std::string, std::vector<TableOpcode>> getOpcodesHTML(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
		
};

