#include "HexGenerator.h"


std::map<std::string, std::vector<TableOpcode>> HexGenerator::HexGenerator::opcodes;
bool Globals::findingSyms;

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

						HexGenerator::opcodes[name].push_back(TableOpcode(opcode, name, "", operands));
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

					if (option.contains("o"))
					{
						std::string regOpcode = option["o"].dump();
						regOpcode.erase(std::remove(regOpcode.begin(), regOpcode.end(), '"'), regOpcode.end());

						HexGenerator::opcodes[name].push_back(TableOpcode(code, name, regOpcode, operands));
					}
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

std::vector<Operand> HexGenerator::getOperands(std::stringstream& ss, std::string& word, std::map<std::string, int>& labels, std::map<std::string, CoffSymbol>& symbols)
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

			operands.push_back(Operand(currentOperand, labels, symbols));

			currentOperand = "";
			operand2 = true;
		}

	}

	currentOperand = Helper::trim(currentOperand);

	if (!currentOperand.empty())
		operands.push_back(Operand(currentOperand, labels, symbols));

	return operands;
}

bool HexGenerator::getCorrectOpCodeImm(std::vector<Operand> operands, TableOpcode it, int i)
{
	if (operands[i]._type == "imm8" && !Helper::vectorFind(it.operands[i]._types, std::string("imm8")) &&
		!Helper::vectorFind(it.operands[i]._types, std::string("imm16")) &&
		!Helper::vectorFind(it.operands[i]._types, std::string("imm32")))
		return false;

	else if (operands[i]._type == "imm16" && !Helper::vectorFind(it.operands[i]._types, std::string("imm16")))
		return false;

	else if (operands[i]._type == "imm32" && !Helper::vectorFind(it.operands[i]._types, std::string("imm32")))
		return false;

	return true;
}

Opcode HexGenerator::getCorrectOpCode(std::string command, std::vector<Operand> operands)
{
	for (const auto& it : HexGenerator::opcodes.at(command))
	{
		bool found = true;
		bool spacialValue = false;

		std::string regOpcode = it.regOpcode;

 		if (operands.size() == it.operands.size())
		{
			for (int i = 0; i < operands.size(); i++)
			{
				if (Helper::vectorFind(it.operands[i]._types, Helper::toUpper(operands[i]._content)))
				{
					spacialValue = true;

					for (i += 1; i < operands.size(); i++)
					{
						if (operands[i]._type.starts_with("imm"))
						{
							if (!HexGenerator::getCorrectOpCodeImm(operands, it, i))
							{
								i = operands.size();
								found = false;
								spacialValue = false;
							}
						}

						else if (!Helper::vectorFind(it.operands[i]._types, operands[i]._type))
						{
							i = operands.size();
							found = false;
							spacialValue = false;
						}
					}

					//	Handling operands like registers' names...
					if (found && spacialValue)
					{
						for (int i = 0; i < it.operands.size(); i++)
						{
							if (operands[i]._type == "imm8" && !Helper::vectorFind(it.operands[i]._types, operands[i]._type))
								operands[i]._type = "imm16";

							if (operands[i]._type == "imm16" && !Helper::vectorFind(it.operands[i]._types, operands[i]._type))
								operands[i]._type = "imm32";
						}

						return Opcode(it.opcode, it.name, regOpcode, operands);
					}
				}

				if (operands[i]._type.starts_with("imm"))
				{
					if (!HexGenerator::getCorrectOpCodeImm(operands, it, i))
					{
						i = operands.size();
						found = false;
						spacialValue = false;
					}
				}

				else if (!Helper::vectorFind(it.operands[i]._types, operands[i]._type))
				{
					i = operands.size();
					found = false;
				}
			}

			if (found)
			{
				for (int i = 0; i < it.operands.size(); i++)
				{
					if (operands[i]._type == "imm8" && !Helper::vectorFind(it.operands[i]._types, operands[i]._type))
						operands[i]._type = "imm16";

					if (operands[i]._type == "imm16" && !Helper::vectorFind(it.operands[i]._types, operands[i]._type))
						operands[i]._type = "imm32";
				}

				return Opcode(it.opcode, it.name, regOpcode, operands);
			}
		}
	}

	return Opcode(0b10010000, "NOP", "", operands);
}

