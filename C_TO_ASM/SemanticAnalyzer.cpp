#include "SemanticAnalyzer.h"
#include "Globals.hpp"

std::map<TokenType, std::function<void(size_t&)>> SemanticAnalyzer::heatmap = { { Variable_Definition, [](size_t& i) { checkVariableDefinitions(i); } }, { Function_Definition, [](size_t& i) { checkFunctionDefinitions(i); } }, { Assignment, [](size_t& i) { checkAssignments(i); } }, { Function_Call, [](size_t& i) { checkFunctionCalls(i); } } };
std::deque<std::string> SemanticAnalyzer::preVariables;
bool SemanticAnalyzer::inSignature = false;

void SemanticAnalyzer::analyze(long long from, long long to)
{
	if (to == -1)
	{
		functions.clear();
		to = tokens.size();
	}

	for (size_t i = from; i < to && i < tokens.size(); i++)
	{
		if (tokens[i].is(Line_End))
			inSignature = false;

		if (heatmap.contains(tokens[i].type))
			heatmap[tokens[i].type](i);
	}
}

void SemanticAnalyzer::checkVariableDefinitions(size_t& i)
{
	if(Helper::vectorFind(preVariables, tokens[i].value) && inSignature == false)
	{
		errors.emplace_back(tokens[i].line, "Variable \"" + tokens[i].value.substr(tokens[i].value.find_last_of('$') + 1) + "\" is already defined!");
		return;
	}

	if (inSignature == false)
		preVariables.push_back(tokens[i].value);

	if(i + 1 == tokens.size())
		errors.emplace_back(tokens[i].line, "Could not find Assignment or semicolon to the definition!");

	else if(tokens[i + 1].is(Close_Parentheses))
	{
		long long j = 0;
		for(j = static_cast<long long>(i) - 1; j >= 0; j--)
			if(tokens[j].is(Open_Parentheses))
				break;

		if(j == -1)
			errors.emplace_back(tokens[i].line, "Could not find Left Parentheses to close the definition!");
	}

	else if(!tokens[i + 1].is(Line_End, Assignment, Comma))
		errors.emplace_back(tokens[i].line, stringTypes.at(tokens[i + 1].type) + " cannot end Variable Definition!");
}

void SemanticAnalyzer::checkFunctionDefinitions(size_t& i)
{
	if(functions.contains(tokens[i].value) && functions.at(tokens[i].value).stage)
	{
		errors.emplace_back(tokens[i].line, "Function \"" + tokens[i].value + "\" already exists!");
		return;
	}

	else if(i + 1 == tokens.size())
	{
		errors.emplace_back(tokens[i].line, "Could not find the parameters of the functions!");
		return;
	}

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
	{
		if(!tokens[j].is(Value, Variable_Definition, Assignment, Open_Parentheses, Close_Parentheses, Comma))
			break;

		if(tokens[j].is(Value) && !tokens[j - 1].is(Assignment))
		{
			errors.emplace_back(tokens[i].line, "Value cannot be passed as regular argument, only as default value!");
			return;
		}
	}

	if(j == tokens.size())
		errors.emplace_back(tokens[i].line, "Could not find the end of the Function Definition!");

	else if(!tokens[j].is(Open_Body, Line_End))
		errors.emplace_back(tokens[i].line, stringTypes.at(tokens[j].type) + " is illegal in Function Definitions!");

	else if (tokens[j].is(Line_End))
	{
		if (functions.contains(tokens[i].value) && !functions[tokens[i].value].stage)
			errors.emplace_back(tokens[i].line, tokens[i].value + " already has a signature!");

		else
		{
			functions[tokens[i].value].stage = false;
			inSignature = true;
			analyze(i + 1, j + 1);
			tokens.erase(tokens.begin() + i, tokens.begin() + j + 1);
			i--;
		}
	}

	else if (tokens[j].is(Open_Body))
	{
		functions[tokens[i].value].stage = true;
		functions[tokens[i].value].rType = tokens[i].additionalType;

		for (j = i + 2; j < tokens.size(); j++)
			if (!tokens[j].is(Variable_Definition, Assignment, Comma, Value, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses))
				break;

		if (!tokens[j].is(Open_Body))
			errors.emplace_back(tokens[j].line, "Function Illeg");

		size_t counter = 1;
		bool hasReturn = false;
		for (j = j + 1; j < tokens.size(); j++)
		{
			if (tokens[j].is(Open_Body))
				counter++;

			else if (tokens[j].is(Close_Body))
				counter--;

			if (counter == 1 && tokens[j].is("return"))
				hasReturn = true;

			if (counter == 0)
				break;
		}

		if (j == tokens.size())
			errors.emplace_back(tokens[i].line, "The function \"" + tokens[i].value + "\" doesn't has body closer }!");

		else if (!hasReturn && functions.at(tokens[i].value).rType != Void)
			errors.emplace_back(tokens[i].line, "The function \"" + tokens[i].value + "\" is doesn't has a return!");
	}
}

void SemanticAnalyzer::checkAssignments(size_t& i)
{
	if(i < 1)
	{
		errors.emplace_back(tokens[i].line, "Assignment is illegal without a variable identifier and type!");
		return;
	}

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
		if(!tokens[j].is(Value, Variable, Function_Call, Open_Parentheses, Close_Parentheses, Open_Bracket, Close_Bracket, LogOP, MathOP, BitOP, Type))
			break;

	if(j == tokens.size())
		errors.emplace_back(tokens[i].line, "Could not find the end of the assignment!");

	else if(!tokens[j].is(Line_End))
		errors.emplace_back(tokens[i].line, stringTypes.at(tokens[j].type) + " is illegal in assignment");

	else if(j - i == 1)
		errors.emplace_back(tokens[i].line, "Could not find the assigned value!");

	else if(!Helper::vectorFind(preVariables, tokens[i - 1].value))
		errors.emplace_back(tokens[i].line, "Could not find the definition for variable \"" + tokens[i - 1].value.substr(tokens[i - 1].value.find_last_of('$') + 1) + "\"");
}

void SemanticAnalyzer::checkFunctionCalls(size_t& i)
{
	if (!functions.contains(tokens[i].value))
	{
		errors.emplace_back(tokens[i].line, "Could not find definition to function \"" + tokens[i].value + "\"!");
		return;
	}
}
