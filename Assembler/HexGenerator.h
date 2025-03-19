#pragma once


#include "CreateOutputFile.h"
#include "Opcode.h"
#include "json.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <iomanip>

using json = nlohmann::json;

class HexGenerator
{
	private:
		static bool isCommand(std::string command);

		static std::vector<Operand> getOperands(std::stringstream& ss, std::string& word, std::map<std::string, int>& labels, std::map<std::string, CoffSymbol>& symbols);
		static bool getCorrectOpCodeImm(std::vector<Operand> operands, TableOpcode it, int i);
		static Opcode getCorrectOpCode(std::string command, std::vector<Operand> operands);

		static std::vector<std::string> getAddressContent(std::string str);
		static std::vector<int> parseAddressContent(std::string str);
		static void getAddressModRm(std::vector<int> addressData, int& mod, int& rm, int dispSize);
		static int getCorrectRegOpcode(Opcode& opcode, int i);
		static std::vector<byte> getBitsAddress(Opcode opcode, int i);

		static std::vector<byte> getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols, std::map<std::string, int> labels, bool getLabels);

	public:
		static std::map<std::string, std::vector<TableOpcode>> opcodes;

		static std::map<std::string, std::vector<TableOpcode>> getOpcodesJson(void);
		static std::map<std::string, std::vector<TableOpcode>> getOpcodesHTML(void);
		static void createRegistersTable(void);
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols, std::map<std::string, int>& label, bool getLabels = false);
		
};

