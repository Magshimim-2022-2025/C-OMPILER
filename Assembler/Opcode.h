#pragma once
#include "helper.h"
#include "Globals.hpp"

static std::map<std::string, Register> registers;

enum OperandType
{
	UNKNOWN = 0, IMMEDIATE1632, IMMEDIATE16, IMMEDIATE8, REGISTER1632, REGISTER1632M, REGISTER16, REGISTER16M, REGISTER8, REGISTER8M, ADDRESS, IDENTIFIER
};

class Operand
{
public:

	Operand(std::string content)
	{
		_content = content;
		_type = UNKNOWN;

		ParseOperandType();
	}

private:

	void ParseOperandType();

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
