#pragma once

#include "AsmFile.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>

#include <fstream>
#include <sstream>

class Assembler
{
	public:
		/// <summary>
		/// This function parses the arguments which were passed to the main function.
		/// </summary>
		/// <param name="arg">:	The current argument</param>
		static void parseArgument(std::string arg);
};