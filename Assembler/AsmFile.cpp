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

				bytes.push_back(context::opcodes[word].opcode);

				for(int i = 0; i < context::opcodes[word].parameterCount; i++)
				{
					ss >> word;
				}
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

			else
			{
				bool flag = false;

				if (word.find(',') != std::string::npos)
				{
					word.pop_back();
					flag = true;
				}

				switch (counterOp)
				{
					case 1:
						op1 += word + " ";
						break;

					case 2:
						op2 += word + " ";
						break;

					case 3:
						op3 += word + " ";
						break;

					default:
						break;
				}

				if (flag)
					counterOp++;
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
