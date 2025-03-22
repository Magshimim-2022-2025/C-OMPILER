#pragma once
#include "Globals.hpp"

/// <summary>
/// A class which represent the lexical analysis stage.
/// </summary>
class Lexer
{
	public:
		/// <summary>
		/// A function which classifies all tokens.
		/// </summary>
		static void lexicalAnalyze();

		/// <summary>
		/// A function which returns the type of the given token.
		/// </summary>
		/// <param name="token"></param>
		static TokenType getTokenType(const Token& token);

	private:
		static std::map<std::string, VariableType> variables;

		/// <summary>
		/// A function which returns whether the given value is a variable / function type.
		/// </summary>
		/// <param name="value"></param>
		static bool isType(const std::string& value) { return !value.empty() && Helper::vectorFind(types, value); }

		/// <summary>
		/// A function which returns whether the given value is a keyword in c.
		/// </summary>
		/// <param name="value"></param>
		static bool isKeyword(const std::string& value) { return !value.empty() && Helper::vectorFind(keywords, value); }

		/// <summary>
		/// A function which returns whether the given value is an integer.
		/// </summary>
		/// <param name="value"></param>
		static bool isInt(std::string value) { return !value.empty() && std::ranges::all_of(value, isdigit); }

		/// <summary>
		/// A function which returns whether the given value is a decimal number.
		/// </summary>
		/// <param name="value"></param>
		static bool isFloat(const std::string& value) { return !value.empty() && value.find('.') != std::string::npos && value.find_first_not_of("0123456789.-") == std::string::npos; }

		/// <summary>
		/// A function which returns whether the given value is a mathematical operator.
		/// </summary>
		/// <param name="value"></param>
		static bool isCalculation(const std::string& value) { return !value.empty() && (Helper::vectorFind(arithmeticOperators, value) || Helper::vectorFind(bitwiseOperators, value)); }

		/// <summary>
		/// A function which returns whether the given value is a comparison operator.
		/// </summary>
		/// <param name="value"></param>
		static bool isComparison(const std::string& value) { return !value.empty() && Helper::vectorFind(comparisonOperators, value); }

		/// <summary>
		/// A function which returns whether the given value can be used as an identifier.
		/// </summary>
		/// <param name="token"></param>
		static bool isIdentifier(const Token& token);

		/// <summary>
		/// A function which handles chars in file.
		/// </summary>
		/// <param name="i">The index</param>
		static void handleChars(const size_t i);

		/// <summary>
		/// A function which handles pointer innitiations
		/// </summary>
		/// <param name="i">The index</param>
		static void handlePointers(const size_t i);

		/// <summary>
		/// A function which handles arrays innitiations
		/// </summary>
		/// <param name="i">The index</param>
		static void handleArrays(const size_t i);

		/// <summary>
		/// A function which decides the type of the value.
		/// </summary>
		/// <param name="i">The token's index in the list</param>
		static void handleValues(size_t i);

		/// <summary>
		/// A function which fixes ++ and -- to +=1 and -=1.
		/// </summary>
		/// <param name="i">The token's index in the list</param>
		static void handleIncDec(size_t i);

		/// <summary>
		/// A function which changes all variables names to start with their parent function name.
		/// </summary>
		static void fixVariables();

		/// <summary>
		/// A function which adds parentheses to correct math priorities.
		/// </summary>
		static void addMathPriorities();

		/// <summary>
		/// A function which adds the return type of a function call to all Function Calls Tokens.
		/// </summary>
		static void addFunctionCallType();
};
