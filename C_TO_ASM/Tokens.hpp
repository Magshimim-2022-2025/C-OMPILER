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
static const std::deque<std::string> registers1Byte = { "al", "ah", "bl", "bh", "cl", "ch", "dl", "dh" };
static const std::deque<std::string> registers4Byte = { "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp" };

#pragma endregion

enum TokenType
{
	MathOP, BitOP, LogOP, Assignment, Value,
	VariableDefinition, Variable, FunctionDefinition, FunctionCall,
	OpenParentheses, CloseParentheses, OpenBody, CloseBody, Arguments, OpenBracket, CloseBracket,
	Unknown, Type, LineEnd, Keyword, Comparison,
	Innitializer, Term, Action, Loop, Condition, TermAssignment,
	TernaryCondition, TernaryDividor, Comma
};

enum VariableType
{
	Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble, UnknownType, DoWhile, Ternary
};

static std::map<TokenType, std::string> tokenTypeString = { { MathOP, "Math Operation" }, { BitOP, "Bitwise Operation" }, { LogOP, "Logical Operation" }, { Assignment, "Assignment" }, { Value, "Value" }, { VariableDefinition, "Variable Definition" }, { Variable, "Variable" }, { FunctionDefinition, "Function Definition" }, { FunctionCall, "Function Call" }, { OpenParentheses, "Open Parentheses" }, { CloseParentheses, "Close Parentheses" }, { OpenBody, "Open Body" }, { CloseBody, "Close Body" }, { Arguments, "Arguments" }, { OpenBracket, "Open Bracket" }, { CloseBracket, "Close Bracket" }, { Unknown, "Unknown" }, { Type, "Type" }, { LineEnd, "Line End" }, { Keyword, "Keyword" }, { Comparison, "Comparison" }, { Innitializer, "Innitializer" }, { Term, "Term" }, { Action, "Action" }, { Loop, "Loop" }, { Condition, "Condition" }, { TermAssignment, "Term Assignment" }, { TernaryCondition, "Ternary Condition" }, { TernaryDividor, "Ternary Dividor" }, { Comma, "Comma" } };

static std::map<enum VariableType, std::string> variableTypeString = { { Char, "Character" }, { Int, "Integer" }, { Double, "Double" }, { Float, "Float" }, { Void, "Void" }, { Struct, "Struct" }, { String, "String" }, { Short, "Short" }, { Long, "Long" }, { LongLong, "Long Long" }, { LongDouble, "Long Double" }, { UnknownType, "Unknown" }, { DoWhile, "Do While" }, { Ternary, "Ternary" } };

static std::map<VariableType, size_t> variableTypeSize = { { Char, sizeof(char) }, { Int, sizeof(int) }, { Double, sizeof(double) }, { Float, sizeof(float) }, { Void, 0 }, { Struct, 0 }, { String, sizeof(std::string) }, { Short, sizeof(short) }, { Long, sizeof(long) }, { LongLong, sizeof(long long) }, { LongDouble, sizeof(long double) } };

static std::map<VariableType, std::string> asmPtr = { { Char, "byte ptr" }, { Int, "dword ptr" }, { Double, "qword ptr" }, { Float, "dword ptr" }, { Void, "dword ptr" }, { Struct, "dword ptr" }, { String, "dword ptr" }, { Short, "word ptr" }, { Long, "dword ptr" }, { LongLong, "qword ptr" }, { LongDouble, "tbyte ptr" } };

static std::map<std::string, VariableType> stringVariableType = { { "char", Char }, { "int", Int }, { "double", Double }, { "float", Float }, { "void", Void }, { "struct", Struct } };

