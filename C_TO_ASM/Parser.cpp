#include "Parser.h"

size_t Parser::tempVars = 0;

TokenTreeNode* Parser::root;
TokenTreeNode* Parser::currentParent;
TokenTreeNode* Parser::currentAction;

TokenTreeNode* Parser::parse()
{
	Parser::generateAST();

	return Parser::root;
}

size_t Parser::generateAST(size_t from, size_t to)
{
	size_t i = 0;
	int inReturn = 0;

	if (i > tokens.size())
		throw std::runtime_error("Max size is: " + tokens.size());

	for (i = from; i < to; i++)
	{
		if (currentParent == nullptr)
			break;

		if (tokens[i].is(Variable) && Parser::currentFunctionHasVariable(tokens[i].value))
			tokens[i].additionalType = Parser::currentFunctionGetVariableType(tokens[i].value);
	}

	return i;
}

std::string Parser::getCurrentFunction(TokenTreeNode* tempParent)
{
	while (tempParent != nullptr && !tempParent->is(Function_Definition))
		tempParent = tempParent->parent;

	if (tempParent == nullptr)
		return "";

	return tempParent->value;
}

bool Parser::functionHasVariable(const std::string& funcName, const std::string& varName)
{
	if (!functions.contains(funcName))
		return false;

	return functions.at(funcName).hasVariable(varName);
}

VariableType Parser::getVariableType(const std::string& funcName, const std::string& varName)
{
	if (!functions.contains(funcName))
		return UnknownType;

	if (!functions.at(funcName).variables.contains(varName))
		return UnknownType;

	return functions.at(funcName).variables.at(varName).additionalType;
}

bool Parser::currentFunctionHasVariable(const std::string& varName)
{
	return Parser::functionHasVariable(getCurrentFunction(), varName);
}

VariableType Parser::currentFunctionGetVariableType(const std::string& varName)
{
	return Parser::getVariableType(getCurrentFunction(), varName);
}

void Parser::setVariableType(const std::string& funcName, const std::string& varName, VariableType additionalType)
{
	if (!functions.contains(funcName))
		return;

	const bool existed = functions.at(funcName).variables.contains(varName);

	functions[funcName].variables[varName] = VariableInfo(functions.at(funcName).currentOffset, additionalType);

	if (!existed)
		functions.at(funcName).currentOffset += typeByteSize.at(additionalType);
}

void Parser::currentFunctionSetVariableType(const std::string& varName, VariableType additionalType)
{
	std::string currentFunction = Parser::getCurrentFunction();

	if (!functions.contains(currentFunction))
		return;

	Parser::setVariableType(currentFunction, varName, additionalType);
}

void Parser::removeVariable(const std::string& funcName, const std::string& varName)
{
	if (!Parser::functionHasVariable(funcName, varName))
		return;

	functions[funcName].variables.erase(varName);
}

void Parser::currentFunctionRemoveVariable(const std::string& varName)
{
	if (!Parser::currentFunctionHasVariable(varName))
		return;

	Parser::removeVariable(getCurrentFunction(), varName);
}