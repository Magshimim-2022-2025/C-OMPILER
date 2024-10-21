#pragma once

#include "Tokens.hpp"

#include <map>
#include <utility>

class Parser
{
	public:
		static std::map<std::string, std::pair<enum Types, bool>> variables;

		static TokenTreeNode* Parse(std::vector<Token> tokens);
};