static std::map<std::string, TokenType> stringTokenType { { ";", LineEnd }, { "(", OpenParentheses }, { ")", CloseParentheses }, { "{", OpenBody }, { "}", CloseBody }, { "?", TernaryCondition }, { ":", TernaryDividor }, { "while", Loop }, { "for", Loop }, { "if", Condition }, { "else if", Condition }, { "else", Condition }, { "=", Assignment }, { "+=", Assignment }, { "-=", Assignment }, { "*=", Assignment }, { "/=", Assignment }, { "%=", Assignment }, { "&=", Assignment }, { "|=", Assignment }, { "^=", Assignment }, { "<<=", Assignment }, { ">>=", Assignment }, { "char", Type }, { "int", Type }, { "long", Type }, { "short", Type }, { "double", Type }, { "float", Type }, { "struct", Type }, { " ", Type }, { "void", Type }, { "enum", Type }, { "alignas", Keyword }, { "alignof", Keyword }, { "break", Keyword }, { "case", Keyword }, { "const", Keyword }, { "constexpr", Keyword }, { "continue", Keyword }, { "default", Keyword }, { "do", Keyword }, { "else", Keyword }, { "extern", Keyword }, { "for", Keyword }, { "goto", Keyword }, { "if", Keyword }, { "inline", Keyword }, { "nullptr", Keyword }, { "register", Keyword }, { "restrict", Keyword }, { "return", Keyword }, { "signed", Keyword }, { "sizeof", Keyword }, { "static", Keyword }, { "static_assert", Keyword }, { "struct", Keyword }, { "switch", Keyword }, { "thread_local", Keyword }, { "typedef", Keyword }, { "typeof", Keyword }, { "typeof_unqual", Keyword }, { "union", Keyword }, { "usigned", Keyword }, { "volatile", Keyword }, { "while", Keyword }, { "+", MathOP }, { "-", MathOP }, { "*", MathOP }, { "/", MathOP }, { "%", MathOP }, { "++", MathOP }, { "--", MathOP }, { "&", BitOP }, { "|", BitOP }, { "^", BitOP }, { "~", BitOP }, { "<<", BitOP }, { ">>", BitOP }, { "&&", LogOP }, { "||", LogOP }, { "!", LogOP }, { "==", Comparison }, { "!=", Comparison }, { "<", Comparison }, { ">", Comparison }, { "<=", Comparison }, { ">=", Comparison }, { ",", Comma } };

struct Token
{
	std::string value;
	size_t line = 1;
	TokenType type = Unknown;
	VariableType additionalType = Void;
	bool isReference = false;
	bool isPointer = false;
	bool isDataSectionPointer = false;
	std::string offset = "0";

	Token(std::string value, const size_t line, const TokenType type = Unknown, const VariableType additionalType = Void, bool isDataSP = false) : value(std::move(value)), line(line), type(type), additionalType(additionalType), isDataSectionPointer(isDataSP) {}
	Token() = default;

	/// <summary>
	/// A function which returns whether one of a given strings are the value of the current Token.
	/// </summary>
	/// <param name="first">The possible string</param>
	/// <param name="args">More possible strings</param>
	/// <returns>Whether one of the given strings are the value of the current Token.</returns>
	template <typename... Args>
	[[nodiscard]] bool is(const std::string& first, const Args... args) const { return (this->value == first) || ((this->value == args) || ...); }

	/// <summary>
	/// A function which returns whether one of a given TokenTypes are the type of the current Token.
	/// </summary>
	/// <param name="first">The possible TokenType</param>
	/// <param name="args">More possible TokenTypes</param>
	/// <returns>Whether one of the given TokenTypes are the value of the current Token.</returns>
	template <typename... Args>
	[[nodiscard]] bool is(const TokenType first, const Args... args) const { return (this->type == first) || ((this->type == args) || ...); }

	/// <summary>
	/// A function which returns whether one of a given VariableTypes are the additionalType of the current Token.
	/// </summary>
	/// <param name="first">The possible VariableType</param>
	/// <param name="args">More possible VariableTypes</param>
	/// <returns>Whether one of a given VariableTypes are the value of the current Token.</returns>
	template <typename... Args>
	[[nodiscard]] bool is(const VariableType first, const Args... args) const { return (this->additionalType == first) || ((this->additionalType == args) || ...); }

	/// <summary>
	/// A function which returns whether one of the strings in a given vector can be the value of the current Token.
	/// </summary>
	/// <param name="args">The possible strings</param>
	/// <returns>Whether one of the strings in the given vector can be the value of the current Token</returns>
	[[nodiscard]] bool is(const std::deque<std::string>& args) const { return Helper::vectorFind(args, this->value); }

