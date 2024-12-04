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

						HexGenerator::opcodes[name].push_back(TableOpcode(opcode, operands));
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

					HexGenerator::opcodes[name].push_back(TableOpcode(code, operands));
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

bool HexGenerator::isCommand(std::string command)
{
	for (const auto& it : HexGenerator::opcodes)
		if (command == it.first)
			return true;

	return false;
}

std::vector<Operand> HexGenerator::getOperands(std::stringstream& ss, std::string& word)
{
	std::vector<Operand> operands;

	std::string currentOperand = "";
	bool operand2 = false;

	while (ss >> word)
	{
		currentOperand += word + " ";

		if (!operand2 && currentOperand.find(',') != std::string::npos)
		{
			
			currentOperand.erase(remove(currentOperand.begin(), currentOperand.end(), ','), currentOperand.end());
			currentOperand.pop_back();

			operands.push_back(currentOperand);

			currentOperand = "";
			operand2 = true;
		}

	}

	if (!currentOperand.empty())
		currentOperand.pop_back();

	operands.push_back(currentOperand);

	return operands;
}

Opcode HexGenerator::getCorrectOpCode(std::string command, std::vector<Operand> operands)
{
	for (const auto& it : HexGenerator::opcodes.at(command))
	{
		bool found = true;
		bool spacialValue = false;

		if (operands.size() == it.operands.size())
		{
			for (int i = 0; i < operands.size(); i++)
			{
				if (vectorFind(it.operands[i]._types, toUpper(operands[i]._content)))
				{
					spacialValue = true;

					for (i += 1; i < operands.size(); i++)
					{
						if (!vectorFind(it.operands[i]._types, operands[i]._type))
						{
							i = operands.size();
							found = false;
							spacialValue = false;
						}
					}

					if (found && spacialValue)
						return Opcode(it.opcode, operands);
				}

				if (!vectorFind(it.operands[i]._types, operands[i]._type))
				{
					i = operands.size();
					found = false;
				}
			}

			if (found)
				return Opcode(it.opcode, operands);
		}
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
			debugPrint("Operand", operand._type + "\t\t" + operand._content);
		
			if (operand._type == "Unknown")
				std::cout << "Opcode:\t" << opcode.opcode << "\t\t" << "Operand's content:\t" << operand._content << std::endl;

			else if(operand._type.starts_with("imm"))
			{
				int bitCount = std::stoi(operand._type.substr(3, operand._type.size() - 3));

				debugPrint("Immediate size", std::to_string(bitCount));

				int byteCount = bitCount / 8;
				int value = std::stoi(operand._content);

				debugPrint("Immediate value", operand._content);

				std::vector<unsigned char> asBytes = convertToBytes(value, byteCount);

				bytes.insert(bytes.end(), asBytes.begin(), asBytes.end());
			}

			else if (operand._type.starts_with('m'))
			{
				std::map<std::string, unsigned int> base_registers = { {"EAX", 0}, {"EBX", 1}, {"ECX", 2}, {"EDX", 3}, {"ESI", 4}, {"EDI", 5}, {"EBP", 6}, {"ESP", 7} };
				std::map<std::string, unsigned int> index_registers = { {"ESI", 4}, {"EDI", 5} };

				if (operand._content.find('[') != std::string::npos)
				{
					std::vector<std::string> content;

					std::string current = "";
					size_t start = operand._content.find('['), end = operand._content.find(']');

					std::string str = operand._content.substr(start + 1, end - start - 1);

					for (char ch : str)
					{
						if (!vectorFind({ '*','/','-','+' }, ch))
							current += ch;

						else
						{
							content.push_back(current);
							content.push_back(std::string(1, ch));
							current = "";
						}
					}

					if (!current.empty())
						content.push_back(current);

					std::cout << std::endl;

				}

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
			std::string command = "";
			std::string word;
			
			while (liness >> word)
			{
				bool isCommand = HexGenerator::isCommand(toUpper(word));

				if (word.ends_with(':'))
					word.pop_back();


				if (isCommand)
				{
					command = toUpper(word);
				}

				if (isCommand)
				{
					prevCommands++;

					std::vector<Operand> operands = HexGenerator::getOperands(liness, word);
					Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, operands);
					std::vector<byte> commandBits = HexGenerator::getCommandBits(correctOpCode, sectionBytes[section.first].size(), symbols);
					sectionBytes[section.first].insert(sectionBytes[section.first].end(), commandBits.begin(), commandBits.end());

					debugPrint("Asm To bits convert", "Converted command to bits");
				}

				// find symbol start, update it
				else if (symbols.find(word) != symbols.end() && vectorFind(defined, word) && word != "")
				{
					symbols[word].sectNum = (uint)sectNum;
					symbols[word].symValue = (uint)sectionBytes[section.first].size();
					symbols[word].symName = word;

					// Add debug check
					debugPrint("Current word", word);
				}
				// find .globl directives, ignore them
				else if (word == ".global" || word == ".globl")
				{
					liness >> word;
				}

				// help prints
				debugPrint("Current word", word);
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
