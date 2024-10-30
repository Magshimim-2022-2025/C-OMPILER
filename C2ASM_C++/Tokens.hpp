#pragma once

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
	Add, Sub, Mul, Div, Mod, Inc, Dec,
	Assignment, AssignmentAdd, AssignmentSub, AssignmentMul, AssignmentDiv, AssignmentMod,
	AssignmentAnd, AssignmentOr, AssignmentXor, AssignmentLeftShift, AssignmentRightShift,
	And, Or,
	Variable_Definition, Variable, Function_Definition, Function_Call,
	Equal, NotEqual, LessThan, GreaterThan, EqualOrLessThan, EqualOrGreaterThan,
	LogicalAnd, LogicalOr, LogicalNot,
	BitwiseAnd, BitwiseOr, BitwiseXor, BitwiseNot, LeftShift, RightShift,
	Open_Parentheses, Close_Parentheses, Open_Body, Close_Body, Arguments, Open_Bracket, Close_Bracket,
	Unknown, Type, Line_End, Operator, Keyword, Comparison,
	Bool, Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble,
	Counter, Term, Action, Loop, Condition
};

const std::map<std::string, enum TokenType> strTypes = {
	{ "bool", TokenType::Bool }, { "char", TokenType::Char },
	{ "int", TokenType::Int }, { "double", TokenType::Double },
	{ "float", TokenType::Float }, { "void", TokenType::Void},
	{ "struct", TokenType::Struct}
};


// A vector which holds all possible token TokenType as strings.
const std::vector<std::string> TokenTypestr = {
	"Add", "Sub", "Mul", "Div", "Mod", "Inc", "Dec",
	"Assignment", "AssignmentAdd", "AssignmentSub", "AssignmentMul", "AssignmentDiv", "AssignmentMod",
	"AssignmentAnd", "AssignmentOr", "AssignmentXor", "AssignmentLeftShift", "AssignmentRightShift",
	"And", "Or",
	"Variable_Definition", "Variable", "Function_Definition", "Function_Call",
	"Equal", "NotEqual", "LessThan", "GreaterThan", "EqualOrLessThan", "EqualOrGreaterThan",
	"LogicalAnd", "LogicalOr", "LogicalNot",
	"BitwiseAnd", "BitwiseOr", "BitwiseXor", "BitwiseNot", "LeftShift", "RightShift",
	"Open_Parentheses", "Close_Parentheses", "Open_Body", "Close_Body", "Arguments", "Open_Bracket", "Close_Bracket",
	"Unknown", "Type", "Line_End", "Operator", "Keyword", "Comparison",
	"Bool", "Char", "Int", "Double", "Float", "Void", "Struct", "String", "Short", "Long", "LongLong", "LongDouble",
	"Counter", "Term", "Action", "Loop", "Condition"
};


const std::map<std::string, enum TokenType> comparisonMap = {
	{"==", TokenType::Equal}, {"!=", TokenType::NotEqual},
	{"<", TokenType::LessThan}, {">", TokenType::GreaterThan},
	{"<=", TokenType::EqualOrLessThan }, {">=", TokenType::EqualOrGreaterThan}
};

// Map for assignment operators
const std::map<std::string, enum TokenType> assignmentMap = {
	{"=", TokenType::Assignment}, {"+=", TokenType::AssignmentAdd}, {"-=", TokenType::AssignmentSub}, {"*=", TokenType::AssignmentMul},
	{"/=", TokenType::AssignmentDiv}, {"%=", TokenType::AssignmentMod}, {"&=", TokenType::AssignmentAnd}, {"|=", TokenType::AssignmentOr},
	{"^=", TokenType::AssignmentXor}, {"<<=", TokenType::AssignmentLeftShift}, {">>=", TokenType::AssignmentRightShift}
};

// Map for general operators
const std::map<std::string, enum TokenType> operatorMap = {
	{"+", TokenType::Add}, {"-", TokenType::Sub}, {"*", TokenType::Mul}, {"/", TokenType::Div}, {"%", TokenType::Mod},
	{"&&", TokenType::LogicalAnd}, {"||", TokenType::LogicalOr}, {"!", TokenType::LogicalNot},
	{"&", TokenType::BitwiseAnd}, {"|", TokenType::BitwiseOr}, {"^", TokenType::BitwiseXor}, {"~", TokenType::BitwiseNot},
	{"<<", TokenType::LeftShift}, {">>", TokenType::RightShift}, {"++", TokenType::Inc}, {"--", TokenType::Dec}
};


// A struct which represents the stracture of a token.
struct Token
{
	std::string value = "";
	TokenType type = TokenType::Unknown;

	/*
		This function is the constructor of a token.
		@param value - The new token's value.
		@param type - The new token's type.
	*/
	Token (std::string value, TokenType type=TokenType::Unknown) : value(value), type(type) {}
	Token(void) : value(""), type(TokenType::Unknown) {}

	/*
		This function returns the token as string.
		@return The token as string.
	*/
	friend std::ostream& operator<<(std::ostream& os, const Token& t)
	{
		return os << "{" << TokenTypestr[t.type] << ", " << t.value << "}";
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
		TokenTreeNode (TokenType type, std::string value, bool isArgument, int line = 0) : token(Token(value, type)), parent(nullptr), isArgument(isArgument), line(line) {}

		/*
			This function is the constructor of the AST tree's node.
			@param ttn - The AST tree's node to copy from
		*/
		TokenTreeNode (TokenTreeNode* ttn)
		{
			this->line = ttn->line;
			this->token = Token(ttn->token.value, ttn->token.type);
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

				switch (child->token.type)
				{
					case TokenType::Assignment:
						child->token.type = assignmentMap.at(child->token.value);
						break;

					case TokenType::Comparison:
						child->token.type = comparisonMap.at(child->token.value);
						break;

					case TokenType::Operator:
						child->token.type = operatorMap.at(child->token.value);
						break;

					case TokenType::Line_End:
					case TokenType::Close_Body:
					case TokenType::Close_Parentheses:
						return;

					default:
						break;
				}

				this->children.push_back(child);
			}
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		std::string ToString(void) const
		{
			return "[isArgument : " + std::to_string(this->isArgument) + "]" + std::to_string(this->token.type) + "(" + this->token.value + ")";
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

			std::cout << std::string(level, '\t') << TokenTypestr[node->token.type] + ":" << node->token.value << std::endl;

			for (TokenTreeNode* child : node->children)
				this->printTree(child, level + 1);
		}
};
