#include "Assembler.h"

static std::map<std::string, AsmFile*> fileContents;

void Assembler::getOpcodes()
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
		if (opcodes.find(command) == opcodes.end())
			opcodes[command] = { };

		Opcode n_opcode((byte)stoi(opcode, nullptr, 16), stoi(opcount), op1, op2, op3);
		opcodes[command].push_back(n_opcode);
	}
}

void Assembler::parseArgument(std::string arg)
{
	if (arg == "-v")
		params["verbose"] = true;
	if (arg == "-G")
		params["auto_fail"] = true;
	if (arg == "-h")
		std::cout << "no help, try harder." << std::endl;
}

int main(int argc, char** argv)
{
	// to do: 
	// parse launch params
	// open asm files
	//  parse them
		
	// arg parsing

	Assembler::getOpcodes();

	//	Starting from the second argument because the first argument is the full or partitial part of the program's path.
	for(int i = 1; i < argc; i++)
	{
		if (argv[i][0] != '-')
			filenames.push_back(argv[i]);

		else
			Assembler::parseArgument(argv[i]);
	}

	DEBUG = params["verbose"] == true;

	if (argc == 1)
		filenames.push_back("testFiles/test1.s");

	//	Parsing each file which where received as argument
	for(std::string str : filenames)
	{
		std::cout << "parsing " << str << std::endl;

		std::ifstream file(str, std::ios::in | std::ios::binary);
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

		fileContents[str] = new AsmFile(content);
	}
}
