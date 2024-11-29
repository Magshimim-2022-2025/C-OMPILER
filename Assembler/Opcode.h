#pragma once
#include "helper.h"
#include "Globals.hpp"

static std::map<std::string, Register> registers;

enum OperandType
{
	UNKNOWN = 0, IMMEDIATE1632, IMMEDIATE16, IMMEDIATE8, REGISTER1632, REGISTER1632M, REGISTER16, REGISTER16M, REGISTER8, REGISTER8M, IDENTIFIER
};

class Operand
{
	public:

		Operand(std::string content, bool inTable = false)
		{
			_content = content;
			_type = UNKNOWN;

			if (inTable)
				this->getOperandTypeTable();

			else
				ParseOperandType();
		}

	private:
		void getOperandTypeTable(void);
		void ParseOperandType(void);

		std::string _content;
		OperandType _type;
};

struct Opcode
{
	byte opcode;
	std::vector<Operand> operands;

	Opcode() : opcode(), operands() {}
	Opcode(byte opcode, std::vector<Operand> operands) : opcode(opcode), operands(operands) {}
};
