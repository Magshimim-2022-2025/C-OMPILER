#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <bitset>
#include <fstream>

typedef unsigned int uint;
typedef unsigned short ushort;
typedef std::bitset<8> byte;

template <typename T>
static std::vector<byte> convertToBytes2(const T& value, size_t sizeInBytes = 0)
{
	if(sizeInBytes == 1)
	{
		return { value };
	}

	std::vector<byte> bytes(sizeInBytes);
	size_t size = sizeof(T);

	auto min = [](size_t a, size_t b)
	{
		return a < b ? a : b;
	};

	if (sizeInBytes == 0 || size <= sizeInBytes)
	{
		sizeInBytes = min(sizeInBytes, size);
		std::memcpy(bytes.data(), &value, sizeInBytes);
		return bytes;
	}

	std::memset(bytes.data(), 0, sizeInBytes);
	std::memcpy(bytes.data() + sizeInBytes - size, &value, size);

	return bytes;
}

/// <summary>
/// A structure that holds symbol's data for COFF object file.
/// </summary>
struct CoffSymbol
{
	std::string		symName;
	uint			symValue;
	ushort			sectNum;
	ushort			symType;
	byte			symClass;
	byte			numAux;
	bool			isDefined;

	CoffSymbol(std::string name = "", uint value = 0, ushort num = 0, ushort type = 0, byte symclass = 0, byte aux = 0, bool defined=false) : symName(name), symValue(value), sectNum(num), symType(type), symClass(symclass), numAux(aux), isDefined(defined) {}

	std::vector<byte> getAsBytes()
	{
		std::vector<byte> res;
		 
		if(!isDefined)
		{
			// undefined external
			symClass = 2;
			symValue = 0;
			sectNum = 0;
			symType = 0x200;
			numAux = 0;
		}

		// add name
		for(int i = 0; i < 8; i++)
		{
			if (symName.size() > i)
				res.push_back(symName[i]);
			else
				res.push_back(0);
		}
		res[7] = 0;


		std::vector<byte> tmp = convertToBytes2(symValue, 4);
		res.insert(res.end(), tmp.begin(), tmp.end());

		tmp = convertToBytes2(sectNum, 2);
		res.insert(res.end(), tmp.begin(), tmp.end());

		tmp = convertToBytes2(symType, 2);
		res.insert(res.end(), tmp.begin(), tmp.end());

		tmp = convertToBytes2(symClass, 1);
		res.insert(res.end(), tmp.begin(), tmp.end());

		tmp = convertToBytes2(numAux, 1);
		res.insert(res.end(), tmp.begin(), tmp.end());

		return res;

	}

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
		static std::map<std::string, Register> registers;
		static std::map<std::string, Register> registers1Byte;
		static std::map<std::string, Register> registers2Bytes;
		static std::map<std::string, Register> registers4Bytes;

		static std::map<std::string, int> register_id_map;

		static std::map<std::string, std::pair<int, int>> registers_rm;
		static std::map<std::string, std::pair<int, int>> registers_rm_disp8;
		static std::map<std::string, std::pair<int, int>> registers_rm_disp32;

		static std::vector<CoffRelocation> relocs;

		static bool DEBUG;

		static bool findingSyms;
};