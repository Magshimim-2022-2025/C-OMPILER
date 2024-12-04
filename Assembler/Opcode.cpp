#include "Opcode.h"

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

		if (Globals::registers.find(registerName) != Globals::registers.end())
		{
			if (Globals::registers.at(registerName).size == 32)
				this->_type = "r32";

			else if (Globals::registers.at(registerName).size == 16)
				this->_type = "r16";

			else
				this->_type = "r8";
		}

		// Addresses with Registers handler
		if (this->_content.find('(') != std::string::npos)
			this->_type[0] = 'm';
	}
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
		if (toUpper(this->_content.substr(1)).find(pair.first) != std::string::npos)
		{
			hasRegister = true;
			break;
		}
	}

	if (this->_content.starts_with('$'))
		this->_content.erase(0, 1);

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