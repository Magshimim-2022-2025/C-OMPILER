#include "Preprocessor.h"

#include <iostream>
#include <vector>
#include <fstream>
#include <regex>
#include <sstream>

std::string Preprocessor::preparse(std::vector<std::string> lines)
{
	std::vector<std::string> included;
	std::string line;

	for (size_t i = 0; i < lines.size(); ++i)
	{
		if (lines[i].find("#define") != std::string::npos)
		{
			auto pos = lines[i].find(' ');
			std::string key = lines[i].substr(pos + 1, lines[i].find(' ', pos + 1) - pos - 1);
			std::string value = lines[i].substr(lines[i].find_last_of(' ') + 1);

			for (auto& l : lines)
				l = std::regex_replace(l, std::regex(key), value);

			lines.erase(lines.begin() + i--);
		}

		else if (lines[i].find("#include") != std::string::npos)
		{
			std::string filename = lines[i].substr(lines[i].find('<') + 1, lines[i].find('>') - lines[i].find('<') - 1);

			if (filename.empty())
				filename = lines[i].substr(lines[i].find('"') + 1, lines[i].find('>') - lines[i].find('"') - 1);

			std::ifstream file(filename);
			if (!file.is_open())
				throw std::runtime_error("COULD NOT FIND FILE IN: " + filename);

			while (std::getline(file, line))
				included.push_back(std::move(line));

			file.close();

			lines.erase(lines.begin() + i);
			lines.insert(lines.begin() + i, included.begin(), included.end());

			included.clear();

			i += included.size() - 1;
		}
	}

	std::string result;
	for (const auto& line : lines)
		if (!line.empty())
			result += line + "\n";

	return result;
}