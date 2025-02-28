#pragma once

#include <functional>
#include <map>

#include "Tokens.hpp"
#include "Globals.hpp"

class SemanticAnalyzer
{
	private:
		static std::map<TokenType, std::function<void (const size_t)>> heatmap;
		static std::deque<std::string> preVariables;
		static std::map<std::string, bool> preFunctions;

	public:
		static void analyze();

	private:
		static void checkVariableDefinitions(const size_t i);
		static void checkFunctionDefinitions(const size_t i);
		static void checkAssignments(const size_t i);
		static void checkFunctionCalls(const size_t i);
};
