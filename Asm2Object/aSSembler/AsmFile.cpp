#include "AsmFile.h"

asmFile::asmFile(char* content)
{

	this->content = content;

	std::cout << "the content of the file that was passed was " << this->content;

	this->loadAsmFile();
}


void asmFile::loadAsmFile()
{
	
	string nextWord;
	stringstream stream(this->content);

	map<string, string> sectionContents;

	string currSect;

	bool parsingSymbolDef = false;

	// loop over every word in the document, looking for section directives
	while(stream >> nextWord)
	{
		// ToDo: find list of these and turn them to normal things
		if(nextWord == ".text" || nextWord == ".data")
		{
			cout << "switching to text section" << std::endl;
			currSect = nextWord;
		}
		else if(nextWord == ".section")
		{
			stream >> nextWord;
			cout << "switching section to " << nextWord << std::endl;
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
				cout << "part of symbol" << endl;
		}
	}


	for (pair<string, string> content : sectionContents)
	{
		cout << "section : " << content.first << "\t content : " << content.second << endl;
	}
}
