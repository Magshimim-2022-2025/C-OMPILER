#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

namespace Helper
{
	std::string stringTrim(const std::string& str)
	{
		auto start = str.find_first_not_of(" \t\n\r\f\v");
		auto end = str.find_last_not_of(" \t\n\r\f\v");
		return start == std::string::npos ? "" : str.substr(start, end - start + 1);
	}

	template <typename T>
	void vectorPrint(const std::vector<T> vec)
	{
		std::cout << "[";

		for (size_t i = 0; i < vec.size() - 1; i++)
			std::cout << vec[i] << ", ";

		std::cout << vec[i] << "]";
	}

	template <typename T>
	bool vectorFind(const std::vector<T> vec, T val)
	{
		return std::find(vec.begin(), vec.end(), val) != vec.end();
	}
}
