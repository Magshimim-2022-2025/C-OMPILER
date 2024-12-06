#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <bitset>
#include <fstream>
#include <unordered_map>

typedef unsigned int uint;
typedef unsigned short ushort;
typedef std::bitset<8> byte;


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

struct Register
{
	uint size;
	std::string name;
	std::bitset<3> binary;

	Register() : name(""), size(0), binary(0b000) {}
	Register(std::string name, uint size, std::bitset<3> binary) : name(name), size(size), binary(binary) {}

};

class Globals
{
	public:
		static std::unordered_map<std::string, Register> registers;
		static std::unordered_map<std::string, Register> registers1Byte;
		static std::unordered_map<std::string, Register> registers2Bytes;
		static std::unordered_map<std::string, Register> registers4Bytes;

		static std::map<std::string, int> register_id_map;

		static std::map<std::string, std::pair<int, int>> registers_rm;
		static std::map<std::string, std::pair<int, int>> registers_rm_disp8;
		static std::map<std::string, std::pair<int, int>> registers_rm_disp32;

		static bool DEBUG;
};

