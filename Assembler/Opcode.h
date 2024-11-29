#pragma once
#include "helper.h"
#include "Globals.hpp"

static std::map<std::string, Register> registers;
static std::map<std::string, Register> registers1Byte;
static std::map<std::string, Register> registers2Bytes;
static std::map<std::string, Register> registers4Bytes;

enum OperandType
{
	UNKNOWN = 0, IMMEDIATE1632, IMMEDIATE16, IMMEDIATE8, REGISTER1632, REGISTER1632M, REGISTER16, REGISTER16M, REGISTER8, REGISTER8M, ADDRESS8, ADDRESS16, ADDRESS32, IDENTIFIER
};

class Operand
{
	public:
		Operand(std::string content, bool inTable = false) : _content(content), _type(OperandType::UNKNOWN)
		{
			if (inTable)
				this->getOperandTypeTable();

			else
				ParseOperandType();
		}

	private:
		std::string _content;
		OperandType _type;

		void getOperandTypeTable(void);

		void registersHandler(void);
		void imidiatesHandler(std::string word);
		int getAddressType(void);
		void ParseOperandType(void);
};

struct Opcode
{
	byte opcode;
	std::vector<Operand> operands;

	Opcode() : opcode(), operands() {}
	Opcode(byte opcode, std::vector<Operand> operands) : opcode(opcode), operands(operands) {}
};
