#pragma once
#include "Assembler.h"
#include "context.h"

class asmFile
{
	public:
		std::map<std::string, AsmSection> sections;
		std::map<std::string, CoffSymbol> symbols;

		asmFile(std::string content);
		

	private:
		std::string content;

	
		void loadAsmFile();	

		//	Parsing symbol
		static int parseSymPart(std::string part);
		static std::string getSymbolName(std::string& symInfo);
		static int getSymbolStorageClass(std::string& symInfo);
		static int getSymbolType(std::string& symInfo);

		void addSymbol(std::string symInfo);
};