#pragma once

#include <functional>
#include <map>

#include "Tokens.hpp"

class SemanticAnalyzer
{
	private:
		static std::map<TokenType, std::function<void (size_t&)>> heatmap;
		static std::deque<std::string> variables;

	public:
		static void analyze();

	private:
		static void checkVariableDefinitions(size_t& i);
		static void checkFunctionDefinitions(size_t& i);
		static void checkAssignments(size_t& i);
};
