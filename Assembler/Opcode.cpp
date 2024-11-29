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

	else if (this->_content == "m8")
		this->_type = OperandType::ADDRESS8;

	else if (this->_content == "m16")
		this->_type = OperandType::ADDRESS16;

	else if (this->_content == "m32")
		this->_type = OperandType::ADDRESS32;

	else
		this->_type = OperandType::UNKNOWN;
}

void Operand::registersHandler(void)
{
	size_t pos = this->_content.find('%');

	if (pos != std::string::npos)
	{
		std::string registerName = "";

		if (pos + 3 < this->_content.size())
			registerName = this->_content.substr(pos + 1, 3);

		else if (pos + 2 < this->_content.size())
			registerName = this->_content.substr(pos + 1, 2);

		registerName = toUpper(registerName);

		if (registers.find(registerName) != registers.end())
		{
			if (registers.at(registerName).size == 32)
				this->_type = OperandType::REGISTER1632;

			else if (registers[registerName].size == 16)
				this->_type = OperandType::REGISTER16;

			else
				this->_type = OperandType::REGISTER8;
		}

		// Addresses with Registers handler
		if (this->_content.find('(') != std::string::npos)
			this->_type = (OperandType)((int)this->_type + 1);
	}
}
void Operand::imidiatesHandler(std::string word)
{
	int num = 0;
	word = this->_content;
	word.erase(word.begin());

	if (word == "")
		num = stoi(this->_content);
	else
		num = stoi(word);

	if (can4Bytes(num))
		this->_type = OperandType::IMMEDIATE1632;

	else if (can2Bytes(num))
		this->_type = OperandType::IMMEDIATE16;

	else if (can1Byte(num))
		this->_type = OperandType::IMMEDIATE8;
}

int Operand::getAddressType(void)
{
	bool flag1 = false, flag2 = false, flag4 = false;

	for (const auto& pair : registers1Byte)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			flag1 = true;
	}

	for (const auto& pair : registers2Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			flag2 = true;
	}

	for (const auto& pair : registers4Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			flag4 = true;
	}

	std::vector<double> numbers = numbersInString(this->_content);

	if (flag1 && flag2 || flag1 && flag4 || flag2 && flag4)
		throw ("Illegal address usage. Different sizes");

	if (!flag1 && !flag2 && !flag4)
		throw ("No register were found which means no legal address");

	for (const auto& number : numbers)
	{
		if (flag4 && !can4Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (flag2 && !can2Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (flag1 && !can1Byte(number))
			throw ("Illegal address usage. Different sizes");
	}

	if (flag4)
		this->_type = OperandType::ADDRESS32;

	else if (flag2)
		this->_type = OperandType::ADDRESS16;

	else if (flag1)
		this->_type = OperandType::ADDRESS8;
}

void Operand::ParseOperandType(void)
{
	std::string word = "";

	bool hasRegister = false;

	for (const auto& pair : registers)
	{
		if (this->_content.find(pair.first) != std::string::npos)
		{
			hasRegister = true;
			break;
		}
	}

	//	Registers handler
	if (hasRegister)
		this->registersHandler();
	

	//	Immidiates values handler
	else if (!this->_content.empty() && std::all_of(this->_content.begin() + (this->_content.starts_with('$') ? 1 : 0), this->_content.end(), ::isdigit))
		this->imidiatesHandler(word);

	//	Addresses handler
	else if (this->_content.find('[') != std::string::npos)
		this->getAddressType();

	else
		this->_type = OperandType::IDENTIFIER;

}