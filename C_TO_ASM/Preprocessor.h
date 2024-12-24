#pragma once

#include "Globals.hpp"

// A class which represents the Preprocessing stage in compilation process.
class Preprocessor
{
	public:
		/*
			This function preprocess the file.
			@param path - The file's path.
			@return The preprocessed file's content.
		*/
		static std::deque<std::string> preparse(std::deque<std::string> lines);
};

