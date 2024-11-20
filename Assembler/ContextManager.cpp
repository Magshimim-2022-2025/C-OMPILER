#include "context.h"

std::list<std::string> context::filenames;
std::map<std::string, bool> context::params;
std::map<std::string, asmFile*> context::fileContents;
std::map<std::string, std::vector<Opcode>> context::opcodes;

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
		std::string opcode, command, op1 = "", op2 = "", op3 = "", opcount = "";
		
		getline(iss, command, ':');
		getline(iss, opcount, ':');
		getline(iss, opcode, ':');
		getline(iss, op1, ':');
		getline(iss, op2, ':');
		getline(iss, op3);

		// if the command doesnt exist alr, add it
		if(context::opcodes.find(command) == context::opcodes.end())
			context::opcodes[command] = { };

		Opcode n_opcode((byte)stoi(opcode, nullptr, 16), stoi(opcount), op1, op2, op3);
		context::opcodes[command].push_back(n_opcode);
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