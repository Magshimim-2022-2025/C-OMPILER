#include "Opcode.h"

void Operand::registersHandler(void)
{
	for (const auto& reg : Globals::registers)
		if (this->_content.find(Helper::toLower(reg.first)) != std::string::npos || this->_content.find(Helper::toUpper(reg.first)) != std::string::npos)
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

	if (Helper::can1Byte(num))
		this->_type = "imm8";

	else if (Helper::can2Bytes(num))
		this->_type = "imm16";

	else if (Helper::can4Bytes(num))
		this->_type = "imm32";

	this->_size = std::stoi(this->_type.substr(3)) / 8;
}

int Operand::getAddressType(void)
{
	bool is1Byte = false, is2Bytes = false, is4Bytes = false;

	for (const auto& pair : Globals::registers1Byte)
	{
		std::string registerName = pair.first;
		std::string upper = Helper::toUpper(registerName);
		std::string lower = Helper::toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is1Byte = true;
	}

	for (const auto& pair : Globals::registers2Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = Helper::toUpper(registerName);
		std::string lower = Helper::toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is2Bytes = true;
	}

	for (const auto& pair : Globals::registers4Bytes)
	{
		std::string registerName = pair.first;
		std::string upper = Helper::toUpper(registerName);
		std::string lower = Helper::toLower(registerName);

		if (this->_content.find(upper) != std::string::npos || this->_content.find(lower) != std::string::npos)
			is4Bytes = true;
	}

	std::vector<double> numbers = Helper::numbersInString(this->_content);

	if (is1Byte && is2Bytes || is1Byte && is4Bytes || is2Bytes && is4Bytes)
		throw ("Illegal address usage. Different sizes");

	if (!is1Byte && !is2Bytes && !is4Bytes)
		throw ("No register were found which means no legal address");

	for (const auto& number : numbers)
	{
		if (is4Bytes && !Helper::can4Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (is2Bytes && !Helper::can2Bytes(number))
			throw ("Illegal address usage. Different sizes");

		else if (is1Byte && !Helper::can1Byte(number))
			throw ("Illegal address usage. Different sizes");
	}

	if (is1Byte)
		this->_type = "m8";

	else if (is2Bytes)
		this->_type = "m16";

	else if (is4Bytes)
		this->_type = "m32";

	this->_size = std::stoi(this->_type.substr(1)) / 8;
}

void Operand::ParseOperandType(std::map<std::string, int>& labels, std::map<std::string, CoffSymbol>& symbols)
{
	std::string word = "";

	bool hasRegister = false;

	for (const auto& pair : Globals::registers)
	{
		if (Helper::toUpper(this->_content) == pair.first || Helper::toUpper(this->_content).find(pair.first) != std::string::npos && this->_content.find('[') != std::string::npos)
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

	else if (this->_content.find("OFFSET FLAT:") != std::string::npos)
	{
		this->_type = "imm32";
		this->isSpecial = true;
		std::string label = this->_content.substr(12);

		if (labels.find(label) != labels.end())
			this->_content = std::to_string(labels.at(label));
	}

	else if (symbols.find(this->_content) != symbols.end())
		this->_type = "rel32";

	else if (labels.find(this->_content) != labels.end())
		this->_type = "rel8";

	else
		this->_type = "Unknown";

	if (this->_type != "Unknown")
	{
		std::string str = this->_type;

		while (!str.empty() && !isdigit(str[0]))
			str.erase(str.begin());

		this->_size = std::stoi(str) / 8;
	}

	else
		this->_size = 0;
}