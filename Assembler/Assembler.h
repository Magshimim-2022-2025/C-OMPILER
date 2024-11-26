#pragma once

#include "Globals.hpp"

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
		/// This function initiates the assembler.
		/// </summary>
		static void getOpcodes(void);

		/// <summary>
		/// This function parse the arguments which were passed to the main function.
		/// </summary>
		/// <param name="arg">:	The current argument</param>
		static void parseArgument(std::string arg);
};