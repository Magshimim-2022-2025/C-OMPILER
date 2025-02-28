#pragma once

#include <functional>
#include <map>

#include "Tokens.hpp"
#include "Globals.hpp"

class SemanticAnalyzer
{
	private:
		static std::map<TokenType, std::function<void (size_t&)>> heatmap;
		static std::deque<std::string> preVariables;
		static bool inSignature;

	public:
		static void analyze(long long from = 0, long long to = -1);

	private:
		static void checkVariableDefinitions(size_t& i);
		static void checkFunctionDefinitions(size_t& i);
		static void checkAssignments(size_t& i);
		static void checkFunctionCalls(size_t& i);
};
