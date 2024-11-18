#include "context.h"

std::list<std::string> context::filenames;
std::map<std::string, bool> context::params;
std::map<std::string, asmFile*> context::fileContents;
std::map<std::string, Opcode> context::opcodes;

void initAssembler()
{
	std::cout << "welcome to aSSembler!" << std::endl;

	std::ifstream file("opcodes.txt", std::ios::in | std::ios::binary);
	std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	std::string line;
	std::istringstream is(content);
	while (std::getline(is, line))
	{
		std::istringstream iss(line);
		std::string opcode, command, operandCount;
		
		getline(iss, command, ':');
		getline(iss, opcode, ':');
		getline(iss, operandCount);

		// if the command doesnt exist alr, add it
		if(context::opcodes.find(command) == context::opcodes.end())
		{
			Opcode n_opcode((byte)stoi(opcode, nullptr, 16), stoi(operandCount));
			context::opcodes[command] = n_opcode;

			if (DEBUG)
				std::cout << "for the command " << command << " the matching opcode is " << opcode << " and it takes " << operandCount << std::endl;
		}
	}
}

void parseArgument(std::string arg)
{
	if (arg == "-v")
		context::params["verbose"] = true;
	if (arg == "-G")
		context::params["auto_fail"] = true;
	if (arg == "-h")
		std::cout << "no help, try harder." << std::endl;
}