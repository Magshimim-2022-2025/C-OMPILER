#include "SectionLoader.h"

int SectionLoader::parseSymPart(std::string part)
{
	int res = 0;

	// trim it, find only the number
	Helper::trim(part);
	part = part.substr(part.find(" "), part.length());

	// turn the number to a into and store it
	res = atoi(part.c_str());
	return res;
}

std::string SectionLoader::getSymbolName(std::string& symInfo)
{
	std::string symName = symInfo.substr(0, symInfo.find(";"));
	symInfo = symInfo.substr(symInfo.find(";") + 1, symInfo.length());

	Helper::debugPrint("Symbol's data", "Name:\t" + symName);

	return symName;
}

int SectionLoader::getSymbolStorageClass(std::string& symInfo)
{
	std::string tmp = symInfo.substr(0, symInfo.find(";"));
	symInfo = symInfo.substr(symInfo.find(";") + 1, symInfo.length());

	int storageClass = SectionLoader::parseSymPart(tmp);

	Helper::debugPrint("Storage class", std::to_string(storageClass));

	return storageClass;
}

int SectionLoader::getSymbolType(std::string& symInfo)
{
	std::string tmp = symInfo.substr(0, symInfo.find(";"));
	int type = SectionLoader::parseSymPart(tmp);

	Helper::debugPrint("Type", std::to_string(type));

	return type;
}

void SectionLoader::addSymbol(std::string symInfo, std::map<std::string, CoffSymbol>& symbols)
{
	std::cout << "symbol info : " << symInfo << std::endl;

	//	Extracting the name of the current symbol
	std::string symName = SectionLoader::getSymbolName(symInfo);

	//	Extracting the storage class of the current symbol
	int storageClass = SectionLoader::getSymbolStorageClass(symInfo);

	//	Extracting the type if the current symbol
	int symType = SectionLoader::getSymbolType(symInfo);

	CoffSymbol sym(symName, 0, 0, symType, storageClass, 0);
	symbols[symName] = sym;
}

void SectionLoader::loadSections(std::string content, std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols)
{
	std::string currSection = "", currSymbol = "";
	std::stringstream ss(content);
	std::string line;

	std::map<std::string, std::string> sectionContents;

	bool parsingSymbolDef = false;
	// loop over every word in the document, looking for section directives
	while (std::getline(ss, line))
	{
		std::stringstream liness(line);
		std::string nextWord;

		while (liness >> nextWord)
		{
			// ToDo: find list of these and turn them to normal things
			if (nextWord == ".text" || nextWord == ".data")
			{
				Helper::debugPrint("Section switch", "Switching to test section");

				currSection = nextWord;
			}

			else if (nextWord == ".section")
			{
				liness >> nextWord;

				nextWord = nextWord.substr(0, nextWord.find(","));

				Helper::debugPrint("Section switch", "Switching to " + nextWord + " section");

				currSection = nextWord;
			}

			else if (nextWord == ".def")
			{
				parsingSymbolDef = true;
				currSymbol = "";
			}

			else if (nextWord == ".endef")
			{
				parsingSymbolDef = false;
				SectionLoader::addSymbol(currSymbol, symbols);
			}

			else
			{
				if (!parsingSymbolDef)
					sectionContents[currSection] += nextWord + " ";

				else
				{
					Helper::debugPrint("Symbol parts", "Part of a symbol");

					currSymbol += nextWord + " ";
				}
			}
		}

		sectionContents[currSection] += "\n";
	}

	for (std::pair<std::string, std::string> content : sectionContents)
	{
		Helper::debugPrint("Section data", "Name:\t" + content.first + "\t\tContent:\t" + content.second);

		sections[content.first] = AsmSection(content.second);
	}
}