#include "Opcode.h"

void Operand::getOperandTypeTable(void)
{
	if (this->_content == "imm16/32")
		this->_type = OperandType::IMMEDIATE1632;

	else if (this->_content == "imm16")
		this->_type = OperandType::IMMEDIATE16;

	else if (this->_content == "imm8")
		this->_type = OperandType::IMMEDIATE8;

	else if (this->_content == "r16/32")
		this->_type = OperandType::REGISTER1632;

	else if (this->_content == "r/m16/32")
		this->_type = OperandType::REGISTER1632M;

	else if (this->_content == "r16")
		this->_type = OperandType::REGISTER16;

	else if (this->_content == "r/m16")
		this->_type = OperandType::REGISTER16M;

	else if (this->_content == "r8")
		this->_type = OperandType::REGISTER8;

	else if (this->_content == "r/m8")
		this->_type = OperandType::REGISTER8M;

	else
		this->_type = OperandType::UNKNOWN;
}

void Operand::ParseOperandType()
{
	std::string word = "";
	// Registers handler
	size_t pos = _content.find('%');

	if (pos != std::string::npos)
	{
		std::string registerName = "";

		if (pos + 3 < _content.size())
			registerName = _content.substr(pos + 1, 3);

		else if (pos + 2 < _content.size())
			registerName = _content.substr(pos + 1, 2);

		registerName = toUpper(registerName);

		if (registers.find(registerName) != registers.end())
		{
			if (registers.at(registerName).size == 32)
				this->_type = REGISTER1632;

			else if (registers[registerName].size == 16)
				this->_type = REGISTER16;

			else
				this->_type = REGISTER8;
		}

		// Addresses with Registers handler
		if (_content.find('(') != std::string::npos)
			this->_type = (OperandType)((int)this->_type + 1);
	}

	// Immidiates values handler
	else if (!_content.empty() && std::all_of(_content.begin() + (_content.starts_with('$') ? 1 : 0), _content.end(), ::isdigit))
	{
		int num = 0;
		word = _content;
		word.erase(word.begin());

		if (word == "")
			num = stoi(_content);
		else
			num = stoi(word);

		if (can4Bytes(num))
			this->_type = IMMEDIATE1632;

		else if (can2Bytes(num))
			this->_type = IMMEDIATE16;

		else if (can1Byte(num))
			this->_type = IMMEDIATE8;
	}

	else
		this->_type = IDENTIFIER;
}