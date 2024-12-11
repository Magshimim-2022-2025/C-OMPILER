#pragma once

#include "Helper.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <map>

#pragma region Lists&Dictionaries
//	A vector which holds all supported keywords.
static const std::vector<std::string> keywords = { "alignas", "alignof", "break", "case", "const", "constexpr", "continue", "default", "do", "else", "extern", "for", "goto", "if", "inline", "nullptr", "register", "restrict", "return", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "typedef", "typeof", "typeof_unqual", "union", "usigned", "volatiole", "while" };

//	A vector which holds all supported types.
static const std::vector<std::string> types = { "bool", "char", "int", "long", "short", "double", "float", "struct", "auto", "void", "enum" };

//	A vector which holds all supported operators.
static const std::vector<std::string> operators = { "+", "-", "*", "/", "%", "!", "&", "|", "^", "~", "<<", ">>", "++", "--" };

//	A vector which holds all supported arthimetic operators (mathematics operators).
static const std::vector<std::string> arithmeticOperators = { "+", "-", "*", "/", "%", "++", "--" };

//	A vector which holds all supported comparison operators.
static const std::vector<std::string> comparisonOperators = { "==", "!=", "<", ">", "<=", ">=" };

//	A vector which holds all supported logical operators.
static const std::vector<std::string> logicalOperators = { "&&", "||", "!" };

//	A vector which holds all supported bitwise operatos.
static const std::vector<std::string> bitwiseOperators = { "&", "|", "^", "~", "<<", ">>" };

