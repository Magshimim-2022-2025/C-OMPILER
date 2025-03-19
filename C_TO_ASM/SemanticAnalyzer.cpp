#include "SemanticAnalyzer.h"
#include "Globals.hpp"

std::map<TokenType, std::function<ErrorInfo(size_t&)>> SemanticAnalyzer::heatmap = { { Variable_Definition, [](const size_t& i) { return SemanticAnalyzer::checkVariableDefinitions(i); } }, { Function_Definition, [](size_t& i) { return SemanticAnalyzer::checkFunctionDefinitions(i); } }, { Assignment, [](const size_t& i) { return SemanticAnalyzer::checkAssignments(i); } }, { Function_Call, [](const size_t& i) { return SemanticAnalyzer::checkFunctionCalls(i); } } };

std::deque<std::string> SemanticAnalyzer::preVariables;
bool SemanticAnalyzer::inSignature = false;

void SemanticAnalyzer::analyze(long long from, long long to)
{
	if(to == -1)
	{
		functions.clear();
		to = static_cast<long long>(tokens.size());
	}

	for(size_t i = from; i < static_cast<size_t>(to) && i < tokens.size(); i++)
	{
		if(tokens[i].is(Line_End))
			inSignature = false;

		if(heatmap.contains(tokens[i].type))
		{
			ErrorInfo info = heatmap[tokens[i].type](i);

			if(info.line != 0)
				errors.push_back(info);
		}
	}
}

ErrorInfo SemanticAnalyzer::checkVariableDefinitions(const size_t& i)
{
	if(Helper::vectorFind(preVariables, tokens[i].value) && inSignature == false)
		return ErrorInfo(tokens[i].line, "Variable \"" + tokens[i].value.substr(tokens[i].value.find_last_of('$') + 1) + "\" is already defined!");

	if(inSignature == false)
		preVariables.push_back(tokens[i].value);

	if(i + 1 == tokens.size())
		return ErrorInfo(tokens[i].line, "Could not find Assignment or semicolon to the definition!");

	else if(tokens[i + 1].is(Close_Parentheses))
	{
		long long j = 0;
		for(j = static_cast<long long>(i) - 1; j >= 0; j--)
			if(tokens[j].is(Open_Parentheses))
				break;

		if(j == -1)
			return ErrorInfo(tokens[i].line, "Could not find Left Parentheses to close the definition!");
	}

	else if(!tokens[i + 1].is(Line_End, Assignment, Comma))
		return ErrorInfo(tokens[i].line, tokenTypeString[tokens[i + 1].type] + " cannot end Variable Definition!");

	return ErrorInfo();
}

ErrorInfo SemanticAnalyzer::checkFunctionDefinitions(size_t& i)
{
	if(functions.contains(tokens[i].value) && functions[tokens[i].value].stage)
		return ErrorInfo(tokens[i].line, "Function \"" + tokens[i].value + "\" already exists!");

	else if(i + 1 == tokens.size())
		return ErrorInfo(tokens[i].line, "Could not find the parameters of the functions!");

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
	{
		if(!tokens[j].is(Value, Variable_Definition, Assignment, Open_Parentheses, Close_Parentheses, Comma))
			break;

		if(tokens[j].is(Value) && !tokens[j - 1].is(Assignment))
			return ErrorInfo(tokens[i].line, "Value cannot be passed as regular argument, only as default value!");
	}

	if(j == tokens.size())
		return ErrorInfo(tokens[i].line, "Could not find the end of the Function Definition!");

	else if(!tokens[j].is(Open_Body, Line_End))
		return ErrorInfo(tokens[i].line, tokenTypeString[tokens[j].type] + " is illegal in Function Definitions!");

	else if(tokens[j].is(Line_End))
	{
		if(functions.contains(tokens[i].value) && !functions[tokens[i].value].stage)
			return ErrorInfo(tokens[i].line, tokens[i].value + " already has a signature!");

		else
		{
			functions[tokens[i].value].stage = false;
			inSignature = true;
			analyze(static_cast<long long>(i + 1), static_cast<long long>(j + 1));
			tokens.erase(tokens.begin() + static_cast<long long>(i), tokens.begin() + static_cast<long long>(j + 1));
			i--;
		}
	}

	else if(tokens[j].is(Open_Body))
	{
		functions[tokens[i].value].stage = true;
		functions[tokens[i].value].rType = tokens[i].additionalType;

		for(j = i + 2; j < tokens.size(); j++)
			if(!tokens[j].is(Variable_Definition, Assignment, Comma, Value, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses))
				break;

		if(!tokens[j].is(Open_Body))
			return ErrorInfo(tokens[j].line, "\"" + tokenTypeString[tokens[j].type] + "\" is not legal in function definition!");

		size_t counter = 1;
		bool hasReturn = false;
		for(j = j + 1; j < tokens.size(); j++)
		{
			if(tokens[j].is(Open_Body))
				counter++;

			else if(tokens[j].is(Close_Body))
				counter--;

			if(counter == 1 && tokens[j].is("return"))
				hasReturn = true;

			if(counter == 0)
				break;
		}

		if(j == tokens.size())
			return ErrorInfo(tokens[i].line, "The function \"" + tokens[i].value + "\" doesn't has body closer }!");

		else if(!hasReturn && functions[tokens[i].value].rType != Void)
			return ErrorInfo(tokens[i].line, "The function \"" + tokens[i].value + "\" is doesn't has a return!");
	}

	return ErrorInfo();
}

ErrorInfo SemanticAnalyzer::checkAssignments(const size_t& i)
{
	if(i < 1)
		return ErrorInfo(tokens[i].line, "Assignment is illegal without a variable identifier and type!");

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
		if(!tokens[j].is(Value, Variable, Function_Call, Open_Parentheses, Close_Parentheses, Open_Bracket, Close_Bracket, LogOP, MathOP, BitOP, Type))
			break;

	if(j == tokens.size())
		return ErrorInfo(tokens[i].line, "Could not find the end of the assignment!");

	else if(!tokens[j].is(Line_End))
		return ErrorInfo(tokens[i].line, tokenTypeString[tokens[j].type] + " is illegal in assignment");

	else if(j - i == 1)
		return ErrorInfo(tokens[i].line, "Could not find the assigned value!");

	else if(!Helper::vectorFind(preVariables, tokens[i - 1].value))
		return ErrorInfo(tokens[i].line, "Could not find the definition for variable \"" + tokens[i - 1].value.substr(tokens[i - 1].value.find_last_of('$') + 1) + "\"");

	return ErrorInfo();
}

ErrorInfo SemanticAnalyzer::checkFunctionCalls(const size_t& i)
{
	if(!functions.contains(tokens[i].value))
		return ErrorInfo(tokens[i].line, "Could not find definition to function \"" + tokens[i].value + "\"!");

	return ErrorInfo();
}
