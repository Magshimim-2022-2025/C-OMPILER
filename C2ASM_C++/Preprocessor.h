#pragma once

#include <string>
#include <vector>

// A class which represents the Preprocessing stage in compilation process.
class Preprocessor
{
	public:
		/*
			This function preprocess the file.
			@param path - The file's path.
			@return The preprocessed file's content.
		*/
		static std::vector<std::string> preparse(std::vector<std::string> lines);
};

