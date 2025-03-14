#pragma once

#include "Tokens.hpp"

#include <deque>
#include <map>
#include <string>

struct VariableInfo
{
	size_t offset;
	VariableType additionalType;
	bool isArg;

	explicit VariableInfo(const size_t offset = 0, const VariableType additionalType = UnknownType, const bool isArg = false) : offset(offset), additionalType(additionalType), isArg(isArg) {}
};

struct FunctionInfo
{
	bool stage = false;
	size_t line = 0;
	size_t currentOffset = 0;
	std::deque<std::string> arguments;
	std::map<std::string, VariableInfo> variables;

	VariableType rType = Void;
	TokenTreeNode* start;

	explicit FunctionInfo(const bool stage = true, const size_t line = 0, VariableType rType = UnknownType, TokenTreeNode* start = nullptr) : stage(stage), line(line), start(start) {}

	[[nodiscard]] bool hasVariable(const std::string& name) const { return this->variables.contains(name); }

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo& info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableStringTypes.at(info.rType) + " }";
		return os;
	}
};

inline std::deque<Token> tokens;
inline std::deque<std::string> errors;
inline std::map<std::string, FunctionInfo> functions;
inline std::map<const std::string, std::deque<Token>> dataSection;
