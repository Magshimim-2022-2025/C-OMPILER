#pragma once

#include "Helper.hpp"
#include "Tokens.hpp"

static const std::vector<std::string> keywords = { "alignas", "alignof", "auto", "bool", "break", "case", "char", "const", "constexpr", "continue", "default", "do", "double", "else", "enum", "extern", "false", "float", "for", "goto", "if", "inline", "int", "long", "nullptr", "register", "restrict", "return", "short", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "true", "typedef", "typeof", "typeof_unqual", "union", "usigned", "void", "volatiole", "while" };
static const std::vector<std::string> operators = { "+", "-", "*", "/", "%", "&&", "||", "!", "&", "|", "^", "~", "<<", ">>", "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };

static const std::vector<std::string> arithmeticOperators = { "+", "-", "*", "/", "%" };
static const std::vector<std::string> comparisonOperators = { "==", "!=", "<", ">", "<=", ">=" };
static const std::vector<std::string> logicalOperators = { "&&", "||", "!" };
static const std::vector<std::string> bitwiseOperators = { "&", "|", "^", "~", "<<", ">>" };
static const std::vector<std::string> assignmentOperators = { "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };

struct LexerToken
{
	TokenType type_ = TokenType::Unknown;
	std::string value_ = "";
	bool isArgument_ = false;

	LexerToken(TokenType type = TokenType::Unknown, std::string value="", bool isArgument=false) : type_(type), value_(value), isArgument_(isArgument) {}

	std::string toString(void) const
	{
		return this->isArgument_ ? " [argument] " : " " + TokenTypeStr[this->type_] + "(" + this->value_ + ")";
	}
};

class Lexer
{
	public:
		static bool isIdentifer(std::string value);
		static bool isKeyword(std::string value);
		static bool isNumeric(std::string value);

		static bool isCalculation(std::string value);
		static bool isArthimeticOperator(std::string value);
		static bool isComparison(std::string value);
		static TokenType getComparisonType(std::string value);
};

