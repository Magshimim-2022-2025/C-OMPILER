#pragma once

#include <iostream>
#include <string>
#include <vector>

enum TokenType {
	Operator, Parenthesis, Brace, Bracket, Semicolon, Comma, Dot, Keyword,
	Number, String, Char, Identifier_var, Identifier_func, Comment,
	LogicalAnd, LogicalOr, LogicalNot, Equal, NotEqual, LessThan,
	GreaterThan, LessThanOrEqual, GreaterThanOrEqual, Assignment,
	BitwiseAnd, BitwiseOr, BitwiseXor, BitwiseNot, LeftShift,
	RightShift, ENDOFFILE, Unknown, Body, Call
};

static std::vector<std::string> TokenTypeStr = {
	"Operator", "Parenthesis", "Brace", "Bracket", "Semicolon",
	"Comma", "Dot", "Keyword", "Number", "String", "Char",
	"Identifier_var", "Identifier_func", "Comment", "LogicalAnd",
	"LogicalOr", "LogicalNot", "Equal", "NotEqual", "LessThan",
	"GreaterThan", "LessThanOrEqual", "GreaterThanOrEqual",
	"Assignment", "BitwiseAnd", "BitwiseOr", "BitwiseXor",
	"BitwiseNot", "LeftShift", "RightShift", "EOF",
	"Unknown", "Body", "Call"
};


struct Token
{
	std::string value = "";
	TokenType type = TokenType::Unknown;

	Token() {}
	Token (std::string value, TokenType type=TokenType::Unknown) : value(value), type(type) {}

	std::string toString(void) const
	{
		return "{" + std::to_string(this->type) + ", " + this->value + "}";
	}
};

class TockenTreeNode
{
	public:
		Token value;
		bool isArgument;
		TockenTreeNode* parent;
		std::vector<TockenTreeNode*> children;

		TockenTreeNode (TokenType type, std::string value, bool isArgument)
		{
			this->value = Token(value, type);
			this->parent = nullptr;
			this->isArgument = isArgument;
		}

		TockenTreeNode (TockenTreeNode* ttn)
		{
			this->value = Token(ttn->value.value, ttn->value.type);
			this->isArgument = ttn->isArgument;
			this->parent = nullptr;
		}

		~TockenTreeNode(void)
		{
			this->parent = nullptr;

			for (TockenTreeNode* child : this->children)
				delete child;
		}

		void addChild(TockenTreeNode* child)
		{
			if (child != nullptr)
			{
				child->parent = this;
				this->children.push_back(child);
			}
		}

		std::string ToString(void) const
		{
			return "[isArgument : " + std::to_string(this->isArgument) + "]" + std::to_string(this->value.type) + "(" + this->value.value + ")";
		}

		void printTree(void) { this->printTree(this); }

		void printTree(TockenTreeNode* node, int level = 0)
		{
			std::cout << std::string(level, '\t') << node->value.type + ":" << node->value.value << std::endl;
		}

		void printNode(TockenTreeNode* node, int indentLevel)
		{
			std::string indent(indentLevel * 4, ' ');
			std::cout << indent << TokenTypeStr[node->value.type] << "(" << node->value.value << ")"
				<< (node->isArgument ? "[ARGUMENT]" : "") << std::endl;

			for (TockenTreeNode* child : node->children)
				printNode(child, indentLevel + 1);
		}

};