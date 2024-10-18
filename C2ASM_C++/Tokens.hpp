#pragma once

#include <iostream>
#include <string>
#include <vector>

// An enum which holds all possible token types as indexes.
const enum TokenType {
	Operator, Parenthesis, Brace, Bracket, Semicolon, Comma, Dot, Keyword,
	Number, String, Char, Identifier_var, Identifier_func, Comment,
	LogicalAnd, LogicalOr, LogicalNot, Equal, NotEqual, LessThan,
	GreaterThan, LessThanOrEqual, GreaterThanOrEqual, Assignment,
	BitwiseAnd, BitwiseOr, BitwiseXor, BitwiseNot, LeftShift,
	RightShift, ENDOFFILE, Unknown, Body, Call, Type,
	RParentheses, LParentheses, SBody, EBody
};

// A vector which holds all possible token types as strings.
static const std::vector<std::string> TokenTypeStr = {
	"Operator", "Parenthesis", "Brace", "Bracket", "Semicolon",
	"Comma", "Dot", "Keyword", "Number", "String", "Char",
	"Identifier_var", "Identifier_func", "Comment", "LogicalAnd",
	"LogicalOr", "LogicalNot", "Equal", "NotEqual", "LessThan",
	"GreaterThan", "LessThanOrEqual", "GreaterThanOrEqual",
	"Assignment", "BitwiseAnd", "BitwiseOr", "BitwiseXor",
	"BitwiseNot", "LeftShift", "RightShift", "EOF",
	"Unknown", "Body", "Call", "Type", 
	"RParentheses", "LParentheses", "SBody", "EBody"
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
	std::string toString(void) const
	{
		return "{" + std::to_string(this->type) + ", " + this->value + "}";
	}
};

// A class which represents a node in an AST tree of tokens.
class TokenTreeNode
{
	public:
		Token value;
		bool isArgument;
		TokenTreeNode* parent;
		std::vector<TokenTreeNode*> children;

		/*
			This function is the constructor of the AST tree's node.
			@param type - The new node's token type.
			@param value - The new node's token value.
			@param isArgument - A flag which is true if is argument, else false.
		*/
		TokenTreeNode (TokenType type, std::string value, bool isArgument) : value(Token(value, type)), parent(nullptr), isArgument(isArgument) {}

		/*
			This function is the constructor of the AST tree's node.
			@param ttn - The AST tree's node to copy from
		*/
		TokenTreeNode (TokenTreeNode* ttn)
		{
			this->value = Token(ttn->value.value, ttn->value.type);
			this->isArgument = ttn->isArgument;
			this->parent = nullptr;
		}

		/*
			This function is the destructor of the AST tree's node.
			It works recursively, therefor it will call to each child destructor, goes to infinity if needed.
		*/
		~TokenTreeNode(void)
		{
			this->parent = nullptr;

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
				this->children.push_back(child);
			}
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		std::string ToString(void) const
		{
			return "[isArgument : " + std::to_string(this->isArgument) + "]" + std::to_string(this->value.type) + "(" + this->value.value + ")";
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

			std::cout << std::string(level, '\t') << TokenTypeStr[node->value.type] + ":" << node->value.value << std::endl;

			for (TokenTreeNode* child : node->children)
				this->printTree(child, level + 1);
		}
};