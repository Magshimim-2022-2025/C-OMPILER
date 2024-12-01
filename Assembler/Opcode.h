#pragma once
#include "helper.h"
#include "Globals.hpp"

#include <sstream>

struct TableOperand
{
	std::string _content;
	std::vector<std::string> _types;

	TableOperand(std::vector<std::string> types) : _types(types)
	{
		std::ostringstream oss;
		for (size_t i = 0; i < types.size(); ++i) {
			oss << types[i];
			if (i != types.size() - 1) {
				oss << ", ";
			}
		}

		this->_content = oss.str();
	}
};
class Operand
{
	public:
		Operand(std::string content) : _content(content) { ParseOperandType(); }

		std::string getType(void) const { return this->_type; }
		std::string getContent(void) const { return this->_content; };

	private:
		std::string _content;
		std::string _type;

		void registersHandler(void);
		void immediatesHandler(std::string word);
		int getAddressType(void);
		void ParseOperandType(void);
};

struct TableOpcode
{
	byte opcode;
	std::string gasName;
	std::vector<TableOperand> operands;

	TableOpcode() : opcode(), gasName(""), operands() {}
	TableOpcode(byte opcode, std::string gasName, std::vector<TableOperand> operands) : opcode(opcode), gasName(gasName), operands(operands) {}
};

struct Opcode
{
	byte opcode;
	std::vector<Operand> operands;

	Opcode() : opcode(), operands() {}
	Opcode(byte opcode, std::vector<Operand> operands) : opcode(opcode), operands(operands) {}
};
