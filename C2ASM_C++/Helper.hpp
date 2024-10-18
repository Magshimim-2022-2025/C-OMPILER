#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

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
	static void vectorPrint(const std::vector<T> vec)
	{
		std::cout << "\033[0m[";

		for (size_t i = 0; i < vec.size() - 1; i++)
			std::cout << vec[i] << ", ";

		std::cout << vec[vec.size() - 1] << "]\033[0m" << std::endl;
	}

	/*
		This function returns whether an object exists in a vector.
		@param vec - The vector to search.
		@param val - The searched value.
		@return true / false.
	*/
	template <typename T>
	static bool vectorFind(const std::vector<T> vec, T val)
	{
		return std::find(vec.begin(), vec.end(), val) != vec.end();
	}
}
