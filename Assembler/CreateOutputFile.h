#include "SectionLoader.h"

#define COFF_HEADER_SIZE 20
#define	SECTION_HEADER_SIZE 40
#define RELOCATION_SIZE 10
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

void CreateOutputFile(const std::string fileName, const std::map<std::string, std::vector<byte>>& sections, const std::map<std::string, CoffSymbol>& symbols, const std::vector<CoffRelocation>& relocs, std::vector<std::string> strings);