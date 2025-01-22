#pragma once

#include "Globals.hpp"

// A class which represents the Preprocessing stage in compilation process.
class Preprocessor
{
	public:
		static std::deque<std::string> preparse(std::deque<std::string> lines);

	private:
		static bool canBeMacro(const std::string& str, size_t pos);
		static std::string replaceMacro(std::string str, const std::string &name, const std::string &value);
};

