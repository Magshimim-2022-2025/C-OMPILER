#pragma once

#include "Tokens.hpp"

#include <map>

#pragma region Lists&Dictionaries
//	A vector which holds all supported keywords.
static const std::vector<std::string> keywords = { "alignas", "alignof", "break", "case", "const", "constexpr", "continue", "default", "do", "else", "extern", "false", "for", "goto", "if", "inline", "nullptr", "register", "restrict", "return", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "true", "typedef", "typeof", "typeof_unqual", "union", "usigned", "volatiole", "while" };

//	A vector which holds all supported types.
static const std::vector<std::string> types = { "bool", "char", "int", "long", "short", "double", "float", "struct", "auto", "void", "enum" };

//	A vector which holds all supported operators.
static const std::vector<std::string> operators = { "+", "-", "*", "/", "%", "&&", "||", "!", "&", "|", "^", "~", "<<", ">>", "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };

static const std::map<std::string, TokenType> comparisonMap = {
	{"==", TokenType::Equal}, {"!=", TokenType::NotEqual},
	{"<", TokenType::LessThan}, {">", TokenType::GreaterThan},
	{"<=", TokenType::EqualOrLessThan }, {">=", TokenType::EqualOrGreaterThan}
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
#pragma endregion

// A class which represents the tokenization stage (Lexer's first operation) in colpilation process.
class Tokenizer
{
	private:
		/*
		This function checks if there is another token after the current.
		@param input - The file's content.
		@param pos - The current position.
		@return true / false.
	*/
		static bool hasNext(std::string input, int pos) { return pos < input.length(); }

		/*
			This function returns the next token if exists.
			@param input - The file's content.
			@param pos - The current position.
			@return The next token / "".
		*/
		static std::string getNextToken(std::string input, int& pos);


	public:
		/*
			This function returns all tokens inside a file.
			@param input - The file's content.
			@return A vector of all tokens in file.
		*/
		static std::vector<Token> tokenize(std::string input);
};

//	This class represents the lexer stage (lexical anlysis).
class Lexer
{
	private:
		/*
		This function checks whether the value is an identifer.
		@param value - The token's value.
		@return true / false.
	*/
		static bool isIdentifier(std::string value);

		/*
			This function checks whether the value is a type.
			@param value - The token's value.
			@return true / false.
		*/
		static bool isType(std::string value);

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

		/*
			This function returns the type of comparison as string.
			@param value - The token's value.
			@ The type of comparison as string.
		*/
		static TokenType getComparisonType(std::string value);

		/*
			This function returns the type of the given token using its value.
			@param value - The token's value.
			@return The type of the token.
		*/
		static TokenType getTokenType(const std::string& value);

	public:
		static std::vector<Token> lexicalAnalize(std::string input);
};

