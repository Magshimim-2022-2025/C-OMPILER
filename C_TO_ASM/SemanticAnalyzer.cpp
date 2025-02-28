#include "SemanticAnalyzer.h"
#include "Globals.hpp"

std::map<TokenType, std::function<void(const size_t)>> SemanticAnalyzer::heatmap = { { Variable_Definition, [](const size_t i) { checkVariableDefinitions(i); } }, { Function_Definition, [](const size_t i) { checkFunctionDefinitions(i); } }, { Assignment, [](const size_t i) { checkAssignments(i); } }, { Function_Call, [](const size_t i) { checkFunctionCalls(i); } } };
std::deque<std::string> SemanticAnalyzer::preVariables;
std::map<std::string, bool> SemanticAnalyzer::preFunctions;

void SemanticAnalyzer::analyze()
{
	for(size_t i = 0; i < tokens.size(); i++)
		if(heatmap.contains(tokens[i].type))
			heatmap[tokens[i].type](i);
}

void SemanticAnalyzer::checkVariableDefinitions(const size_t i)
{
	if(Helper::vectorFind(preVariables, tokens[i].value))
	{
		errors.emplace_back(tokens[i].line, "Variable Definition Error", "Variable \"" + tokens[i].value.substr(tokens[i].value.find_last_of('$') + 1) + "\" is already defined!");
		return;
	}

	preVariables.push_back(tokens[i].value);

	if(i + 1 == tokens.size())
		errors.emplace_back(tokens[i].line, "Variable Definition Error", "Could not find Assignment or semicolon to the definition!");

	else if(tokens[i + 1].is(Close_Parentheses))
	{
		long long j = 0;
		for(j = static_cast<long long>(i) - 1; j >= 0; j--)
			if(tokens[j].is(Open_Parentheses))
				break;

		if(j == -1)
			errors.emplace_back(tokens[i].line, "Variable Definition Error", "Could not find Left Parentheses to close the definition!");
	}

	else if(!tokens[i + 1].is(Line_End, Assignment, Comma))
		errors.emplace_back(tokens[i].line, "Variable Definition Error", stringTypes.at(tokens[i + 1].type) + " cannot end Variable Definition!");
}

void SemanticAnalyzer::checkFunctionDefinitions(const size_t i)
{
	if(preFunctions[tokens[i].value])
	{
		errors.emplace_back(tokens[i].line, "Function Definition Error", "Function \"" + tokens[i].value + "\" already exists!");
		return;
	}

	else if(i + 1 == tokens.size())
	{
		errors.emplace_back(tokens[i].line, "Function Definition Error", "Could not find the parameters of the functions!");
		return;
	}

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
	{
		if(!tokens[j].is(Value, Variable_Definition, Assignment, Open_Parentheses, Close_Parentheses, Comma))
			break;

		if(tokens[j].is(Value) && !tokens[j - 1].is(Assignment))
		{
			errors.emplace_back(tokens[i].line, "Function Definition Error", "Value cannot be passed as regular argument, only as default value!");
			return;
		}
	}

	if(j == tokens.size())
		errors.emplace_back(tokens[i].line, "Function Definition Error", "Could not find the end of the Function Definition!");

	else if(!tokens[j].is(Open_Body, Line_End))
		errors.emplace_back(tokens[i].line, "Function Definition Error", stringTypes.at(tokens[j].type) + " is illegal in Function Definitions!");

	else if(tokens[j].is(Line_End))
		errors.emplace_back(tokens[i].line, "Function Definition Error", tokens[i].value + " already has a signature!");

	else if(tokens[j].is(Open_Body))
		preFunctions[tokens[i].value] = true;
}

void SemanticAnalyzer::checkAssignments(const size_t i)
{
	if(i <= 1)
	{
		errors.emplace_back(tokens[i].line, "Assignment error", "Assignment is illegal without a variable identifier and type!");
		return;
	}

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
		if(!tokens[j].is(Value, Variable, Function_Call, Open_Parentheses, Close_Parentheses, Open_Bracket, Close_Bracket, LogOP, MathOP, BitOP, Type))
			break;

	if(j == tokens.size())
		errors.emplace_back(tokens[i].line, "Assignment Error", "Could not find the end of the assignment!");

	else if(!tokens[j].is(Line_End))
		errors.emplace_back(tokens[i].line, "Assignment error", stringTypes.at(tokens[j].type) + " is illegal in assignment");

	else if(j - i == 1)
		errors.emplace_back(tokens[i].line, "Assignment error", "Could not find the assigned value!");

	else if(!Helper::vectorFind(preVariables, tokens[i - 1].value))
		errors.emplace_back(tokens[i].line, "Assignment error", "Could not find the definition for variable \"" + tokens[i - 1].value.substr(tokens[i - 1].value.find_last_of('$') + 1) + "\"");
}

void SemanticAnalyzer::checkFunctionCalls(const size_t i)
{
	if (!preFunctions[tokens[i].value])
	{
		errors.emplace_back(tokens[i].line, "Function Call Error", "Could not find definition to function \"" + tokens[i].value + "\"!");
		return;
	}
}
