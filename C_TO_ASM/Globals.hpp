#pragma once

#include "Tokens.hpp"

#include <string>
#include <deque>
#include <map>

struct VariableInfo
{
	size_t offset;
	VariableType type;
	bool isArg;

	explicit VariableInfo(const size_t offset = 0, const VariableType type = VariableType::UnknownType, const bool isArg = false) : offset(offset), type(type), isArg(isArg) {}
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

	explicit FunctionInfo(size_t stage = 1, size_t line = 0, VariableType rType = Void, TokenTreeNode* start = nullptr);

	[[nodiscard]] bool hasVariable(const std::string& name) const
	{
		return this->variables.contains(name);
	}

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo& info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableStringTypes.at(info.rType) + " }";
		return os;
	}
};


inline FunctionInfo::FunctionInfo(const size_t stage, size_t line, VariableType rType, TokenTreeNode *start): stage(stage), rType(rType), start(start) {}


class Globals
{
	public:
		static std::deque<Token> tokens;
		static std::deque<std::string> errors;
		static std::map<std::string, FunctionInfo> functions;
};
