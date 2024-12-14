#include "CreateOutputFile.h"
#include <iomanip>
#define COFF_HEADER_SIZE 20
#define	SECTION_HEADER_SIZE 40
#define RELOCATION_SIZE 6
#define COFF_SYMBOL_SIZE 18

struct COFF_SECTION_HEADER
{
	char		sectionName[8];
	long		sectionPhysicalAddress;
	long		sectionVirtAddress;
	long		sectionSize;
	long		sectionContentPtr;
	long		sectionRelocationPtr;
	long		sectionLineNumberPtr; // obsolete, set to 0	
	ushort		sectionRelocationCount;
	ushort		sectionNumberOfLineNumberEntries; // again, obsolete, set to zero	
	long		sectionFlags;
	
	COFF_SECTION_HEADER(const char* name = "", long physicalAddress = 0, long virtAddress = 0, long size = 0, long contentPtr = 0, long relocationPtr = 0, long lineNumberPtr = 0, ushort relocationCount = 0, ushort numberOfLineNumberEntries = 0, long flags = 0)
	{

		strncpy_s(sectionName, name, sizeof(sectionName) - 1);
		sectionName[sizeof(sectionName) - 1] = '\0';

		sectionPhysicalAddress = physicalAddress;
		sectionVirtAddress = virtAddress;
		sectionSize = size;
		sectionContentPtr = contentPtr;
		sectionRelocationPtr = relocationPtr;
		sectionLineNumberPtr = lineNumberPtr;
		sectionRelocationCount = relocationCount;
		sectionNumberOfLineNumberEntries = numberOfLineNumberEntries;
		sectionFlags = flags;
	}
};


void CreateOutputFile(const std::string fileName, const std::map<std::string, std::vector<byte>>& sections, const std::map<std::string, CoffSymbol>& symbols, const std::vector<CoffRelocation>& relocs, std::vector<std::string> strings)
{
	std::vector<byte> output;
	std::vector<byte> header;
	std::vector<byte> sectionContents;
	std::vector<COFF_SECTION_HEADER> sectionHeaders;
	std::ofstream outfile(fileName, std::ios::out | std::ios::binary);

#pragma region creating the file header

	std::vector<byte> a = Helper::convertToBytes((ushort)332, 2);
	outfile.write(reinterpret_cast<const char*>(a.data()), 2);
	//header.insert(header.end(), a.begin(), a.end());

	std::vector<byte> sectionNum = Helper::convertToBytes((ushort)sections.size(), 2);
	outfile.write(reinterpret_cast<const char*>(sectionNum.data()), 2);
	
	//header.insert(header.end(), sectionNum.begin(), sectionNum.end());

	for (byte bite : sectionNum)
	{
		std::cout << bite << std::endl;
	}
	std::cout << std::endl;

	std::vector<byte> timestamp = Helper::convertToBytes(0, 4);
	outfile.write(reinterpret_cast<const char*>(timestamp.data()), 4);
	
	//header.insert(header.end(), timestamp.begin(), timestamp.end());

	int totalBytesLength = 0, textSectionIndex = 0, i = 0;
	for(const std::pair<std::string, std::vector<byte>> section : sections)
	{
		textSectionIndex = (section.first == ".text" ? i : textSectionIndex);

		// creation and initializing of header
		const char* sectName = section.first.c_str();
		long virtAddr = 0, pAddr = 0;
		long sectSize = section.second.size();
		long sectContentOffset = sections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength;
		long relocationPtr = 0; // temp, after loop end change text's value to the addr of the reloc table
		long lineNumberPtr = 0;
		ushort relocNumber = 0, lineNumberNum = 0;
		long flags = 0;

		COFF_SECTION_HEADER hdr = {sectName, pAddr, virtAddr, sectSize, sectContentOffset, relocationPtr, lineNumberPtr, relocNumber, lineNumberNum, flags};
		sectionHeaders.push_back(hdr);
		
		// joining all section data
		totalBytesLength += section.second.size();
		sectionContents.insert(sectionContents.end(), section.second.begin(), section.second.end());
	
		i++;
	}

	// update text section data
	sectionHeaders[textSectionIndex].sectionRelocationPtr = sections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength;
	sectionHeaders[textSectionIndex].sectionRelocationCount = relocs.size();


	int symbolTableStart = sections.size() * SECTION_HEADER_SIZE + COFF_HEADER_SIZE + totalBytesLength + relocs.size() * RELOCATION_SIZE;

	std::vector<byte> symbolTableLocation = Helper::convertToBytes(symbolTableStart, 4);
	outfile.write(reinterpret_cast<const char*>(symbolTableLocation.data()), 4);
	
	//header.insert(header.end(), symbolTableLocation.begin(), symbolTableLocation.end());

	std::vector<byte> symbolNum = Helper::convertToBytes((ushort)symbols.size(), 2);
	outfile.write(reinterpret_cast<const char*>(symbolNum.data()), 2);
	
	//header.insert(header.end(), symbolNum.begin(), symbolNum.end());

	std::vector<byte> optHeaderSize = Helper::convertToBytes(0, 4);
	outfile.write(reinterpret_cast<const char*>(optHeaderSize.data()), 4);
	
	//header.insert(header.end(), optHeaderSize.begin(), optHeaderSize.end());

	std::vector<byte> flags = Helper::convertToBytes(0x0401, 2);
	outfile.write(reinterpret_cast<const char*>(flags.data()), 2);

	//header.insert(header.end(), flags.begin(), flags.end());



	//output.insert(output.end(), header.begin(), header.end());


#pragma endregion

#pragma region appending the section headers

	for(int i = 0; i < sectionHeaders.size(); i++)
	{
		// turn the created struct into bytes
		char* headerPtr = (char*)(&sectionHeaders[i]);
		std::vector<byte> bytes(headerPtr, headerPtr + SECTION_HEADER_SIZE);
	
		output.insert(output.end(), bytes.begin(), bytes.end());
	}

#pragma endregion

#pragma region appending the section data

	output.insert(output.end(), sectionContents.begin(), sectionContents.end());

#pragma endregion

#pragma region appending relocations

	for(CoffRelocation reloc : relocs)
	{
		char* RelocationPtr = (char*)(&reloc);
		std::vector<byte> bytes(RelocationPtr, RelocationPtr + RELOCATION_SIZE);

		output.insert(output.end(), bytes.begin(), bytes.end());
	}
	
#pragma endregion

#pragma region appending symbols

	for (std::pair<std::string, CoffSymbol> sym : symbols)
	{
		char* symPtr = (char*)(&sym.second);
		std::vector<byte> bytes(symPtr, symPtr + COFF_SYMBOL_SIZE);

		output.insert(output.end(), bytes.begin(), bytes.end());
	}

#pragma endregion

#pragma region write everything to the file

	for (byte bit : output)
	{
		std::cout << std::hex << std::setfill('0') << std::setw(2) << (bit.to_ulong());
	}
	std::cout << std::dec << std::setfill(' ') << std::setw(0) << std::endl;


	std::cout << std::endl;

	for (size_t i = 0; i < output.size(); ++i) {
		outfile.write(reinterpret_cast<const char*>(&output[i]), 1);
	}

	//outfile.write(reinterpret_cast<const char*>(output.data()), output.size());
	//outfile.close();

#pragma endregion
}