	/// <summary>
	/// A function which the sets the current Token's data to the other's
	/// </summary>
	/// <param name="token">Other Token</param>
	void setToken(const Token& token)
	{
		this->value = token.value;
		this->line = token.line;
		this->type = token.type;
		this->additionalType = token.additionalType;
		this->isReference = token.isReference;
		this->isPointer = token.isPointer;
		this->isDataSectionPointer = token.isDataSectionPointer;
		this->offset = token.offset;
	}

	/// <summary>
	/// A function which returns whether the other Token has the same data as the current one.
	/// </summary>
	/// <param name="token">Other Token</param>
	/// <returns>Whether the other Token has the same data as the current one</returns>
	bool operator==(const Token& token) const { return this->value == token.value && this->type == token.type && this->additionalType == token.additionalType && this->line == token.line; }

	/// <summary>
	/// This function adds the current Token's data to a given ostream.
	/// </summary>
	/// <param name="os">The ostream</param>
	/// <param name="t">The token</param>
	/// <returns>The given ostream with the current Token's data</returns>
	friend std::ostream& operator<<(std::ostream& os, const Token& t)
	{
		os << "{ " << t.value << ", " << tokenTypeString[t.type];

		if(t.is(Value, Variable, VariableDefinition, FunctionDefinition, FunctionCall))
			os << ", " << variableTypeString[t.additionalType];

		return os << " }";
	}
};

class TokenTreeNode : public Token
{
	public:
		TokenTreeNode* parent;
		std::deque<TokenTreeNode*> children;
		size_t i;

		explicit TokenTreeNode(const Token& token)
			: parent(nullptr), i(0)
		{
			this->setToken(token);
		}

		explicit TokenTreeNode(const TokenTreeNode* ttn, const bool withChildren = true)
		{
			this->value = ttn->value;
			this->line = ttn->line;
			this->type = ttn->type;
			this->additionalType = ttn->additionalType;
			this->isReference = ttn->isReference;
			this->isPointer = ttn->isPointer;
			this->isDataSectionPointer = ttn->isDataSectionPointer;
			this->offset = ttn->offset;
			this->i = ttn->i;

			if(withChildren)
				for(const TokenTreeNode* child : ttn->children)
					this->addChild(new TokenTreeNode(child));
		}

		~TokenTreeNode()
		{
			for(const auto* child : this->children)
				delete child;

			this->children.clear();
		}

		/// <summary>
		/// A function which returns whether the other Token has the same data as the current one.
		/// </summary>
		/// <param name="ttn">Other Token</param>
		/// <returns>Whether the other Token has the same data as the current one</returns>
		bool operator==(const TokenTreeNode* ttn) const { return this->i == ttn->i && this->line == ttn->line && this->additionalType == ttn->additionalType && this->type == ttn->type && this->value == ttn->value && this->parent == ttn->parent && this->children == ttn->children; }

