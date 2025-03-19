#pragma once

#include <functional>
#include <map>

#include "Tokens.hpp"
#include "Globals.hpp"

class SemanticAnalyzer
{
	private:
		static std::map<TokenType, std::function<ErrorInfo(size_t&)>> heatmap;
		static std::deque<std::string> preVariables;
		static bool inSignature;

	public:
		static void analyze(long long from = 0, long long to = -1);

	private:
		static ErrorInfo checkVariableDefinitions(const size_t& i);
		static ErrorInfo checkFunctionDefinitions(size_t& i);
		static ErrorInfo checkAssignments(const size_t& i);
		static ErrorInfo checkFunctionCalls(const size_t& i);
};
