#pragma once

#include "Tokens.hpp"

#include <map>
#include <tuple>

class Parser
{
	public:
		static std::map<std::string, std::tuple<std::string, int>> symbols;

		static TokenTreeNode* Parse(std::vector<Token> tokens);
};

