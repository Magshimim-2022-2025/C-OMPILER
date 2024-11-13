#include "AsmFile.h"

asmFile::asmFile(std::string content)
{

	this->content = content;

	if (DEBUG)
		std::cout << "the content of the file that was passed was " << this->content;

	this->loadAsmFile();
}


void asmFile::loadAsmFile()
{
	std::string nextWord;
	std::stringstream stream(this->content);

	std::map<std::string, std::string> sectionContents;

	std::string currSect;

	bool parsingSymbolDef = false;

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

			if (DEBUG)
				std::cout << "switching section to " << nextWord << std::endl;
			
			currSect = nextWord;
		}
		else if(nextWord == ".def")
		{
			parsingSymbolDef = true;
		}
		else if(nextWord == ".endef")
		{
			parsingSymbolDef = false;
		}
		else
		{
			if (!parsingSymbolDef)
				sectionContents[currSect] += nextWord + " ";

			else
				if (DEBUG)
					std::cout << "part of symbol" << std::endl;
		}
	}


	for (std::pair<std::string, std::string> content : sectionContents)
	{
		std::cout << "section : " << content.first << "\t content : " << content.second << std::endl;
	}
}
