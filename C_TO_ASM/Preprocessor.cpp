#include "Preprocessor.h"

#include <deque>
#include <fstream>
#include <regex>
#include <string>

#include <iostream>
#include <vector>
#include <sstream>

static std::map<std::string, std::string> macros;

#define in :

std::deque<std::string> Preprocessor::preparse(std::deque<std::string> lines)
{
	std::deque<std::string> included;
	std::string line;
	

	for(size_t i = 0; i < lines.size(); ++i)
	{
		bool isCommentLine = false;

		std::deque<std::string> words = Helper::wordsInString(lines[i]);

		if (!words.empty() && words[0].starts_with("//"))
		{
			lines[i] = "";
			isCommentLine = true;
		}

		std::regex ArrayPattern("^\\[\\d\\]$");

		int j = 0;
		bool changed = false;
		for (auto word : words)
		{
			std::smatch matches;
			if (std::regex_match(word, matches, ArrayPattern))
			{
				changed = true;
				words[j - 1] = "*(" + words[j - 1];
				words[j] = "+";
				words[j] += word[1];
				words[j] += ") ";
			}
			j++;
		}
		if (changed && !isCommentLine)
		{
			std::ostringstream oss;


			for (size_t i = 0; i < words.size(); ++i)
			{
				if (i != 0) oss << " ";
				oss << words[i];
			}

			lines[i] = oss.str();
		}

		for (const auto& [macroName, macroVal] in macros)
			lines[i] = replaceMacro(lines[i], macroName, macroVal);

		if(!words.empty() && words[0] == "#define")
		{
			words.pop_front();
			std::string name = words[0];
			words.pop_front();

			macros[name] = Helper::wordsToString(words);

			lines[i] = "";
		}

		else if(lines[i].find("#include") != std::string::npos)
		{
			std::string filename = lines[i].substr(lines[i].find('<') + 1, lines[i].find('>') - lines[i].find('<') - 1);

			if(filename.empty())
				filename = lines[i].substr(lines[i].find('"') + 1, lines[i].find('>') - lines[i].find('"') - 1);

			std::ifstream file(filename);
			//if(!file.is_open())
				//throw std::runtime_error("COULD NOT FIND FILE IN: " + filename);

			while(std::getline(file, line))
				included.push_back(line);

			file.close();

			lines.erase(lines.begin() + static_cast<long long>(i));
			lines.insert(lines.begin() + static_cast<long long>(i), included.begin(), included.end());

			included.clear();

			i += included.size() - 1;
		}
	}

	return lines;
}

bool Preprocessor::canBeMacro(const std::string& str, size_t pos)
{
	const std::regex macroPattern("^[A-Za-z_][A-Za-z0-9_]*$");
	return std::regex_match(str, macroPattern);
}

std::string Preprocessor::replaceMacro(const std::string& str, const std::string& name, const std::string& value) { return std::regex_replace(str, std::regex("\\b" + name + "\\b"), value); }