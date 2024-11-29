#include "HexGenerator.h"

static std::map<std::string, Register> registers1Byte;
static std::map<std::string, Register> registers2Bytes;
static std::map<std::string, Register> registers4Bytes;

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
		std::vector<Operand> operands;

		getline(iss, command, ':');
		getline(iss, opcount, ':');
		getline(iss, opcode, ':');

		int i = 0;

		while (std::getline(iss, operand, ':') && i < std::stoi(opcount))
		{
			i++;

			if (!operand.empty())
				operands.push_back(Operand(operand, true));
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
	registers1Byte["AL"] = Register("AL", 8, 0b000);
	registers1Byte["CL"] = Register("CL", 8, 0b001);
	registers1Byte["DL"] = Register("DL", 8, 0b010);
	registers1Byte["BL"] = Register("BL", 8, 0b011);
	registers1Byte["AH"] = Register("AH", 8, 0b100);
	registers1Byte["CH"] = Register("CH", 8, 0b101);
	registers1Byte["DH"] = Register("DH", 8, 0b110);
	registers1Byte["BH"] = Register("BH", 8, 0b111);

	registers.insert(registers1Byte.begin(), registers1Byte.end());

	// Adding 16 bits registers
	registers2Bytes["AX"] = Register("AX", 16, 0b000);
	registers2Bytes["CX"] = Register("CX", 16, 0b001);
	registers2Bytes["DX"] = Register("DX", 16, 0b010);
	registers2Bytes["BX"] = Register("BX", 16, 0b011);
	registers2Bytes["SP"] = Register("SP", 16, 0b100);
	registers2Bytes["BP"] = Register("BP", 16, 0b101);
	registers2Bytes["SI"] = Register("SI", 16, 0b110);
	registers2Bytes["DI"] = Register("DI", 16, 0b111);

	registers.insert(registers2Bytes.begin(), registers2Bytes.end());


	// Adding 32 bits registers
	registers4Bytes["EAX"] = Register("EAX", 32, 0b000);
	registers4Bytes["ECX"] = Register("ECX", 32, 0b001);
	registers4Bytes["EDX"] = Register("EDX", 32, 0b010);
	registers4Bytes["EBX"] = Register("EBX", 32, 0b011);
	registers4Bytes["ESP"] = Register("ESP", 32, 0b100);
	registers4Bytes["EBP"] = Register("EBP", 32, 0b101);
	registers4Bytes["ESI"] = Register("ESI", 32, 0b110);
	registers4Bytes["EDI"] = Register("EDI", 32, 0b111);

	registers.insert(registers4Bytes.begin(), registers4Bytes.end());
}

std::vector<Operand> HexGenerator::getParameters(std::stringstream& ss, std::string& word)
{
	std::string command = word;

	std::vector<Operand> operands;

	for (int i = 0; i < opcodes.at(command)[0].operands.size(); i++)
	{
		ss >> word;

		word.erase(remove(word.begin(), word.end(), ','), word.end());

		operands.push_back(word);
	}

	return operands;
}

int HexGenerator::getAddressType(std::vector<std::string> operands, int j)
{
	bool flag1 = false, flag2 = false, flag4 = false;

	if (operands[j].find('[') != std::string::npos)
	{
		for (const auto& pair : registers1Byte)
		{
			std::string registerName = pair.first;
			std::string upper = toUpper(registerName);
			std::string lower = toLower(registerName);

			if (operands[j].find(upper) != std::string::npos || operands[j].find(lower) != std::string::npos)
				flag1 = true;
		}

		for (const auto& pair : registers2Bytes)
		{
			std::string registerName = pair.first;
			std::string upper = toUpper(registerName);
			std::string lower = toLower(registerName);

			if (operands[j].find(upper) != std::string::npos || operands[j].find(lower) != std::string::npos)
				flag2 = true;
		}

		for (const auto& pair : registers4Bytes)
		{
			std::string registerName = pair.first;
			std::string upper = toUpper(registerName);
			std::string lower = toLower(registerName);

			if (operands[j].find(upper) != std::string::npos || operands[j].find(lower) != std::string::npos)
				flag4 = true;
		}
	}

	else
		return 0;	// No address were found

	if (flag1 && flag2 || flag1 && flag4 || flag2 && flag4)
		return -1;	// Illegal address usage. Different sizes

	if (!flag1 && !flag2 && !flag4)
		return -2;	// No register were found which means no address
}

Opcode HexGenerator::getCorrectOpCode(std::string command, std::vector<Operand> operands)
{
	Opcode opcode(0b00000000, operands);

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

				std::vector<Operand> operands = HexGenerator::getParameters(ss, word);
				Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, operands);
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
