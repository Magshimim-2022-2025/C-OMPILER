#include "HexGenerator.h"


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
		std::string opcode, command, op1 = "", op2 = "", op3 = "", opcount = "";

		getline(iss, command, ':');
		getline(iss, opcount, ':');
		getline(iss, opcode, ':');
		getline(iss, op1, ':');
		getline(iss, op2, ':');
		getline(iss, op3);

		// if the command doesnt exist alr, add it
		if (opcodes.find(command) == opcodes.end())
			opcodes[command] = { };

		Opcode n_opcode((byte)stoi(opcode, nullptr, 16), stoi(opcount), op1, op2, op3);
		opcodes[command].push_back(n_opcode);
	}
}

void HexGenerator::generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols)
{
	std::map<std::string, std::vector<byte>> sectionBytes;

	int sectNum = 0;

	HexGenerator::getOpcodes();

	for (std::pair<std::string, AsmSection> section : sections)
	{
		std::vector<byte> bytes;
		std::string content = section.second.content;

		std::stringstream ss(content);
		std::string word;

		std::string command = "";
		int counterOp = 0;

		while (ss >> word)
		{
			std::string cutWord = word.substr(0, word.length() - 1);

			// find opcode, translate it
			if (opcodes.find(toUpper(trim(word))) != opcodes.end())
			{
				word = toUpper(word);

				counterOp = 1;
				command = word;

				std::vector<std::string> operands;
				for (int i = 0; i < opcodes.at(command)[0].opcode; i++)
				{
					ss >> word;

					word.erase(remove(word.begin(), word.end(), ','), word.end());

					operands.push_back(word);
				}

				std::vector<std::string> types = {};

				std::map<std::string, std::string> x86Registers = {
					{"eax", "32"}, {"ebx", "32"}, {"ecx", "32"}, {"edx", "32"},
					{"esi", "32"}, {"edi", "32"}, {"ebp", "32"}, {"esp", "32"},
					{"ax", "16"}, {"bx", "16"}, {"cx", "16"}, {"dx", "16"},
					{"si", "16"}, {"di", "16"}, {"bp", "16"}, {"sp", "16"},
					{"al", "8"}, {"bl", "8"}, {"cl", "8"}, {"dl", "8"},
					{"ah", "8"}, {"bh", "8"}, {"ch", "8"}, {"dh", "8"},
					{"eip", "32"}, {"eflags", "32"}, {"cs", "16"}, {"ds", "16"},
					{"es", "16"}, {"fs", "16"}, {"gs", "16"}, {"ss", "16"}
				};

				for (int j = 0; j < operands.size(); j++)
				{
					if (operands[j].starts_with("%"))
						operands[j].erase(0, 1);

					if (x86Registers.find(operands[j]) != x86Registers.end())
					{
						if (x86Registers[operands[j]] == "32")
							types.push_back("r16/32");

						else
							types.push_back("r" + x86Registers[operands[j]]);
					}

					if (operands[j].starts_with('$') && !operands[j].empty() && std::all_of(operands[j].begin() + 1, operands[j].end(), ::isdigit))
					{
						word = operands[j];
						word.erase(word.begin());
						long long num = stoi(word);

						if (can4Bytes(num))
							types.push_back("imm16/32");

						else if (can2Bytes(num))
							types.push_back("imm16");

						else if (can1Byte(num))
							types.push_back("imm8");
					}

					if (operands[j].find('(') != std::string::npos && operands[j].find("%") != std::string::npos)
					{
						size_t start = operands[j].find('(') + 1;
						size_t end = operands[j].find(')');
						std::string temp = operands[j].substr(start, end - start);

						if (x86Registers.find(temp) != x86Registers.end())
						{
							if (x86Registers[temp] == "32")
								types.push_back("r16/32");

							else
								types.push_back("r" + x86Registers[temp]);
						}
					}

				}

				size_t i = 0;
				for (i = 0; i < opcodes.at(command).size(); i++)
				{




				}

				bytes.push_back(opcodes.at(command)[i - 1].opcode);

				std::cout << "turned asm command to its bits" << std::endl;
			}
			// find symbol start, update it
			else if (symbols.find(cutWord) != symbols.end())
			{
				symbols[cutWord].sectNum = (uint)sectNum;
				symbols[cutWord].symValue = (uint)bytes.size();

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
