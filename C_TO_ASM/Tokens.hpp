#pragma once
#include "Helper.hpp"

#include <iostream>
#include <string>
#include <deque>
#include <map>
#include <utility>

#pragma region Lists&Dictionaries
static const std::deque<std::string> keywords = { "alignas", "alignof", "break", "case", "const", "constexpr", "continue", "default", "do", "else", "extern", "for", "goto", "if", "inline", "nullptr", "register", "restrict", "return", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "typedef", "typeof", "typeof_unqual", "union", "usigned", "volatile", "while" };
static const std::deque<std::string> types = { "bool", "char", "int", "long", "short", "double", "float", "struct", " ", "void", "enum" };
static const std::deque<std::string> operators = { "+", "-", "*", "/", "%", "!", "&", "|", "^", "~", "<<", ">>", "++", "--" };
static const std::deque<std::string> arithmeticOperators = { "+", "-", "*", "/", "%", "++", "--" };
static const std::deque<std::string> comparisonOperators = { "==", "!=", "<", ">", "<=", ">=" };
static const std::deque<std::string> logicalOperators = { "&&", "||", "!" };
static const std::deque<std::string> bitwiseOperators = { "&", "|", "^", "~", "<<", ">>" };
static const std::deque<std::string> assignmentOperators = { "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };
#pragma endregion


enum TokenType {
	MathOP, BitOP, LogOP, Assignment, Value,
	Variable_Definition, Variable, Function_Definition, Function_Call,
	Open_Parentheses, Close_Parentheses, Open_Body, Close_Body, Arguments, Open_Bracket, Close_Bracket,
	Unknown, Type, Line_End, Keyword, Comparison,
	Innitializer, Term, Action, Loop, Condition, TermAssignment,
	Ternary_Condition, Ternary_Dividor
};

enum VariableType
{
	Bool, Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble, UnknownType, Do_While, Ternary
};

static const std::map<TokenType, std::string> stringTypes = {
	{MathOP, "Math Operation"}, {BitOP, "Bitwise Operation"}, {LogOP, "Logical Operation"}, {Assignment, "Assignment"}, {Value, "Value"},
	{Variable_Definition, "Variable Definition"}, {Variable, "Variable"}, {Function_Definition, "Function Definition"}, {Function_Call, "Function Call"},
	{Open_Parentheses, "Open Parentheses"}, {Close_Parentheses, "Close Parentheses"}, {Open_Body, "Open Body"}, {Close_Body, "Close Body"}, {Arguments, "Arguments"}, {Open_Bracket, "Open Bracket"}, {Close_Bracket, "Close Bracket"},
	{Unknown, "Unknown"}, {Type, "Type"}, {Line_End, "Line End"}, {Keyword, "Keyword"}, {Comparison, "Comparison"},
	{Innitializer, "Innitializer"}, {Term, "Term"}, {Action, "Action"}, {Loop, "Loop"}, {Condition, "Condition"},
	{TermAssignment, "Term Assignment"}, {Ternary_Condition, "Ternary Condition"}, {Ternary_Dividor, "Ternary Dividor"}
};

static const std::map<enum VariableType, std::string> variableStringTypes = {
	{Bool, "Boolean"}, {Char, "Character"}, {Int, "Integer"},
	{Double, "Double"}, {Float, "Float"}, {Void, "Void"},
	{Struct, "Struct"}, {String, "String"}, {Short, "Short"},
	{Long, "Long"}, {LongLong, "Long Long"}, {LongDouble, "Long Double"},
	{UnknownType, "Unknown"}, {Do_While, "Do While"}, {Ternary, "Ternary"}
};

static std::map<VariableType, size_t> typeByteSize = {
	{Bool, sizeof(bool)}, {Char, sizeof(char)}, {Int, sizeof(int)},
	{Double, sizeof(double)}, {Float, sizeof(float)}, {Void, 0},
	{Struct, 0}, {String, sizeof(std::string)}, {Short, sizeof(short)},
	{Long, sizeof(long)}, {LongLong, sizeof(long long)},
	{LongDouble, sizeof(long double)}
};

static std::map<VariableType, std::string> asmPtr =
{
	{Bool, "BYTE PTR"}, {Char, "BYTE PTR"}, {Int, "DWORD PTR"},
	{Double, "QWORD PTR"}, {Float, "DWORD PTR"}, {Void, "DWORD PTR"},
	{Struct, "DWORD PTR"}, {String, "BYTE PTR"}, {Short, "WORD PTR"},
	{Long, "DWORD PTR"}, {LongLong, "QWORD PTR"},
	{LongDouble, "TBYTE PTR"}
};

const std::map<std::string, VariableType> strTypes = {
	{ "bool", Bool }, { "char", Char },
	{ "int", Int }, { "double", Double },
	{ "float", Float }, { "void", Void},
	{ "struct", Struct}
};

struct Token
{
	std::string value;
	size_t line = 0;
	TokenType generalType = Unknown;
	VariableType type = Void;
	bool isReference = false;
	bool isPointer = false;
	bool isDataSectionPointer = false;
	size_t offset = 0;

	Token (std::string value, const size_t line, const TokenType generalType = Unknown, const VariableType type = Void, bool isDataSP = false) : value(std::move(value)), line(line), generalType(generalType), type(type), isDataSectionPointer(isDataSP) {}
	Token() = default;

	template <typename ... Args>
	[[nodiscard]] bool is(const std::string& first, const Args... args) const
	{
		return (this->value == first) || ((this->value == args) || ...);
	}

	template <typename ... Args>
	[[nodiscard]] bool is(const TokenType first, const Args... args) const
	{
		return (this->generalType == first) || ((this->generalType == args) || ...);
	}

	template <typename ... Args>
	bool is(const VariableType first, const Args... args) const
	{
		return (this->type == first) || ((this->type == args) || ...);
	}

	friend std::ostream& operator<<(std::ostream& os, const Token& t)
	{
		return os << "{" << stringTypes.at(t.generalType) << ", " << t.value << "}";
	}
};

class TokenTreeNode : public Token
{
	public:
		TokenTreeNode* parent;
		std::deque<TokenTreeNode*> children;
		size_t i;

		TokenTreeNode(const Token &token) : parent(nullptr), i(0)
		{
			this->value = token.value;
			this->line = token.line;
			this->generalType = token.generalType;
			this->type = token.type;
			this->isPointer = token.isPointer;
			this->isReference = token.isReference;
			this->isDataSectionPointer = token.isDataSectionPointer;
			this->offset = token.offset;
		}

		explicit TokenTreeNode (const TokenTreeNode* ttn, const bool withChildren = true)
		{
			this->value = ttn->value;
			this->line = ttn->line;
			this->generalType = ttn->generalType;
			this->type = ttn->type;
			this->parent = ttn->parent;
			this->i = ttn->i;

			this->isPointer = ttn->isPointer;
			this->isReference = ttn->isReference;
			this->isDataSectionPointer = ttn->isDataSectionPointer;
			this->offset = ttn->offset;
			if (withChildren)
				for (const TokenTreeNode* child : ttn->children)
					this->addChild(new TokenTreeNode(child));
		}

		~TokenTreeNode()
		{
			for (const TokenTreeNode* child : this->children)
				delete child;

			this->children.clear();
		}

		bool operator==(const TokenTreeNode* ttn) const
		{
			return this->i == ttn->i && this->line == ttn->line && this->type == ttn->type
				&& this->generalType == ttn->generalType && this->value == ttn->value
				&& this->parent == ttn->parent && this->children == ttn->children;
		}
		
		bool operator==(const Token& token) const
		{
			return this->value == token.value && this->generalType == token.generalType && this->type == token.type && this->line == token.line;
		}

		void setToken(const Token& token)
		{
			this->value = token.value;
			this->line = token.line;
			this->generalType = token.generalType;
			this->type = token.type;
		}

		void addChild(TokenTreeNode* child, const bool front = false)
		{
			if (child != nullptr && child->generalType != Line_End)
			{
				child->parent = this;

				if (front)
					this->children.push_front(child);

				else
					this->children.push_back(child);

				for (size_t j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		void addChild(TokenTreeNode* child, const size_t i)
		{
			if (child != nullptr && child->generalType != Line_End)
			{
				child->parent = this;

				this->children.insert(this->children.begin() + static_cast<long long>(i), child);

				for (size_t j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		void setChild(TokenTreeNode* child, const size_t i)
		{
			if (i >= this->children.size() && i >= 0)
				throw std::runtime_error("Out of bounds!");

			if (child != nullptr && child->generalType != Line_End && i < this->children.size())
			{
				child->parent = this;

				this->children[i] = child;
			}
		}

		void removeChild(long long i)
		{
			if (i >= this->children.size() && i >= 0)
				throw std::runtime_error("Out of bounds!");

			if (i < 0)
				i = this->children.size() + i;

			this->children.erase(this->children.begin() + i);

			for (size_t j = 0; j < this->children.size(); j++)
				if (this->children[j] != nullptr)
					this->children[j]->i = j;
		}

		void deleteChild(long long i)
		{
			if (i >= this->children.size() && i >= 0)
				throw std::runtime_error("Out of bounds!");

			if (i < 0)
				i = this->children.size() + i;

			delete this->children[i];
			this->children[i] = nullptr;

			for (size_t j = 0; j < this->children.size(); j++)
				if (this->children[j] != nullptr)
					this->children[j]->i = j;
		}

		TokenTreeNode* removeAndDelete(const long long i)
		{
			this->deleteChild(i);
			this->removeChild(i);

			return nullptr;
		}

		[[nodiscard]] bool inBody() const
		{
			return inBody(this);
		}

		static bool inBody(const TokenTreeNode* ttn)
		{
			if (ttn == nullptr || ttn->parent == nullptr)
				return false;

			if (ttn->parent->is(Loop, Condition))
				return true;

			return inBody(ttn->parent);
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		[[nodiscard]] std::string ToString() const
		{
			return std::to_string(this->generalType) + "(" + this->value + ")";
		}

		void printTree()
		{
			this->printTree(this);
		}

		void printTree(const TokenTreeNode* node, const size_t level = 0)
		{
			if (node == nullptr)
				return;

			std::cout << std::string(level, '\t') << stringTypes.at(node->generalType) + ": " << node->value;

			if (node->type != Void)
				std::cout << "\t[ " + variableStringTypes.at(node->type) + " ]";

			std::cout << std::endl;

			for (size_t i = 0; i < node->children.size(); i++)
			{
				this->printTree(node->children[i], level + 1);

				if (i == node->children.size() - 1)
					std::cout << std::endl;
			}
		}
};
