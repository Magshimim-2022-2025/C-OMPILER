#pragma once

#include "Helper.hpp"
#include "Tokens.hpp"

#include <functional>
#include <map>
//	A vector which holds all supported keywords.
static const std::vector<std::string> keywords = { "alignas", "alignof", "auto", "bool", "break", "case", "char", "const", "constexpr", "continue", "default", "do", "double", "else", "enum", "extern", "false", "float", "for", "goto", "if", "inline", "int", "long", "nullptr", "register", "restrict", "return", "short", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "true", "typedef", "typeof", "typeof_unqual", "union", "usigned", "void", "volatiole", "while" };

//	A vector which holds all supported operators.
static const std::vector<std::string> operators = { "+", "-", "*", "/", "%", "&&", "||", "!", "&", "|", "^", "~", "<<", ">>", "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };

static const std::map<std::string, TokenType> comparisonMap = {
	{"==", TokenType::Equal}, {"!=", TokenType::NotEqual},
	{"<", TokenType::LessThan}, {">", TokenType::GreaterThan},
	{"<=", TokenType::LessThanOrEqual}, {">=", TokenType::GreaterThanOrEqual}
};

//	A vector which holds all supported arthimetic operators (mathematics operators).
static const std::vector<std::string> arithmeticOperators = { "+", "-", "*", "/", "%" };

//	A vector which holds all supported comparison operators.
static const std::vector<std::string> comparisonOperators = { "==", "!=", "<", ">", "<=", ">=" };

//	A vector which holds all supported logical operators.
static const std::vector<std::string> logicalOperators = { "&&", "||", "!" };

//	A vector which holds all supported bitwise operatos.
static const std::vector<std::string> bitwiseOperators = { "&", "|", "^", "~", "<<", ">>" };

//	A vector which holds all supported assigment operatos.
static const std::vector<std::string> assignmentOperators = { "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };

// A class which is being used to classify tokens.
class TokenClassifier
{
	private:
		std::function<bool(const std::string&, int, bool, bool)> _expression;

	public:
		TokenType type;

		/*
			This function is the constructor of the TokenClassifier.
			@param type - The token's type.
			@param xpr - The expression to check if match.
		*/
		TokenClassifier(TokenType type = TokenType::Unknown, std::function<bool(const std::string&, int, bool, bool)> xpr = nullptr) : type(type), _expression(xpr ? xpr : [](const std::string&, int, bool, bool) { return true; }) {}


		bool matches(const std::string& token, int level, bool finishedParams, bool goingOverArgs) const
		{
			return _expression(token, level, finishedParams, goingOverArgs) ? this->type : TokenType::Unknown;
		}

		/*
			This function checks whether the value is an identifer.
			@param value - The token's value.
			@return true / false.
		*/
		static bool isIdentifier(std::string value);

		/*
			This function checks whether the value is a keyword.
			@param value - The token's value.
			@return true / false.
		*/
		static bool isKeyword(std::string value);

		/*
			This function checks whether the value is a number.
			@param value - The token's value.
			@return true/ false.
		*/
		static bool isNumeric(std::string value);

		/*
			This function checks whether the value is a arithmetic or bitwise operator.
			@param value - The token's value.
			@return true / false.
		*/
		static bool isCalculation(std::string value);


		/*
			This funciton checks whether the value is a comparison operator.
			@param value - The token's value.
			@return true / false.
		*/
		static bool isComparison(std::string value);
};

//	This class represents the lexer stage (lexical anlysis).
class Lexer
{
	public:
		/*
			This function returns the type of comparison as string.
			@param value - The token's value.
			@ The type of comparison as string.
		*/
		static TokenType getComparisonType(std::string value);

		static TokenType getTokenType(const std::string& value, int index = 0, bool finishedParams = true, bool goingOverArgs = false);

		static TokenTreeNode* lexicalAnalize(std::vector<Token> tokens);
};

