#include "AsmFile.h"

asmFile::asmFile(std::string content)
{

	this->content = content;

	if (DEBUG)
		std::cout << "the content of the file that was passed was " << this->content;

	this->loadAsmFile();
}

int asmFile::parseSymPart(std::string part)
{
	int res = 0;

	// trim it, find only the number
	trim(part);
	part = part.substr(part.find(" "), part.length());

	// turn the number to a into and store it
	res = atoi(part.c_str());
	return res;
}

std::string asmFile::getSymbolName(std::string& symInfo)
{
	std::string symName = symInfo.substr(0, symInfo.find(";"));
	symInfo = symInfo.substr(symInfo.find(";") + 1, symInfo.length());

	if (DEBUG)
		std::cout << symName << std::endl;

	return symName;
}

int asmFile::getSymbolStorageClass(std::string& symInfo)
{
	std::string tmp = symInfo.substr(0, symInfo.find(";"));
	symInfo = symInfo.substr(symInfo.find(";") + 1, symInfo.length());

	int storageClass = asmFile::parseSymPart(tmp);

	if (DEBUG)
		std::cout << storageClass << std::endl;

	return storageClass;
}

int asmFile::getSymbolType(std::string& symInfo)
{
	std::string tmp = symInfo.substr(0, symInfo.find(";"));
	int type = asmFile::parseSymPart(tmp);

	if (DEBUG)
		std::cout << type << std::endl;

	return type;
}

void asmFile::addSymbol(std::string symInfo)
{
	std::cout << "symbol info : " << symInfo << std::endl;

	//	Extracting the name of the current symbol
	std::string symName	= asmFile::getSymbolName(symInfo);

	//	Extracting the storage class of the current symbol
	int storageClass	= asmFile::getSymbolStorageClass(symInfo);

	//	Extracting the type if the current symbol
	int symType			= asmFile::getSymbolType(symInfo);

	CoffSymbol sym(symName, 0, 0, symType, storageClass, 0);
	symbols[symName] = sym;
}

std::string ToUpper(std::string input)
{
	std::string output;

	for(char ch : input)
	{
		output += toupper(ch);
	}
	return output;
}

void asmFile::hexify()
{
	std::map<std::string, std::list<byte>> sectionBytes;

	int sectNum = 0;

	for (std::pair<std::string, AsmSection> section : this->sections)
	{
		std::list<byte> bytes;
		std::string content = section.second.content;

		std::stringstream ss(content);
		std::string word;
		
		std::string command = "", op1 = "", op2 = "", op3 = "";
		int counterOp = 0;

		while(ss >> word)
		{
			std::string cutWord = word.substr(0, word.length() - 1);

			// find opcode, translate it
			if(context::opcodes.find(ToUpper(trim(word))) != context::opcodes.end())
			{
				counterOp = 1;
				command = word;
				op1 = "";
				op2 = "";
				op3 = "";

				std::vector<std::string> operands;
				for(int i = 0; i < context::opcodes[word][0].opcount; i++)
				{
					ss >> word;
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

					if (operands[j].starts_with('$'))
					{
						if (can4Bytes(stoi(operands[j])))
							types.push_back("imm16/32");

						else if (can2Bytes(stoi(operands[j])))
							types.push_back("imm16");

						else if (can1Byte(stoi(operands[j])))
							types.push_back("imm8");
					}

					if (operands[j].find('(') != std::string::npos && operands[j].find("%") != std::string::npos)
					{
						size_t start = operands[j].find('(') + 1;
						size_t end = operands[j].find(')');
						std::string temp =  operands[j].substr(start, end - start);

						if (x86Registers.find(temp) != x86Registers.end())
						{
							if (x86Registers[temp] == "32")
								types.push_back("r16/32");

							else
								types.push_back("r" + x86Registers[temp]);
						}
					}
					}
				}

				size_t i = 0;
				for (i = 0; i < context::opcodes[word].size(); i++)
				{
					
				

					
				}

				bytes.push_back(context::opcodes[word][i].opcode);

				std::cout << "turned asm command to its bits" << std::endl;
			}
			// find symbol start, update it
			else if(this->symbols.find(cutWord) != this->symbols.end())
			{
				this->symbols[cutWord].sectNum = sectNum;
				this->symbols[cutWord].symValue = bytes.size();

				// Add debug check
				std::cout << cutWord << std::endl;
			}
			// find .globl directives, ignore them
			else if(word == ".global" || word == ".globl")
			{
				ss >> word;
			}
			
			// help prints
			if (DEBUG)
			{
				std::cout << word << " | ";
				std::cout << ToUpper(word) << std::endl;
			}

		}
		sectNum++;

		// test prints
		for(byte bite : bytes)
		{
			std::cout << bite;
		}
	}

	// more test prints
	for(std::pair<std::string, CoffSymbol> sym : this->symbols)
	{
		std::cout << "\033[36m" << sym.second.symName << ", " << sym.second.symValue << "\033[0m" << std::endl;
	}

}

void asmFile::loadAsmFile(void)
{
	// ToDo: organize these definitions, make them look good, split this function
	std::string nextWord = "";
	std::stringstream stream(this->content);

	std::map<std::string, std::string> sectionContents;

	std::string currSect = "";

	bool parsingSymbolDef = false;

	std::string currSym = "";

	// loop over every word in the document, looking for section directives
	while(stream >> nextWord)
	{
		// ToDo: find list of these and turn them to normal things
		if(nextWord == ".text" || nextWord == ".data")
		{
			if (DEBUG)
				std::cout << "switching to text section" << std::endl;

			currSect = nextWord;
		}
		else if(nextWord == ".section")
		{
			stream >> nextWord;

			nextWord = nextWord.substr(0, nextWord.find(","));

			if (DEBUG)
				std::cout << "switching section to " << nextWord << std::endl;
			
			currSect = nextWord;
		}
		else if(nextWord == ".def")
		{
			parsingSymbolDef = true;
			currSym = "";
		}
		else if(nextWord == ".endef")
		{
			parsingSymbolDef = false;
			this->addSymbol(currSym);
		}
		else
		{
			if (!parsingSymbolDef)
				sectionContents[currSect] += nextWord + " ";

			else 
			{
				if (DEBUG)
					std::cout << "part of symbol" << std::endl;
				currSym += nextWord + " ";
			}
		}
	}


	for (std::pair<std::string, std::string> content : sectionContents)
	{
		std::cout << "section : " << content.first << "\t content : " << content.second << std::endl;
		this->sections[content.first] = AsmSection(content.second);
	}

	this->hexify();
}