		/// <summary>
		/// A function which adds a new child to the current Token.
		/// </summary>
		/// <param name="child">The new child</param>
		/// <param name="front">Whether to push the new child to the front</param>
		void addChild(TokenTreeNode* child, const bool front = false)
		{
			if(child != nullptr && !child->is(";", ","))
			{
				child->parent = this;

				if(front)
					this->children.push_front(child);

				else
					this->children.push_back(child);

				for(size_t j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		/// <summary>
		/// A function which adds a new child to the current Token.
		/// </summary>
		/// <param name="child">The new child</param>
		/// <param name="i">The index</param>
		void addChild(TokenTreeNode* child, const size_t i)
		{
			if(child != nullptr && !child->is(";", ","))
			{
				child->parent = this;

				this->children.insert(this->children.begin() + static_cast<long long>(i), child);

				for(size_t j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		/// <summary>
		/// A function which sets a child in i to a different Token.
		/// </summary>
		/// <param name="child">The new child</param>
		/// <param name="i">The index</param>
		void setChild(TokenTreeNode* child, const long long i)
		{
			if(i >= static_cast<long long>(this->children.size()) && i >= 0)
				throw std::runtime_error("Out of bounds!");

			if(child != nullptr && child->type != LineEnd && i < static_cast<long long>(this->children.size()))
			{
				child->parent = this;

				this->children[i] = child;
			}
		}

		/// <summary>
		/// A function which removes the child in the i index.
		/// </summary>
		/// <param name="i">The index</param>
		void removeChild(const size_t i)
		{
			if(i >= this->children.size())
				throw std::runtime_error("Out of bounds!");

			this->children.erase(this->children.begin() + static_cast<long long>(i));

			for(size_t j = 0; j < this->children.size(); j++)
				if(this->children[j] != nullptr)
					this->children[j]->i = j;
		}

		/// <summary>
		/// A function which deletes the child in the i index.
		/// </summary>
		/// <param name="i">The index</param>
		void deleteChild(size_t i)
		{
			if(i >= this->children.size())
				throw std::runtime_error("Out of bounds!");

			delete this->children[i];
			this->children[i] = nullptr;

			for(size_t j = 0; j < this->children.size(); j++)
				if(this->children[j] != nullptr)
					this->children[j]->i = j;
		}

		/// <summary>
		/// A function which removes and deletes the child in the i index.
		/// </summary>
		/// <param name="i">The index</param>
		void removeAndDelete(const size_t i)
		{
			this->deleteChild(i);
			this->removeChild(i);
		}

		/// <summary>
		/// A function which returns whether the current Token is in a Body.
		/// </summary>
		/// <returns>Whether the current Token is in a Body</returns>
		[[nodiscard]] bool inBody() const { return inBody(this); }

		/// <summary>
		/// A function which returns whether a given Token is in a Body.
		/// </summary>
		/// <param name="ttn">The Token</param>
		/// <returns>Whether the given token is in a Body</returns>
		static bool inBody(const TokenTreeNode* ttn)
		{
			if(ttn == nullptr || ttn->parent == nullptr)
				return false;

			if(ttn->parent->is(Loop, Condition))
				return true;

			return inBody(ttn->parent);
		}

		/// <summary>
		/// A function which returns whether a given Token has another given Token in it.
		/// </summary>
		/// <param name="tempParent">The current parent</param>
		/// <param name="target">The searched Token</param>
		/// <returns>Whether the current Token has the searched Token</returns>
		static bool hasToken(const TokenTreeNode* tempParent, const Token& target)
		{
			if(tempParent == nullptr)
				return false;

			if(tempParent->value == target.value && tempParent->type == target.type)
				return true;

			return std::ranges::any_of(tempParent->children, [&](const TokenTreeNode* child)
			{
				return hasToken(child, target);
			});
		}

		/// <summary>
		/// A function which returns whether a given Token has another given Token in it.
		/// </summary>
		/// <param name="target">The searched Token</param>
		/// <returns>Whether the current Token has the searched Token</returns>
		[[nodiscard]] bool hasToken(const Token& target) const { return hasToken(this, target); }
		/// <summary>
		/// A function which returns the current Token's data as string.
		/// </summary>
		/// <returns>The current Token as string</returns>
		[[nodiscard]] std::string ToString() const { return std::to_string(this->type) + "(" + this->value + ")"; }

		/// <summary>
		/// A function which prints the tree as of the current Token.
		/// </summary>
		void printTree() const { printTree(this); }

		/// <summary>
		/// A function which prints the tree as of a given Token.
		/// </summary>
		/// <param name="node">The given Token</param>
		/// <param name="level">The level in the AST</param>
		static void printTree(const TokenTreeNode* node, const size_t level = 0)
		{
			if(node == nullptr)
				return;

			std::cout << std::string(level, '\t') << tokenTypeString[node->type] + ": " << node->value;

			if(node->is(Value, Variable, VariableDefinition, FunctionDefinition, FunctionCall))
				std::cout << "\t[ " + variableTypeString[node->additionalType] + " ]";

			std::cout << std::endl;

			for(size_t i = 0; i < node->children.size(); i++)
			{
				printTree(node->children[i], level + 1);

				if(i == node->children.size() - 1)
					std::cout << std::endl;
			}
		}
};
