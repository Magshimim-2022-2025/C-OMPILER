#pragma once

#include "Tokens.hpp"

#include <iostream>
#include <string>
#include <deque>
#include <map>
#include <unordered_map>

struct VariableInfo
{
	size_t offset;
	VariableType type;
	bool isArg;

	VariableInfo(size_t offset = 0, VariableType type = VariableType::UnknownType, bool isArg = false) : offset(offset), type(type), isArg(isArg) {}
};

struct FunctionInfo
{
	size_t stage = 1;
	size_t line = 0;
	size_t currentOffset = 0;
	std::deque<std::string> arguments;
	std::map<std::string, VariableInfo> variables;

	VariableType rType = Void;
	TokenTreeNode* start;

	FunctionInfo(size_t stage = 1, size_t line = 0, VariableType rType = Void, TokenTreeNode* start = nullptr) : stage(stage), rType(rType), start(start) {}

	bool hasVariable(const std::string& name) const
	{
		return this->variables.find(name) != this->variables.end();
	}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableStringTypes.at(info.rType) + " }";
		return os;
	}
};

class Globals
{
	public:
		static std::deque<Token> tokens;
		static std::deque<std::string> errors;
		static std::map<std::string, FunctionInfo> functions;
};
