#pragma once

#include "Globals.hpp"
#include "helper.h"

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

class HexGenerator
{
	public:
		static void generateHex(std::map<std::string, AsmSection>& sections, std::map<std::string, CoffSymbol>& symbols);
};

