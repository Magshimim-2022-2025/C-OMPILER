#include "Assembler.h"

static std::map<std::string, AsmFile*> fileContents;
static std::vector<std::string> filenames;
static std::map<std::string, bool> params;

std::unordered_map<std::string, Register> Globals::registers;
std::unordered_map<std::string, Register> Globals::registers1Byte;
std::unordered_map<std::string, Register> Globals::registers2Bytes;
std::unordered_map<std::string, Register> Globals::registers4Bytes;
bool Globals::DEBUG = false;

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
	HexGenerator::createRegistersTable();
	HexGenerator::getOpcodesHTML();

	//	Starting from the second argument because the first argument is the full or partitial part of the program's path.
	for(int i = 1; i < argc; i++)
	{
		if (argv[i][0] != '-')
			filenames.push_back(argv[i]);

		else
			Assembler::parseArgument(argv[i]);
	}

	Globals::DEBUG = params["verbose"] == true;

	if (argc == 1)
		filenames.push_back("testFiles/test1.s");

	//	Parsing each file which where received as argument
	for(std::string str : filenames)
	{
		std::cout << "parsing " << str << std::endl;

		std::ifstream file(str, std::ios::in | std::ios::binary);
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
		file.close();

		fileContents[str] = new AsmFile(content);
	}
}
