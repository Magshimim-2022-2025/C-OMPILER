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
	// loop over every word in the document, looking for section directives
	while(stream >> nextWord)
	{
		if(nextWord == ".text")
		{
			cout << "switching to text section" << std::endl;
			currSect = ".text";
		}
		else if(nextWord == ".section")
		{
			stream >> nextWord;
			cout << "switching section to " << nextWord << std::endl;
			currSect = nextWord;
		}
		else
		{
			sectionContents[currSect] += nextWord + " ";
		}
	}


	for (pair<string, string> content : sectionContents)
	{
		cout << "section : " << content.first << "\t content : " << content.second << endl;
	}
}
