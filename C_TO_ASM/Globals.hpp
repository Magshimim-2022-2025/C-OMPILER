#pragma once

#include "Tokens.hpp"

#include <deque>
#include <map>
#include <string>
#include <utility>

struct VariableInfo
{
	size_t offset;
	VariableType additionalType;
	bool isArg;

	explicit VariableInfo(const size_t offset = 0, const VariableType additionalType = UnknownType, const bool isArg = false) : offset(offset), additionalType(additionalType), isArg(isArg) {}
};

struct FunctionHeader
{
	std::string name;
	VariableType rType = UnknownType;
};

struct FunctionInfo
{
	bool stage = false;
	size_t line = 1;
	size_t currentOffset = 0;
	std::string returnVar = "";
	std::deque<Token> arguments;
	std::map<std::string, VariableInfo> variables;
	VariableType rType = Void;
	TokenTreeNode* start = nullptr;

	explicit FunctionInfo(const bool stage = false, const size_t line = 1, VariableType rType = UnknownType, TokenTreeNode* start = nullptr) : stage(stage), line(line), start(start) {}

	[[nodiscard]] bool hasVariable(const std::string& name) const { return this->variables.contains(name); }

	friend std::ostream& operator<<(std::ostream& os, const FunctionInfo& info)
	{
		os << "{ stage: " + std::to_string(info.stage) + "line: " + std::to_string(info.line) + ", rType: " + variableTypeString[info.rType] + " }";
		return os;
	}
};

struct ErrorInfo
{
	size_t line = 1;
	std::string message;

	explicit ErrorInfo(size_t line = 0, std::string message = "") : line(line), message(std::move(message)) {}

	ErrorInfo(const ErrorInfo& info) = default;
	ErrorInfo& operator=(const ErrorInfo& info) = default;
};

inline std::deque<Token> tokens;
inline std::deque<ErrorInfo> errors;
inline std::map<std::string, FunctionInfo> functions;
inline std::map<std::string, std::deque<Token>> dataSection;
