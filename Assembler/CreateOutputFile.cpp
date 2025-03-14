#include "CreateOutputFile.h"
#include <iomanip>
#include <cstring>
#include <stdexcept>

void CreateOutputFile(const std::string fileName, const std::map<std::string, std::vector<byte>>& sections, const std::map<std::string, CoffSymbol>& symbols, const std::vector<CoffRelocation>& relocs, std::vector<std::string> strings)
{
	std::vector<byte> sectionContents;
	std::vector<COFF_SECTION_HEADER> sectionHeaders;
	std::ofstream outfile(fileName, std::ios::out | std::ios::binary);

	std::map<std::string, CoffSymbol> tempSymbols(symbols.begin(), symbols.end());
	std::map<std::string, std::vector<byte>> tempSections(sections.begin(), sections.end());


	// creating the phantom sections

	
	std::string mandatorySections[] = {".text", ".data", ".rdata"};

	for(std::string sectName :  mandatorySections)
		if(sections.find(sectName) == sections.end())
			tempSections[sectName] = {};
	

	ushort offset = 0;
	for (std::pair <std::string, std::vector<byte>> sect : sections)
		tempSymbols[sect.first] = CoffSymbol{ sect.first, 0, offset++, 0, 3, 0, true };
	

#pragma region creating the file header

	std::vector<byte> begin = convertToBytes2((ushort)332, 2);

	outfile.write(reinterpret_cast<const char*>(begin.data()), 2);

	std::vector<byte> sectionNum = convertToBytes2((ushort)tempSections.size(), 2);
	outfile.write(reinterpret_cast<const char*>(sectionNum.data()), 2);
	
	if (Globals::DEBUG)
	{
		for (byte bite : sectionNum)
			std::cout << bite << std::endl;

		std::cout << std::endl;
	}

	std::vector<byte> timestamp = convertToBytes2(0, 4);
	outfile.write(reinterpret_cast<const char*>(timestamp.data()), 4);
	
	int totalBytesLength = 0, textSectionIndex = 0, i = 0;
	for(const std::pair<std::string, std::vector<byte>> section : tempSections)
	{
		bool isTextSection = (section.first == ".text"), isData = section.first == ".data" || section.first == ".rdata";
		textSectionIndex =  isTextSection ? i : textSectionIndex;

		char str[8] = {};

		bool encounteredTerminator = false;
		for(int i = 0; i < 8; i++)
		{
			if (!encounteredTerminator)
				str[i] = section.first[i];
			else
				str[i] = 0;

			encounteredTerminator = str[i] == '\0' ? true : encounteredTerminator;
		}
		
		if (Globals::DEBUG)
		{
			std::cout << "the name string's contents are as follows: ";

			for (int i = 0; i < 8; i++)
				std::cout << (int)str[i] << " ";
		}

		// creation and initializing of header
		long virtAddr = 0, pAddr = 0;
		long sectSize = section.second.size();
		long sectContentOffset = sectSize != 0 ? tempSections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength : 0;
		long relocationPtr = 0; // temp, after loop end change text's value to the addr of the reloc table
		long lineNumberPtr = 0;
		ushort relocNumber = 0, lineNumberNum = 0;
		long flags = isTextSection ? 0x0020 : isData ? 0x0040 : 0x0080;

		COFF_SECTION_HEADER hdr = {str, pAddr, virtAddr, sectSize, sectContentOffset, relocationPtr, lineNumberPtr, relocNumber, lineNumberNum, flags};
		sectionHeaders.push_back(hdr);

		if(Globals::DEBUG)
		{
			std::cout << "created section header for section \"" << hdr.sectionName << "\", its contents are the following: { " <<
				"vAddr: " << virtAddr <<
				", pAddr: " << pAddr <<
				", size: " << sectSize <<
				", scnptr: " << sectContentOffset <<
				", relptr: " << 0 <<
				", lnnoptr: " << 0 <<
				", relocNum: " << 0 <<
				", lineNumAmount: " << 0 <<
				", flags: " << flags << " };" << std::endl;

			std::cout << std::endl;
		}
				
		// joining all section data
		totalBytesLength += section.second.size();
		sectionContents.insert(sectionContents.end(), section.second.begin(), section.second.end());
	
		i++;
	}

	// update text section data
	sectionHeaders[textSectionIndex].sectionRelocationPtr = tempSections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength;
	sectionHeaders[textSectionIndex].sectionRelocationCount = relocs.size();


	int symbolTableStart = tempSections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength + relocs.size() * RELOCATION_SIZE;

	if (Globals::DEBUG)
		std::cout << tempSections.size() << "," << SECTION_HEADER_SIZE << ", " << totalBytesLength << ", " << relocs.size() << ", " << RELOCATION_SIZE << std::endl;

	std::vector<byte> symbolTableLocation = convertToBytes2(symbolTableStart, 4);
	outfile.write(reinterpret_cast<const char*>(symbolTableLocation.data()), 4);

	std::vector<byte> symbolNum = convertToBytes2((ushort)tempSymbols.size(), 2);
	outfile.write(reinterpret_cast<const char*>(symbolNum.data()), 2);

	std::vector<byte> optHeaderSize = convertToBytes2(0, 4);
	outfile.write(reinterpret_cast<const char*>(optHeaderSize.data()), 4);

	std::vector<byte> flags = convertToBytes2(0x0401, 2);
	outfile.write(reinterpret_cast<const char*>(flags.data()), 2);

#pragma endregion

#pragma region appending the section headers

	std::vector<byte> output;

	for(int i = 0; i < sectionHeaders.size(); i++)
	{
		// turn the created struct into bytes
		char* headerPtr = (char*)(&sectionHeaders[i]);
		std::vector<byte> bytes(headerPtr, headerPtr + SECTION_HEADER_SIZE);
		
		// look, I do not know why, but the text section's name always has 0xFE appended after the null terminator, many parts of the code attempt fixing of this, non do. this is the best way I found to fix this, please fix it in a different way if you know how to.
		if(bytes[6] == 0xFE)
		{
			bytes[6] = 0;
		}

		output.insert(output.end(), bytes.begin(), bytes.end());

		if (Globals::DEBUG)
		{
			std::cout << "the section's header as bytes (binary) is ";

			for (byte bit : bytes)
				std::cout << std::hex << std::setfill('0') << std::setw(2) << (bit.to_ulong());
			
			std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl;
		}


	}

#pragma endregion

#pragma region appending the section data

	output.insert(output.end(), sectionContents.begin(), sectionContents.end());

#pragma endregion

#pragma region appending relocations

	for(CoffRelocation reloc : relocs)
	{

		if(reloc.type == 6)
		{
			reloc.SymInx = (unsigned int)Helper::findIndexOfSymbol(".rdata", tempSymbols);
		}
		else
		{
			auto tmp = symbols.begin();
			std::advance(tmp, reloc.SymInx);

			reloc.SymInx = Helper::findIndexOfSymbol(tmp->first, tempSymbols);
		}
		
		char* RelocationPtr = (char*)(&reloc);
		std::vector<byte> bytes(RelocationPtr, RelocationPtr + RELOCATION_SIZE);
		
		if (Globals::DEBUG)
		{
			std::cout << "the relocation object as bytes: { ";

			for (byte bit : bytes)
				std::cout << bit;

			std::cout << " };" << std::endl;
		}

		output.insert(output.end(), bytes.begin(), bytes.end());
	}
	
#pragma endregion

#pragma region appending symbols


	for (std::pair<std::string, CoffSymbol> sym : tempSymbols)
	{

		std::vector<byte> bytes = sym.second.getAsBytes();

		if (Globals::DEBUG)
		{
			std::cout << "bytes for symbol " << sym.first << " are : ";

			for (byte bit : bytes)
				std::cout << std::hex << std::setfill('0') << std::setw(2) << (bit.to_ulong());

			std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl;
		}

		output.insert(output.end(), bytes.begin(), bytes.end());
	}

#pragma endregion

#pragma region write everything to the file

	if (Globals::DEBUG)
	{
		for (byte bit : output)
			std::cout << std::hex << std::setfill('0') << std::setw(2) << (bit.to_ulong());

		std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl << std::endl;
	}

	for (size_t i = 0; i < output.size(); ++i)
		outfile.write(reinterpret_cast<const char*>(&output[i]), 1);

	//outfile.write(reinterpret_cast<const char*>(output.data()), output.size());
	outfile.close();
}
#pragma endregion