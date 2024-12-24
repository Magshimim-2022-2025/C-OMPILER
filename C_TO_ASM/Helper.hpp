#pragma once

#include <iostream>
#include <string>
#include <deque>
#include <algorithm>
#include <fstream>
#include <sstream>

// A namespace to organize all usefull functions.
namespace Helper
{
	/*
		This function removes spaces, tabs, new lines... from a string.
		@param str - The string to edit.
		@return The spaceless string.
	*/
	static std::string stringTrim(const std::string& str)
	{
		size_t first = str.find_first_not_of(" \t\n\r\f\v");
		size_t last = str.find_last_not_of(" \t\n\r\f\v");
		return (first == std::string::npos) ? "" : str.substr(first, last - first + 1);
	}

	/*
		This function returns if a string contains a character.
		@param str - The string.
		@param ch - The character.
		@return true / false.
	*/
	static bool stringContains(const std::string& str, const char ch) { return str.find(ch) != std::string::npos; }

	/*
		This function prints a generic vector.
		@param vec - The generic vector to print.
	*/
	template <typename T>
	static void vectorPrint(const std::deque<T> vec, bool newLine = false, std::string colour = "\033[0m")
	{
		if (vec.empty())
		{
			std::cout << "[ Empty ]" << std::endl;
			return;
		}

		std::cout << colour << "[" << std::endl;

		for (size_t i = 0; i < vec.size() - 1; i++)
		{
			

			if (newLine)
				std::cout << "\t" << vec[i] << std::endl;

			else
				std::cout << vec[i] << ", ";
		}
			

		if (newLine)
			std::cout << "\t";

		std::cout << vec[vec.size() - 1] << std::endl;
		std::cout << "]\033[0m" << std::endl;
	}

	/*
		This function returns whether an object exists in a vector.
		@param vec - The vector to search.
		@param val - The searched value.
		@return true / false.
	*/
	template <typename T>
	static bool vectorFind(const std::deque<T> vec, T val)
	{
		return std::find(vec.begin(), vec.end(), val) != vec.end();
	}

	static std::string fileReader(const std::string& path)
	{
		std::ifstream file(path);

		if (!file.is_open())
			throw std::runtime_error("Couldn't find file in " + path);

		
		std::string lines = "", line = "";

		while (std::getline(file, line))
			lines += line + '\n';

		file.close();

		return lines;
	}

	static std::deque<std::string> fileReaderLines(const std::string& path)
	{
		std::ifstream file(path);

		if (!file.is_open())
			throw std::runtime_error("Couldn't find file in " + path);

		std::deque<std::string> lines;
		std::string line = "";

		while (std::getline(file, line))
			lines.push_back(line);

		file.close();

		return lines;
	}

	static std::deque<std::string> wordsInString(std::string str)
	{
		std::stringstream ss(str);
		std::deque<std::string> words;
		std::string word;

		while (ss >> word)
			words.push_back(word);

		return words;
	}

	static std::string wordsToString(const std::deque<std::string>& words)
	{
		std::string str = "";

		for (const std::string& word : words)
			str += word + " ";

		return str;
	}
}
