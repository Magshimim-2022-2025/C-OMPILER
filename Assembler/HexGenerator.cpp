#include "HexGenerator.h"

std::map<std::string, std::vector<TableOpcode>> HexGenerator::getOpcodes(void)
{
	std::cout << "welcome to aSSembler!" << std::endl;

	std::ifstream file("Opcodes/Opcodes_Parsed.json");

	json data;
	file >> data;

	if (data.is_array())
	{
		for (auto& item : data)
		{
			std::string name = "";

			if (item.contains("Name"))
				name = item["Name"];

			if (item.contains("Options"))
			{
				auto& options = item["Options"];

				if (options.is_array())
				{
					for (auto& option : options)
					{
						std::string gasName = "";
						std::vector<std::string> operands;
						byte opcode;

						if (option.contains("GasName"))
							gasName = option["GasName"];

						if (item.contains("Operands"))
							operands = option["Operands"].get<std::vector<std::string>>();

						if (option.contains("Encodings"))
						{
							auto& encodings = option["Encodings"];

							if (encodings.contains("Opcode"))
							{
								if (encodings["Opcode"].contains("_byte"))
								{
									std::string tmp = encodings["Opcode"]["_byte"].dump();
									tmp.erase(std::remove(tmp.begin(), tmp.end(), '"'), tmp.end());
									opcode = (byte)stoi(tmp, nullptr, 16);
								}
							}
						}

						opcodes[name].push_back(TableOpcode(opcode, gasName, operands));
					}
				}
			}
		}
	}

	return opcodes;
}

void HexGenerator::createRegistersTable(void)
{
	// Adding 8 bits registers
	Globals::registers1Byte.insert(std::make_pair("AL", Register("AL", 8, 0b000)));
	Globals::registers1Byte["AL"] = Register("AL", 8, 0b000);
	Globals::registers1Byte["CL"] = Register("CL", 8, 0b001);
	Globals::registers1Byte["DL"] = Register("DL", 8, 0b010);
	Globals::registers1Byte["BL"] = Register("BL", 8, 0b011);
	Globals::registers1Byte["AH"] = Register("AH", 8, 0b100);
	Globals::registers1Byte["CH"] = Register("CH", 8, 0b101);
	Globals::registers1Byte["DH"] = Register("DH", 8, 0b110);
	Globals::registers1Byte["BH"] = Register("BH", 8, 0b111);

	Globals::registers.insert(Globals::registers1Byte.begin(), Globals::registers1Byte.end());

	// Adding 16 bits registers
	Globals::registers2Bytes["AX"] = Register("AX", 16, 0b000);
	Globals::registers2Bytes["CX"] = Register("CX", 16, 0b001);
	Globals::registers2Bytes["DX"] = Register("DX", 16, 0b010);
	Globals::registers2Bytes["BX"] = Register("BX", 16, 0b011);
	Globals::registers2Bytes["SP"] = Register("SP", 16, 0b100);
	Globals::registers2Bytes["BP"] = Register("BP", 16, 0b101);
	Globals::registers2Bytes["SI"] = Register("SI", 16, 0b110);
	Globals::registers2Bytes["DI"] = Register("DI", 16, 0b111);

	Globals::registers.insert(Globals::registers2Bytes.begin(), Globals::registers2Bytes.end());


	// Adding 32 bits registers
	Globals::registers4Bytes["EAX"] = Register("EAX", 32, 0b000);
	Globals::registers4Bytes["ECX"] = Register("ECX", 32, 0b001);
	Globals::registers4Bytes["EDX"] = Register("EDX", 32, 0b010);
	Globals::registers4Bytes["EBX"] = Register("EBX", 32, 0b011);
	Globals::registers4Bytes["ESP"] = Register("ESP", 32, 0b100);
	Globals::registers4Bytes["EBP"] = Register("EBP", 32, 0b101);
	Globals::registers4Bytes["ESI"] = Register("ESI", 32, 0b110);
	Globals::registers4Bytes["EDI"] = Register("EDI", 32, 0b111);

	Globals::registers.insert(Globals::registers4Bytes.begin(), Globals::registers4Bytes.end());
}

std::vector<Operand> HexGenerator::getOperands(std::stringstream& ss, std::string& word)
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

Opcode HexGenerator::getCorrectOpCode(std::string command, std::vector<Operand> operands)
{
	std::string last2 = command.substr(command.size() - 2);

	for (const auto& option : opcodes.at(command))
	{
		bool found = true;

		
		if (operands.size() != option.operands.size())
			continue;

		
		for (int i = 0; i < operands.size(); i++)
		{
			if (operands[i].getType() == option.operands[i])
			{
				found = false;
				i = operands.size();
			}
		}

		if (found)
			return Opcode(option.opcode, operands);
	}

	return Opcode(0b00000000, operands);
}

std::vector<byte> HexGenerator::getCommandBits(Opcode opcode)
{
	std::vector<byte> bytes;
	bytes.push_back(opcode.opcode);

	return bytes;
}

void HexGenerator::generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols)
{
	std::map<std::string, std::vector<byte>> sectionBytes;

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

			//	For B, W, L, Q commands
			bool isUnique = false;

			for (const auto& command : opcodes)
			{
				if (vectorFind({ command.first + "L", command.first + "B", command.first + "W", command.first + "Q" }, toUpper(word)))
				{
					word = command.first;
					isUnique = true;
					break;
				}
			}

			// find opcode, translate it
			if (opcodes.find(toUpper(trim(word))) != opcodes.end())
			{
				prevCommands++;

				word = toUpper(word);
				command = word;

				std::vector<Operand> operands = HexGenerator::getOperands(ss, word);

				if (isUnique)
					std::reverse(operands.begin(), operands.end());

				Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, operands);
				std::vector<byte> commandBits = HexGenerator::getCommandBits(correctOpCode);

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
			if (Globals::DEBUG)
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
