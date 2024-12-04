#include "HexGenerator.h"

std::map<std::string, std::vector<TableOpcode>> HexGenerator::HexGenerator::opcodes;

std::map<std::string, std::vector<TableOpcode>> HexGenerator::getOpcodesJson(void)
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
						std::vector<std::string> stringOperands;
						std::vector<TableOperand> operands;
						byte opcode(0);

						if (option.contains("GasName"))
							gasName = option["GasName"];

						if (option.contains("Operands"))
							stringOperands = option["Operands"].get<std::vector<std::string>>();

						for (auto& operand : stringOperands)
							operands.push_back(TableOperand({ operand }));

						if (option.contains("Encodings"))
						{
							auto& encodings = option["Encodings"];

							if (encodings.contains("Opcode"))
							{
								if (encodings["Opcode"].contains("_byte"))
								{
									std::string tmp = encodings["Opcode"]["_byte"].dump();
									tmp.erase(std::remove(tmp.begin(), tmp.end(), '"'), tmp.end());
									opcode = byte(stoi(tmp, nullptr, 16));
								}
							}
						}

						HexGenerator::opcodes[name].push_back(TableOpcode(opcode, gasName, operands));
					}
				}
			}
		}
	}

	file.close();

	return HexGenerator::opcodes;
}

std::map<std::string, std::vector<TableOpcode>> HexGenerator::getOpcodesHTML(void)
{
	std::cout << "welcome to aSSembler!" << std::endl;

	std::ifstream file("Opcodes/Opcodes_Parsed.json");

	json data;
	file >> data;

	for (auto& [key, value] : data.items())
	{
		std::string name = key;

		if (value.is_array())
		{
			for (auto& option : value)
			{
				if (option.contains("code"))
				{
					std::string codeStr = option["code"].dump();
					codeStr.erase(std::remove(codeStr.begin(), codeStr.end(), '"'), codeStr.end());

					byte code = byte(stoi(codeStr, nullptr, 16));
					std::string gasName = "";

					if (option.contains("gasname"))
					{
						gasName = option["gasname"].dump();
						gasName.erase(std::remove(gasName.begin(), gasName.end(), '"'), gasName.end());
					}

					std::vector<TableOperand> operands;

					for (int i = 1; i < 5; i++)
					{
						std::vector<std::string> currentTypes = option["op" + std::to_string(i)].get<std::vector<std::string>>();

						if (!currentTypes.empty() && currentTypes[0] != "")
							operands.push_back(TableOperand(currentTypes));
					}

					HexGenerator::opcodes[name].push_back(TableOpcode(code, gasName, operands));
				}
			}
		}
	}

	file.close();

	return HexGenerator::opcodes;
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

bool HexGenerator::isCommandOrGasName(std::string command)
{
	for (const auto& it : HexGenerator::opcodes)
	{
		if (command == it.first)
			return true;

		for (const auto& it2 : it.second)
			if (command == it2.gasName)
				return true;
	}

	return false;
}

bool HexGenerator::isCommand(std::string command)
{
	for (const auto& it : HexGenerator::opcodes)
		if (command == it.first)
			return true;

	return false;
}

bool HexGenerator::isGasName(std::string gasName)
{
	for (const auto& it : HexGenerator::opcodes)
		for (const auto& it2 : it.second)
			if (gasName == it2.gasName)
				return true;

	return false;
}
std::string HexGenerator::getParentCommand(std::string gasName)
{
	for (const auto& it : HexGenerator::opcodes)
		for (const auto& it2 : it.second)
			if (gasName == it2.gasName)
				return it.first;

	return "";
}

std::vector<Operand> HexGenerator::getOperands(std::stringstream& ss, std::string& word)
{
	std::vector<Operand> operands;

	while (ss >> word)
	{
		word.erase(remove(word.begin(), word.end(), ','), word.end());

		operands.push_back(word);
	}

	return operands;
}

Opcode HexGenerator::getCorrectOpCode(std::string command, std::string gasName, std::vector<Operand> operands)
{
	if (gasName != "")
		std::reverse(operands.begin(), operands.end());

	for (const auto& it : HexGenerator::opcodes.at(command))
	{
		bool found = true;

		if ((gasName == "" || it.gasName == gasName) && operands.size() == it.operands.size())
		{
			for (int i = 0; i < operands.size(); i++)
			{
				if (vectorFind(it.operands[i]._types, operands[i]._type))
				{
					i = operands.size();
					found = false;
				}
			}
		}

		if (found)
			return Opcode(it.opcode, operands);
	}

	return Opcode(0b10010000, {});
}

std::vector<byte> HexGenerator::getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols)
{
	std::vector<byte> bytes;
	bytes.push_back(opcode.opcode);

	if(opcode.opcode == 0xE8 || opcode.opcode == 0xE9 || opcode.opcode == 0x7E)
	{
		// in case of jumps and calls, calculate the offset to the designated place, proceed to add it to the array
		if (symbols.find(opcode.operands[0]._content) != symbols.end())
		{
			int offset = symbols[opcode.operands[0]._content].symValue - currByteCount;

			bytes.push_back(offset);
		}
	}

	else
	{
		for (auto& operand : opcode.operands)
		{
			std::cout << operand._type << std::endl;
		
			if (operand._type == "Unknown")
			{
				std::cout << opcode.opcode << std::endl;
				std::cout << operand._content << std::endl;
			}
			else if(operand._type.starts_with("imm"))
			{
				if (operand._content.starts_with('$'))
					operand._content.erase(0, 1);

				int bitCount = std::stoi(operand._type.substr(3, operand._type.size() - 3));

				if (Globals::DEBUG)
					std::cout << "immediate size : " << bitCount << std::endl;

				int byteCount = bitCount / 8;
				int value = std::stoi(operand._content);

				if (Globals::DEBUG)
					std::cout << "immediate value : " << value << std::endl;

				std::vector<unsigned char> asBytes = convertToBytes(value, byteCount);

				bytes.insert(bytes.end(), asBytes.begin(), asBytes.end());
			}
		}
	}
	
	
	return bytes;
}

