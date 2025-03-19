#pragma once

#include "HexGenerator.h"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

class AsmFile
{
	private:
		std::string content;


	public:
		std::map<std::string, AsmSection> sections;
		std::map<std::string, CoffSymbol> symbols;
		std::map<std::string, int> labels;

		AsmFile(std::string content)
		{
			this->content = content;

			if (Globals::DEBUG)
				std::cout << "the content of the file that was passed was " << this->content;

			SectionLoader::loadSections(content, this->sections, this->symbols);
			HexGenerator::generateHex(this->sections, this->symbols, this->labels, true);

			this->sections.clear();

			SectionLoader::loadSections(content, this->sections, this->symbols);
			HexGenerator::generateHex(this->sections, this->symbols, this->labels);

		}
};