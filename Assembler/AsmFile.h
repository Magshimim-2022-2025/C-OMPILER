#pragma once
#include "Assembler.h"
#include "context.h"

class asmFile
{
	public:
		std::map<std::string, AsmSection> sections;
		std::map<std::string, CoffSymbol> symbols;

		/// <summary>
		/// The constructor of an assembly file object.
		/// </summary>
		/// <param name="content">:	The file's content</param>
		asmFile(std::string content);
		

	private:
		std::string content;

		/// <summary>
		/// This function parse an assembly file.
		/// </summary>
		void loadAsmFile(void);	

		/// <summary>
		/// 
		/// </summary>
		/// <param name="part"></param>
		/// <returns></returns>
		static int parseSymPart(std::string part);

		/// <summary>
		/// This function extracts the name of the current symbol from its info.
		/// </summary>
		/// <param name="symInfo">:	The entire info about the current symbol</param>
		/// <returns>The name of the current symbol</returns>
		static std::string getSymbolName(std::string& symInfo);

		/// <summary>
		/// This function extracts the storage class of the current symbol from its info.
		/// </summary>
		/// <param name="symInfo">:	The entire info about the current symbol</param>
		/// <returns>The storage class of the symbol</returns>
		static int getSymbolStorageClass(std::string& symInfo);

		/// <summary>
		/// This function extracts the type of the symbol.
		/// </summary>
		/// <param name="symInfo">:	The entire info about the current symbol</param>
		/// <returns>The type of the symbol</returns>
		static int getSymbolType(std::string& symInfo);

		/// <summary>
		/// This function adds the current symbol to the list of all symbols
		/// </summary>
		/// <param name="symInfo">:	The entire info about the current symbol</param>
		void addSymbol(std::string symInfo);

		void hexify();
};