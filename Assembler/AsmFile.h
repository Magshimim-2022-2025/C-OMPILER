#pragma once
#include "Assembler.h"
#include "context.h"

class asmFile
{
	public:
		std::map<std::string, AsmSection> sections;
		std::map<std::string, CoffSymbol> symbols;

		asmFile(std::string content);
		static int parseSymPart(std::string part);

	private:
		std::string content;

	
		void loadAsmFile();	
		void addSymbol(std::string symInfo);
};