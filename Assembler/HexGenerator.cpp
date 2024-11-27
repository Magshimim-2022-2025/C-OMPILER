#include "HexGenerator.h"

static std::map<std::string, Register> registers;

void HexGenerator::getOpcodes(void)
{
	std::cout << "welcome to aSSembler!" << std::endl;

	std::ifstream file("opcodes.txt", std::ios::in | std::ios::binary);
	std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	std::string line;
	std::istringstream is(content);

	while (std::getline(is, line))
	{
		std::istringstream iss(line);
		std::string opcode, command, opcount = "", operand = "";
		std::vector<std::string> operands;

		getline(iss, command, ':');
		getline(iss, opcount, ':');
		getline(iss, opcode, ':');

		int i = 0;

		while (std::getline(iss, operand, ':') && i < std::stoi(opcount))
		{
			i++;

			if (!operand.empty())
				operands.push_back(operand);
		}

		// if the command doesnt exist alr, add it
		if (opcodes.find(command) == opcodes.end())
			opcodes[command] = { };

		Opcode n_opcode((byte)stoi(opcode, nullptr, 16), operands);
		opcodes[command].push_back(n_opcode);
	}
}

void HexGenerator::createRegistersTable(void)
{
	// Adding 8 bits registers
	registers["AL"] = Register("AL", 8, 0b000);
	registers["CL"] = Register("CL", 8, 0b001);
	registers["DL"] = Register("DL", 8, 0b010);
	registers["BL"] = Register("BL", 8, 0b011);
	registers["AH"] = Register("AH", 8, 0b100);
	registers["CH"] = Register("CH", 8, 0b101);
	registers["DH"] = Register("DH", 8, 0b110);
	registers["BH"] = Register("BH", 8, 0b111);

	// Adding 16 bits registers
	registers["AX"] = Register("AX", 16, 0b000);
	registers["CX"] = Register("CX", 16, 0b001);
	registers["DX"] = Register("DX", 16, 0b010);
	registers["BX"] = Register("BX", 16, 0b011);
	registers["SP"] = Register("SP", 16, 0b100);
	registers["BP"] = Register("BP", 16, 0b101);
	registers["SI"] = Register("SI", 16, 0b110);
	registers["DI"] = Register("DI", 16, 0b111);

	// Adding 32 bits registers
	registers["EAX"] = Register("EAX", 32, 0b000);
	registers["ECX"] = Register("ECX", 32, 0b001);
	registers["EDX"] = Register("EDX", 32, 0b010);
	registers["EBX"] = Register("EBX", 32, 0b011);
	registers["ESP"] = Register("ESP", 32, 0b100);
	registers["EBP"] = Register("EBP", 32, 0b101);
	registers["ESI"] = Register("ESI", 32, 0b110);
	registers["EDI"] = Register("EDI", 32, 0b111);
}

std::vector<std::string> HexGenerator::getParameters(std::stringstream& ss, std::string& word)
{
	std::string command = word;

	std::vector<std::string> operands;

	for (int i = 0; i < opcodes.at(command)[0].operands.size(); i++)
	{
		ss >> word;

		word.erase(remove(word.begin(), word.end(), ','), word.end());

		operands.push_back(word);
	}

	return operands;
}

std::vector<std::string> HexGenerator::getParametersTypes(std::vector<std::string> operands)
{
	std::string word = "";
	std::vector<std::string> types = {};

	for (int j = 0; j < operands.size(); j++)
	{
		// Registers handler
		size_t pos = operands[j].find('%');

		if (pos != std::string::npos)
		{
			std::string registerName = "";

			if (pos + 3 < operands[j].size())
				registerName = operands[j].substr(pos + 1, 3);

			else if (pos + 2 < operands[j].size())
				registerName = operands[j].substr(pos + 1, 2);

			registerName = toUpper(registerName);

			if (registers.find(registerName) != registers.end())
			{
				if (registers.at(registerName).size == 32)
					types.push_back("r16/32");

				else
					types.push_back("r" + std::to_string(registers.at(registerName).size));
			}

			// Addresses with Registers handler
			if (operands[j].find('(') != std::string::npos)
				types.back()[0] = 'm';
		}

		// Immidiates values handler
		else if (!operands[j].empty() && std::all_of(operands[j].begin() + (operands[j].starts_with('$') ? 1 : 0), operands[j].end(), ::isdigit))
		{
			word = operands[j];
			word.erase(word.begin());
			int num = stoi(word);

			if (can4Bytes(num))
				types.push_back("imm16/32");

			else if (can2Bytes(num))
				types.push_back("imm16");

			else if (can1Byte(num))
				types.push_back("imm8");
		}

		else
			types.push_back("identifier");
	}

	return types;
}

Opcode HexGenerator::getCorrectOpCode(std::string command, std::vector<std::string> parameters, std::vector<std::string> types)
{
	Opcode opcode(0b00000000, parameters);

	return opcode;
}

std::vector<std::bitset<8>> HexGenerator::getCommandBits(Opcode opcode)
{
	std::vector<std::bitset<8>> bytes;
	bytes.push_back(opcode.opcode);

	return bytes;
}

void HexGenerator::generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols)
{
	std::map<std::string, std::vector<byte>> sectionBytes;

	HexGenerator::createRegistersTable();

	int sectNum = 0;
	int prevCommands = 0;

	for (std::pair<std::string, AsmSection> section : sections)
	{
		std::vector<byte> bytes;
		std::string content = section.second.content;

		std::stringstream ss(content);
		std::string word = "", command = "";

		while (ss >> word)
		{
			std::string cutWord = word.substr(0, word.length() - 1);

			// find opcode, translate it
			if (opcodes.find(toUpper(trim(word))) != opcodes.end())
			{
				prevCommands++;

				word = toUpper(word);
				command = word;

				std::vector<std::string> operands = HexGenerator::getParameters(ss, word);
				std::vector<std::string> types = HexGenerator::getParametersTypes(operands);
				Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, operands, types);
				std::vector<std::bitset<8>> commandBits = HexGenerator::getCommandBits(correctOpCode);

				std::cout << "turned asm command to its bits" << std::endl;
			}
			// find symbol start, update it
			else if (symbols.find(cutWord) != symbols.end())
			{
				symbols[cutWord].sectNum = (uint)sectNum;
				symbols[cutWord].symValue = (uint)prevCommands;

				// Add debug check
				std::cout << cutWord << std::endl;
			}
			// find .globl directives, ignore them
			else if (word == ".global" || word == ".globl")
			{
				ss >> word;
			}

			// help prints
			if (DEBUG)
			{
				std::cout << word << " | ";
				std::cout << toUpper(word) << std::endl;
			}

		}
		sectNum++;

		// test prints
		for (byte bite : bytes)
		{
			std::cout << bite;
		}
	}

	// more test prints
	for (std::pair<std::string, CoffSymbol> sym : symbols)
	{
		std::cout << "\033[36m" << sym.second.symName << ", " << sym.second.symValue << "\033[0m" << std::endl;
	}

}
