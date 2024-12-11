#include "Assembler.h"

static std::map<std::string, AsmFile*> fileContents;
static std::vector<std::string> filenames;
static std::map<std::string, bool> params;

std::map<std::string, Register> Globals::registers;
std::map<std::string, Register> Globals::registers1Byte;
std::map<std::string, Register> Globals::registers2Bytes;
std::map<std::string, Register> Globals::registers4Bytes;
bool Globals::DEBUG = false;

std::map<std::string, int> Globals::register_id_map = {
	{"AL", 0}, {"AX", 0}, {"EAX", 0}, {"MM0", 0}, {"XMM0", 0}, {"YMM0", 0}, {"ZMM0", 0}, {"ES", 0}, {"CR0", 0}, {"DR0", 0},
	{"CL", 1}, {"CX", 1}, {"ECX", 1}, {"MM1", 1}, {"XMM1", 1}, {"YMM1", 1}, {"ZMM1", 1}, {"CS", 1}, {"CR1", 1}, {"DR1", 1},
	{"DL", 2}, {"DX", 2}, {"EDX", 2}, {"MM2", 2}, {"XMM2", 2}, {"YMM2", 2}, {"ZMM2", 2}, {"SS", 2}, {"CR2", 2}, {"DR2", 2},
	{"BL", 3}, {"BX", 3}, {"EBX", 3}, {"MM3", 3}, {"XMM3", 3}, {"YMM3", 3}, {"ZMM3", 3}, {"DS", 3}, {"CR3", 3}, {"DR3", 3},
	{"AH", 4}, {"SP", 4}, {"ESP", 4}, {"MM4", 4}, {"XMM4", 4}, {"YMM4", 4}, {"ZMM4", 4}, {"FS", 4}, {"CR4", 4}, {"DR4", 4},
	{"CH", 5}, {"BP", 5}, {"EBP", 5}, {"MM5", 5}, {"XMM5", 5}, {"YMM5", 5}, {"ZMM5", 5}, {"GS", 5}, {"CR5", 5}, {"DR5", 5},
	{"DH", 6}, {"SI", 6}, {"ESI", 6}, {"MM6", 6}, {"XMM6", 6}, {"YMM6", 6}, {"ZMM6", 6}, {"res.", 6}, {"CR6", 6}, {"DR6", 6},
	{"BH", 7}, {"DI", 7}, {"EDI", 7}, {"MM7", 7}, {"XMM7", 7}, {"YMM7", 7}, {"ZMM7", 7}, {"res.", 7}, {"CR7", 7}, {"DR7", 7}
};

std::map<std::string, std::pair<int, int>> Globals::registers_rm = {
	{"EAX", {0, 0}}, {"ECX", {0, 1}}, {"EDX", {0, 2}}, {"EBX", {0, 3}},
	{"SIB", {0, 4}}, {"disp32", {0, 5}}, {"ESI", {0, 6}}, {"EDI", {0, 7}},
	{"AX", {0, 0}},  {"BX", {0, 3}},  {"CX", {0, 1}},  {"DX", {0, 2}},
	{"SI", {0, 6}},  {"DI", {0, 7}},  {"BP", {0, 5}}
};

std::map<std::string, std::pair<int, int>> Globals::registers_rm_disp8 = {
	{"EAX", {1, 0}}, {"ECX", {1, 1}}, {"EDX", {1, 2}}, {"EBX", {1, 3}},
	{"SIB", {1, 4}}, {"EBP", {1, 5}}, {"ESI", {1, 6}}, {"EDI", {1, 7}},
	{"AX", {1, 0}},  {"BX", {1, 3}},  {"CX", {1, 1}},  {"DX", {1, 2}},
	{"SI", {1, 6}},  {"DI", {1, 7}},  {"BP", {1, 5}}
};

std::map<std::string, std::pair<int, int>> Globals::registers_rm_disp32 = {
	{"EAX", {2, 0}}, {"ECX", {2, 1}}, {"EDX", {2, 2}}, {"EBX", {2, 3}},
	{"SIB", {2, 4}}, {"EBP", {2, 5}}, {"ESI", {2, 6}}, {"EDI", {2, 7}},
	{"AX", {2, 0}},  {"BX", {2, 3}},  {"CX", {2, 1}},  {"DX", {2, 2}},
	{"SI", {2, 6}},  {"DI", {2, 7}},  {"BP", {2, 5}}
};

std::vector<CoffRelocation> Globals::relocs;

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
