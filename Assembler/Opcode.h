#pragma once
#include "helper.h"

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
		std::string _content;
		std::string _type;
		size_t _size;
		bool isSpecial;
		Operand(std::string content, std::map<std::string, int>& labels, std::map<std::string, CoffSymbol>& symbols) : _content(content) , isSpecial(false) { ParseOperandType(labels, symbols); }

	private:
		void registersHandler(void);
		void immediatesHandler(std::string word);
		int getAddressType(void);
		void ParseOperandType(std::map<std::string, int>& labels, std::map<std::string, CoffSymbol>& symbols);
};

struct TableOpcode
{
	byte opcode;
	std::string name;
	std::string regOpcode;
	std::vector<TableOperand> operands;

	TableOpcode() : opcode(), operands() {}
	TableOpcode(byte opcode, std::string name, std::string regOpcode, std::vector<TableOperand> operands) : opcode(opcode), name(name), regOpcode(regOpcode), operands(operands) {}
};

struct Opcode
{
	byte opcode;
	std::string name;
	std::string regOpcode;
	std::vector<Operand> operands;

	Opcode() : opcode(), operands() {}
	Opcode(byte opcode, std::string name, std::string regOpcode, std::vector<Operand> operands) : opcode(opcode), name(name), regOpcode(regOpcode), operands(operands) {}
};
