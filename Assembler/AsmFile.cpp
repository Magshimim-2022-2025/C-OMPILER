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
		std::cout << "section : " << content.first << "\t content : " << content.second << std::endl;
}