//	A vector which holds all supported Assignment operatos.
static const std::vector<std::string> assignmentOperators = { "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };
#pragma endregion


// An enum which holds all possible token types as indexes.
const enum TokenType {
	MathOp, BitOp, LogOP, Assignment,
	Variable_Definition, Variable, Function_Definition, Function_Call,
	Open_Parentheses, Close_Parentheses, Open_Body, Close_Body, Arguments, Open_Bracket, Close_Bracket,
	Unknown, Type, Line_End, Keyword, Comparison,
	Bool, Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble,
	Counter, Term, Action, Loop, Condition
};

static const std::map<enum TokenType, std::string> stringTypes = {
	{TokenType::MathOp, "Math Operation"}, {TokenType::BitOp, "Bitwise Operation"}, {TokenType::LogOP, "Logical Operation"}, {TokenType::Assignment, "Assignment"},
	{TokenType::Variable_Definition, "Variable Definition"}, {TokenType::Variable, "Variable"}, {TokenType::Function_Definition, "Function Definition"}, {TokenType::Function_Call, "Function Call"},
	{TokenType::Open_Parentheses, "Open Parentheses"}, {TokenType::Close_Parentheses, "Close Parentheses"}, {TokenType::Open_Body, "Open Body"}, {TokenType::Close_Body, "Close Body"}, {TokenType::Arguments, "Arguments"}, {TokenType::Open_Bracket, "Open Bracket"}, {TokenType::Close_Bracket, "Close Bracket"},
	{TokenType::Unknown, "Unknown"}, {TokenType::Type, "Type"}, {TokenType::Line_End, "Line End"}, {TokenType::Keyword, "Keyword"}, {TokenType::Comparison, "Comparison"},
	{TokenType::Bool, "Boolean"}, {TokenType::Char, "Character"}, {TokenType::Int, "Integer"}, {TokenType::Double, "Double"}, {TokenType::Float, "Float"}, {TokenType::Void, "Void"}, {TokenType::Struct, "Struct"}, {TokenType::String, "String"}, {TokenType::Short, "Short"}, {TokenType::Long, "Long"}, {TokenType::LongLong, "Long Long"}, {TokenType::LongDouble, "Long Double"},
	{TokenType::Counter, "Counter"}, {TokenType::Term, "Term"}, {TokenType::Action, "Action"}, {TokenType::Loop, "Loop"}, {TokenType::Condition, "Condition"}
};

const std::map<std::string, enum TokenType> strTypes = {
	{ "bool", TokenType::Bool }, { "char", TokenType::Char },
	{ "int", TokenType::Int }, { "double", TokenType::Double },
	{ "float", TokenType::Float }, { "void", TokenType::Void},
	{ "struct", TokenType::Struct}
};

// A struct which represents the stracture of a token.
struct Token
{
	std::string value = "";
	TokenType generalType = TokenType::Unknown;
	TokenType type = TokenType::Unknown;
	/*
		This function is the constructor of a token.
		@param value - The new token's value.
		@param type - The new token's type.
	*/
	Token (std::string value, TokenType generalType =TokenType::Unknown, TokenType type = TokenType::Unknown) : value(value), generalType(generalType), type(type) {}
	Token(void) : value(""), generalType(TokenType::Unknown), type(TokenType::Unknown) {}

	/*
		This function returns the token as string.
		@return The token as string.
	*/
	friend std::ostream& operator<<(std::ostream& os, const Token& t)
	{
		return os << "{" << stringTypes.at(t.generalType) << ", " << t.value << "}";
	}
};

// A class which represents a node in an AST tree of tokens.
class TokenTreeNode
{
	public:
		int line;
		bool isArgument;
		Token token;
		TokenTreeNode* parent;
		std::vector<TokenTreeNode*> children;

		/*
			This function is the constructor of the AST tree's node.
			@param type - The new node's token type.
			@param value - The new node's token value.
			@param isArgument - A flag which is true if is argument, else false.
		*/
		TokenTreeNode (Token token, bool isArgument, int line = 0) : token(token), parent(nullptr), isArgument(isArgument), line(line) {}

		/*
			This function is the constructor of the AST tree's node.
			@param ttn - The AST tree's node to copy from
		*/
		TokenTreeNode (TokenTreeNode* ttn)
		{
			this->line = ttn->line;
			this->token = Token(ttn->token.value, ttn->token.generalType);
			this->isArgument = ttn->isArgument;
			this->parent = nullptr;
		}

		/*
			This function is the destructor of the AST tree's node.
			It works recursively, therefor it will call to each child destructor, goes to infinity if needed.
		*/
		~TokenTreeNode(void)
		{
			for (TokenTreeNode* child : this->children)
				delete child;
		}

		/*
			This function adds a child to the current node.
			@param child - The new child.
		*/
		void addChild(TokenTreeNode* child)
		{
			if (child != nullptr)
			{
				child->parent = this;

				switch (child->token.generalType)
				{
					case TokenType::Line_End:
						return;

					default:
						break;
				}

				this->children.push_back(child);
			}
		}

		bool inBody(void)
		{
			return inBody(this);
		}

		static bool inBody(TokenTreeNode* ttn)
		{
			if (ttn == nullptr || ttn->parent == nullptr)
				return false;

			if (ttn->token.generalType == TokenType::Open_Body && Helper::vectorFind({ TokenType::Loop, TokenType::Condition },ttn->parent->token.generalType))
				return true;

			return inBody(ttn->parent);
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		std::string ToString(void) const
		{
			return "[isArgument : " + std::to_string(this->isArgument) + "]" + std::to_string(this->token.generalType) + "(" + this->token.value + ")";
		}

		// This function call to printTree function because of "this" limitations.
		void printTree(void) { this->printTree(this); }

		/*
			This function prints the AST tree recursively from the given node.
			@param node - The node to begin the print from.
			@param level - The current level. (adjustable accordingly to the first node).
		*/
		void printTree(TokenTreeNode* node, int level = 0)
		{
			if (node == nullptr)
				return;

			std::cout << std::string(level, '\t') << stringTypes.at(node->token.generalType) + ":" << node->token.value << std::endl;

			for (TokenTreeNode* child : node->children)
				this->printTree(child, level + 1);
		}
};
