#include "Preprocessor.h"

#include <iostream>
#include <vector>
#include <fstream>
#include <regex>

std::string Preprocessor::preparse(const std::string& path)
{
	std::ifstream file(path);
	std::cout << path << std::endl;
	if (!file.is_open())
		throw std::runtime_error("Couldn't find file in " + path);

	std::vector<std::string> lines, included;
	std::string line;

	while (std::getline(file, line))
		lines.push_back(line);

	file.close();

	std::cout << "\033[36mThe source file:\033[0m" << std::endl;

	for (auto& line : lines)
		std::cout << line << std::endl;

	for (size_t i = 0; i < lines.size(); ++i)
	{
		if (lines[i].find("#define") == 0)
		{
			auto pos = lines[i].find(' ');
			std::string key = lines[i].substr(pos + 1, lines[i].find(' ', pos + 1) - pos - 1);
			std::string value = lines[i].substr(lines[i].find_last_of(' ') + 1);

			for (auto& l : lines)
				l = std::regex_replace(l, std::regex(key), value);

			lines.erase(lines.begin() + i--);
		}

		else if (lines[i].find("#include") == 0)
		{
			std::string filename = lines[i].substr(lines[i].find('<') + 1, lines[i].find('>') - lines[i].find('<') - 1);

			std::ifstream incFile(filename);
			if (!incFile.is_open())
				throw std::runtime_error("COULD NOT FIND FILE IN: " + filename);

			while (std::getline(incFile, line))
				included.push_back(std::move(line));

			incFile.close();

			lines.erase(lines.begin() + i);
			lines.insert(lines.begin() + i, included.begin(), included.end());

			included.clear();

			i += included.size() - 1;
		}
	}

	std::string result;
	for (const auto& line : lines)
		result += line + "\n";

	return result;
}