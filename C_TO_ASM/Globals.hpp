#pragma once

#include "Tokens.hpp"

#include <iostream>
#include <string>
#include <deque>
#include <map>
#include <unordered_map>

class Globals
{
	public:
		static std::deque<Token> tokens;
		static std::deque<std::string> errors;
};
