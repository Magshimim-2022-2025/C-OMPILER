#include <iostream>
#include <string>
#include <vector>
#include <map>

typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned char byte;

/// <summary>
/// A structure that holds symbol's data for COFF object file.
/// </summary>
struct CoffSymbol
{
	std::string	symName;
	uint	symValue;
	ushort	sectNum;
	ushort	symType;
	byte	symClass;
	byte	numAux;

	CoffSymbol(std::string name = "", uint value = 0, ushort num = 0, ushort type = 0, byte symclass = 0, byte aux = 0) : symName(name), symValue(value), sectNum(num), symType(type), symClass(symclass), numAux(aux) {}
};

/// <summary>
/// A structure that holds relocation's data for COFF object file.
/// </summary>
struct CoffRelocation
{
	uint	virtAddr;
	uint	SymInx;
	ushort 	type;
};

/// <summary>
/// A structure that holds the pure assembly code for COFF object file.
/// </summary>
struct AsmSection
{
	std::string content;

	// map<string, CoffRelocation> relocations;
};

struct Opcode
{
	byte opcode;
	int opcount;
	std::string op1;
	std::string op2;
	std::string op3;
};

static std::vector<std::string> filenames;
static std::map<std::string, bool> params;
static std::map<std::string, std::vector<Opcode>> opcodes;
static bool DEBUG = false;

struct AsmFile
{
	std::string content;
	std::map<std::string, AsmSection> sections;
	std::map<std::string, CoffSymbol> symbols;
	
	AsmFile(std::string content)
	{
		this->content = content;

		if (DEBUG)
			std::cout << "the content of the file that was passed was " << this->content;

		SectionLoader::loadSections(content, this->sections, this->symbols);
		HexGenerator::generateHex(this->sections, this->symbols);
	}
};