std::vector<std::string> HexGenerator::getAddressContent(std::string str)
{
	std::vector<std::string> content;
	std::string current = "";

	for (char ch : str)
	{
		if (!Helper::vectorFind({ '*','/','-','+' }, ch))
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

	return content;
}

std::vector<int> HexGenerator::parseAddressContent(std::string str)
{
	std::vector<std::string> content = HexGenerator::getAddressContent(str);

	int regCount = 0;

	/*
		-1:	Default value for unfound base and index registers
		1:	Default value for unfound scale constant
		0:	Default value for unfound constant offset
	*/
	std::vector<int> data = { -1, -1, 1, 0 };

	for (int j = 0; j < content.size(); j++)
	{
		if (Helper::isRegister(Helper::toUpper(content[j])) && j + 2 < content.size() && content[j + 1] == "*" && !Helper::vectorFind({ "1", "2", "4", "8" }, content[j + 2]))
			throw ("The scale constant must be in { 1, 2, 4, 8 } !");

		if (Helper::isRegister(Helper::toUpper(content[j])))
		{
			regCount++;

			if (regCount == 1)
				data[0] = Globals::register_id_map.at(Helper::toUpper(content[j]));

			else if (regCount == 2)
				data[1] = Globals::register_id_map.at(Helper::toUpper(content[j]));

		}

		if (Helper::isNumber(content[j]))
		{
			if (j - 1 > 0 && content[j - 1] == "*")
				data[2] = std::stoi(content[j]);

			if (j - 1 > 0 && Helper::vectorFind({ "+", "-" }, content[j - 1]))
			{
				data[3] = std::stoi(content[j]);

				if (content[j - 1] == "-")
					data[3] = -data[3];
			}
		}

	}

	return data;
}

void HexGenerator::getAddressModRm(std::vector<int> addressData, int& mod, int& rm, int dispSize)
{
	if (addressData[0] != -1 && addressData[1] != -1 && addressData[3] != 0)			//	[base + index * scale + constant]
	{
		mod = dispSize;
		rm = 4;
	}

	else if (addressData[0] != -1 && addressData[1] != -1 && addressData[3] == 0)	//	[base + index * scale]
	{
		mod = 0;
		rm = 4;
	}

	else if (addressData[0] != -1 && addressData[1] == -1 && addressData[3] != 0)	//	[base + constant]
	{
		mod = dispSize;
		rm = addressData[0];
	}

	else if (addressData[0] != -1 && addressData[1] == -1 && addressData[3] == 0)	//	[base]
	{
		mod = 0;
		rm = addressData[0];
	}

	else if (addressData[0] == -1 && addressData[1] != -1 && addressData[3] != 0)	//	[index * scale + constant]
	{
		mod = dispSize;
		rm = addressData[0];
	}

	else if (addressData[0] == -1 && addressData[1] != -1 && addressData[3] != 0)	//	[index * scale]
	{
		mod = 2;
		rm = 4;
	}
}

int HexGenerator::getCorrectRegOpcode(Opcode& opcode, int i)
{
	if (opcode.regOpcode == "r" && i == 0 && i + 1 < opcode.operands.size() && Helper::isRegister(Helper::toUpper(opcode.operands[1]._content)))
		return Globals::register_id_map.at(Helper::toUpper(opcode.operands[i + 1]._content));

	else if (opcode.regOpcode == "r" && i == 1 && Helper::isRegister(Helper::toUpper(opcode.operands[0]._content)))
		return Globals::register_id_map.at(Helper::toUpper(opcode.operands[i - 1]._content));

	else if (opcode.regOpcode != "r" && Helper::isNumber(opcode.regOpcode))
		return std::stoi(opcode.regOpcode);

	return 0;
}

std::vector<byte> HexGenerator::getBitsAddress(Opcode opcode, int i)
{
	size_t start = opcode.operands[i]._content.find('['), end = opcode.operands[i]._content.find(']');
	std::string str = opcode.operands[i]._content.substr(start + 1, end - start - 1);

	std::vector<int> addressData = HexGenerator::parseAddressContent(str);
	std::vector<byte> constant = Helper::convertToBytes(addressData[3], opcode.operands[i]._size - 1);

	int constBytes = 1;

	if (Helper::can4Bytes(addressData[3]) && !Helper::can1Byte(addressData[3]))
		constBytes = 2;

	int mod = 0, rm = 0;
	HexGenerator::getAddressModRm(addressData, mod, rm, constBytes);
	int regOpcode = HexGenerator::getCorrectRegOpcode(opcode, i);

	byte modrm((mod << 6) | (regOpcode << 3) | rm);
	if (addressData[1] == -1)
	{
		addressData[1] = 4;
		addressData[2] = 0;
	}

	if (addressData[0] == -1)
		addressData[0] = 4;

	byte sib((addressData[2] << 6) | (addressData[1] << 3) | addressData[0]);

	std::vector<byte> bits = { modrm };

	if (mod != 3 && rm == 4)
		bits.push_back(sib);

	if (addressData[3] != 0)
		bits.insert(bits.end(), constant.begin(), constant.end());


	return bits;
}

std::vector<byte> HexGenerator::getCommandBits(Opcode opcode, int currByteCount, std::map<std::string, CoffSymbol>& symbols, std::map<std::string, int> labels, bool getLabels)
{
	std::vector<byte> bytes;
	bytes.push_back(opcode.opcode);

	for (int i = 0; i < opcode.operands.size(); i++)
	{
		bool isRegister1 = false, isRegister2 = false;

		if (opcode.operands.size() == 2)
		{
			isRegister1 = opcode.operands[0]._type.find('r') != std::string::npos && opcode.operands[0]._content.find("[") == std::string::npos;
			isRegister2 = opcode.operands[1]._type.find('r') != std::string::npos && opcode.operands[1]._content.find("[") == std::string::npos;
		}

		Helper::debugPrint("Operand", opcode.operands[i]._type + "\t\t" + opcode.operands[i]._content);

		if (opcode.operands[i]._type == "Unknown")
			bytes.push_back(byte());

		else if (Helper::vectorFind({ "MUL", "IMUL", "DIV", "IDIV" }, opcode.name))
		{
			std::map<std::string, int> commandsReg = { {"MUL", 4}, {"IMUL", 5}, {"DIV", 6}, {"IDIV", 7} };

			if (opcode.operands[i]._type.starts_with('m'))
			{
				std::vector<byte> temp = HexGenerator::getBitsAddress(opcode, i);
				bytes.insert(bytes.end(), temp.begin(), temp.end());
			}

			else if (opcode.operands[i]._type.starts_with('r'))
			{
				std::bitset<2> mod = 11;
				std::bitset<3> regOpcode = commandsReg.at(opcode.name), rm = Globals::register_id_map.at(Helper::toUpper(opcode.operands[i]._content));
				byte modrm = (mod.to_ulong() << 6) | (regOpcode.to_ulong() << 3) | rm.to_ulong();
				bytes.push_back(modrm);
			}
		}

		else if (opcode.operands[i]._type.starts_with("rel"))
		{
			int sizeByte = std::stoi(opcode.operands[i]._type.substr(3)) / 8;

			std::vector<byte> temp;

			if (labels.find(opcode.operands[i]._content) != labels.end())
				temp = Helper::convertToBytes(labels.at(opcode.operands[i]._content), sizeByte);

			if (symbols.find(opcode.operands[i]._content) != symbols.end())
			{
				CoffSymbol sym = symbols.at(opcode.operands[i]._content);
				if (sym.isDefined)
					temp = Helper::convertToBytes(sym.symValue, sizeByte);
				else
				{
					temp = Helper::convertToBytes(0, sizeByte);
					if(!Globals::findingSyms)
						Globals::relocs.push_back(CoffRelocation { (unsigned int)currByteCount + 1, (unsigned int)Helper::findIndexOfSymbol(sym.symName, symbols), 0x14 });
				}
			}

			bytes.insert(bytes.end(), temp.begin(), temp.end());
		}
		
		else if (opcode.operands[i]._type == "Unknown" && !getLabels)
			std::cout << "Opcode:\t" << opcode.opcode << "\t\t" << "Operand's content:\t" << opcode.operands[i]._content << std::endl;

		else if(opcode.operands[i]._type.starts_with("imm") && Helper::isNumber(opcode.operands[i]._content))
		{
			if (Globals::DEBUG)
				std::cout << "immediate size : " << opcode.operands[i]._content << std::endl;

			std::vector<byte> temp = Helper::convertToBytes(std::stoi(opcode.operands[i]._content), (std::stoi(opcode.operands[i]._type.substr(3)) / 8) == 2 ? 4 : (std::stoi(opcode.operands[i]._type.substr(3)) / 8));
			bytes.insert(bytes.end(), temp.begin(), temp.end());

			if (Globals::DEBUG)
				std::cout << "size of temp array is " << temp.size() << std::endl;


			if (opcode.operands[i].isSpecial && !getLabels)
				Globals::relocs.push_back(CoffRelocation{ (unsigned int)currByteCount+3, 0, 0x6 });
		}

		else if (isRegister1 && isRegister2)
		{
			std::bitset<2> bit_mod = 3;
			std::bitset<3> bit_regOpcode = Globals::register_id_map.at(Helper::toUpper(opcode.operands[1]._content)), bit_rm = Globals::register_id_map.at(Helper::toUpper(opcode.operands[0]._content));

			byte temp = (bit_mod.to_ulong() << 6) | (bit_regOpcode.to_ulong() << 3) | bit_rm.to_ulong();;
			bytes.push_back(temp);
			return bytes;
		}

		else if (isRegister1 && Helper::isNumber(opcode.operands[1]._content))
		{
			std::bitset<2>bit_mod = 3;
			std::bitset<3> bit_regOpcode = std::stoi(opcode.regOpcode), bit_rm = Globals::register_id_map.at(Helper::toUpper(opcode.operands[0]._content));
			byte temp = (bit_mod.to_ulong() << 6) | (bit_regOpcode.to_ulong() << 3) | bit_rm.to_ulong();;
			bytes.push_back(temp);
		}

		else if (opcode.operands[i]._type.starts_with('m') && opcode.operands[i]._content.find('[') != std::string::npos)
		{
			std::vector<byte> temp = HexGenerator::getBitsAddress(opcode, i);
			bytes.insert(bytes.end(), temp.begin(), temp.end());
		}
	}	
	
	return bytes;
}

void HexGenerator::generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols, std::map<std::string, int>& labels, bool getLabels)
{
	std::map<std::string, std::vector<byte>> sectionBytes;

	int sectNum = 0;
	int prevCommands = 0;
	std::string prevCommand = "";
	bool setLastWord = false;
	Globals::findingSyms = getLabels;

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
			
			int wordIndex = 0;

			while (liness >> word)
			{
				setLastWord = false;
				wordIndex++;

				bool isCommand = HexGenerator::isCommand(Helper::toUpper(word));

				if (word.ends_with(':'))
					word.pop_back();


				if (isCommand)
					command = Helper::toUpper(word);

				if(!isCommand)
				{
					if (word == ".ascii")
					{
						std::string newString = "";

						std::string streamIter;

						while(liness >> streamIter)
						{
							newString += " ";
							newString += streamIter;
						}
						
						newString = Helper::replaceAll(newString, "\"", "");
						newString = Helper::replaceAll(newString, "\\0", "");

						for(char ch : newString)
						{
							sectionBytes[section.first].push_back((byte)ch);
						}
						sectionBytes[section.first].push_back(0); // terminate the string because we unterminate it 2 lines above this
					}
				}


				// order of operation:
				// create the symbols ( possibly alr done ) 
				// mark the symbols as special somehow
				// when using these special symbols create reloc entries for them too while also adding the offset for now


				if (isCommand)
				{
					prevCommands++;

					std::vector<Operand> operands = HexGenerator::getOperands(liness, word, labels, symbols);

					Opcode correctOpCode = HexGenerator::getCorrectOpCode(command, operands);
					std::vector<byte> commandBits = HexGenerator::getCommandBits(correctOpCode, sectionBytes[section.first].size(), symbols, labels, getLabels);
					
					if (!getLabels)
					{
						std::cout << liness.str() << "\t";

						for (const auto& bitset : commandBits)
						{
							std::stringstream ss;
							ss << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << bitset.to_ulong() << " ";

							std::cout << ss.str() << " ";
						}

						std::cout << std::endl;
					}

					sectionBytes.at(section.first).insert(sectionBytes.at(section.first).end(), commandBits.begin(), commandBits.end());

					Helper::debugPrint("Asm To bits convert", "Converted command to bits");
				}

				// find symbol start, update it
				else if (symbols.find(word) != symbols.end())
				{
					symbols[word].sectNum = (uint)sectNum;
					symbols[word].symValue = (uint)sectionBytes[section.first].size();
					symbols[word].symName = word;

					if ((prevCommand == ".global" | prevCommand == ".globl") == 1)
					{
						symbols[word].isDefined = true;
					}

					// Add debug check
					Helper::debugPrint("Current word", word);
				}

				else if (symbols.find(word) == symbols.end() && wordIndex == 1 && !word.starts_with('.'))
					labels[word] = (uint)sectionBytes[section.first].size();

				// find .globl directives, ignore them
				else if (word == ".global" || word == ".globl")
				{
					prevCommand = word;
					setLastWord = true;
					liness >> word;
				}

				if(!setLastWord)
				{
					prevCommand = word;
				}

				// help prints
				Helper::debugPrint("Current word", word);
			}
		}

		sectNum++;

		// test prints
		if (Globals::DEBUG)
			for (byte bite : bytes)
				std::cout << bite;
	}

	if (!getLabels)
	{
		int max = 0;
		for (const auto& pair : symbols)
			max = std::max(max, (int)pair.first.size());

		for (const auto& pair : labels)
			max = std::max(max, (int)pair.first.size());

		for (const auto& sym : symbols)
			std::cout << (sym.second.isDefined ? "\033[36m" : "") << std::setw(max) << std::left << sym.second.symName << "\033[0m\t" << std::setw(5) << sym.second.symValue << std::endl;

		for (const auto& label : labels)
			std::cout << "\033[33m" << std::setw(max) << std::left << label.first << "\033[0m\t" << std::setw(5) << label.second << std::endl;
	}

	if(Globals::DEBUG)
	{
		for(byte bite : sectionBytes[".rdata"])
			std::cout << std::hex << std::setfill('0') << std::setw(2) << (bite.to_ulong());

		std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl;
	

		std::cout <<  std::endl;

		for (byte bite : sectionBytes[".text"])
			std::cout << std::hex << std::setfill('0') << std::setw(2) << (bite.to_ulong());

		std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl;

	}

	if(Globals::DEBUG)
	{
		for(CoffRelocation reloc : Globals::relocs)
		{
			std::cout << "relocation needed for symbol number " << reloc.SymInx << " at code location " << reloc.virtAddr << std::endl;
		}
	}

	if(!getLabels)
	{
		CreateOutputFile("testFiles/output.o", sectionBytes, symbols, Globals::relocs, {});
	}

}