void HexGenerator::generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols)
{
	std::map<std::string, std::vector<byte>> sectionBytes;
	std::vector<std::string> defined;

	for (const auto& it : symbols)
		defined.push_back(it.second.symName);

	int sectNum = 0;
	int prevCommands = 0;

	for (auto& section : sections)
	{
		std::vector<byte> bytes;
		std::string content = section.second.content;

		std::stringstream ss(content);
		std::string line;
	
		while (std::getline(ss, line))
		{
			std::stringstream liness(line);
			std::string command = "", gasName = "";
			std::string word;
			
			while (liness >> word)
			{
				//	For B, W, L, Q commands
				bool isUnique = false;

				std::string parent = HexGenerator::getParentCommand(toLower(word));
				bool isCommand = HexGenerator::isCommand(toUpper(word));

				if (word.ends_with(':'))
					word.pop_back();

				if (parent != "" && !isCommand)
				{
					command = parent;
					gasName = word;
					isUnique = true;
				}

				else if (isCommand)
				{
					command = toUpper(word);
					gasName = "";
					isUnique = false;
				}
				if (isUnique || isCommand)
				{
					prevCommands++;

					std::vector<Operand> operands = HexGenerator::getOperands(liness, word);
					Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, gasName, operands);
					std::vector<byte> commandBits = HexGenerator::getCommandBits(correctOpCode, sectionBytes[section.first].size(), symbols);
					sectionBytes[section.first].insert(sectionBytes[section.first].end(), commandBits.begin(), commandBits.end());


					if (Globals::DEBUG)
						std::cout << "turned asm command to its bits" << std::endl;
				}

				// find symbol start, update it
				else if (symbols.find(word) != symbols.end() && vectorFind(defined, word) && word != "")
				{
					symbols[word].sectNum = (uint)sectNum;
					symbols[word].symValue = (uint)sectionBytes[section.first].size();
					symbols[word].symName = word;

					// Add debug check
					if (Globals::DEBUG)
						std::cout << word << std::endl;
				}
				// find .globl directives, ignore them
				else if (word == ".global" || word == ".globl")
				{
					liness >> word;
				}

				// help prints
				if (Globals::DEBUG)
				{
					std::cout << word << " | ";
					std::cout << toUpper(word) << std::endl;
				}
			}
		}

		sectNum++;

		// test prints
		if (Globals::DEBUG)
			for (byte bite : bytes)
				std::cout << bite;
	}

	// more test prints
	for (std::pair<std::string, CoffSymbol> sym : symbols)
	{
		std::cout << "\033[36m" << sym.second.symName << ", " << sym.second.symValue << "\033[0m" << std::endl;
	}

}
