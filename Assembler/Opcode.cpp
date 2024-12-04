#include "Opcode.h"

void Operand::registersHandler(void)
{
	for (const auto& reg : Globals::registers)
		if (this->_content.find(toLower(reg.first)) != std::string::npos || this->_content.find(toUpper(reg.first)) != std::string::npos)
			this->_type = "r" + std::to_string(reg.second.size);

	// Addresses with Registers handler
	if (this->_content.find('[') != std::string::npos)
		this->_type[0] = 'm';
}
void Operand::immediatesHandler(std::string word)
{
	int num = 0;
	word = this->_content;
	word.erase(word.begin());

	if (word == "")
		num = stoi(this->_content);
	else
		num = stoi(word);

	if (can1Byte(num))
		this->_type = "imm8";

	else if (can2Bytes(num))
		this->_type = "imm16";

	else if (can4Bytes(num))
		this->_type = "imm32";
}

int Operand::getAddressType(void)
{
	bool is1Byte = false, is2Bytes = false, is4Bytes = false;

	for (const auto& pair : Globals::registers1Byte)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is1Byte = true;
	}

	for (const auto& pair : Globals::registers2Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is2Bytes = true;
	}

	for (const auto& pair : Globals::registers4Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = toUpper(registerName);
		std::string lower = toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is4Bytes = true;
	}

	std::vector<double> numbers = numbersInString(this->_content);

	if (is1Byte && is2Bytes || is1Byte && is4Bytes || is2Bytes && is4Bytes)
		throw ("Illegal address usage. Different sizes");

	if (!is1Byte && !is2Bytes && !is4Bytes)
		throw ("No register were found which means no legal address");

	for (const auto& number : numbers)
	{
		if (is4Bytes && !can4Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (is2Bytes && !can2Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (is1Byte && !can1Byte(number))
			throw ("Illegal address usage. Different sizes");
	}

	if (is1Byte)
		this->_type = "m8";

	else if (is2Bytes)
		this->_type = "m16";

	else if (is4Bytes)
		this->_type = "m32";
}

void Operand::ParseOperandType(void)
{
	std::string word = "";

	bool hasRegister = false;

	for (const auto& pair : Globals::registers)
	{
		if (toUpper(this->_content).find(pair.first) != std::string::npos)
		{
			hasRegister = true;
			break;
		}
	}

	//	Registers handler
	if (hasRegister)
		this->registersHandler();


	//	Immediates values handler
	else if (!this->_content.empty() && ((this->_content[0] == '-' && this->_content.size() > 1 && std::all_of(this->_content.begin() + 1, this->_content.end(), ::isdigit)) || std::all_of(this->_content.begin(), this->_content.end(), ::isdigit)))
		this->immediatesHandler(word);

	//	Addresses handler
	else if (this->_content.find('[') != std::string::npos)
		this->getAddressType();

	else
		this->_type = "Unknown";
}