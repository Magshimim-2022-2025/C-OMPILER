#pragma once
#include "Helper.hpp"

#include <iostream>
#include <string>
#include <deque>
#include <map>

#pragma region Lists&Dictionaries
//	A vector which holds all supported keywords.
static const std::deque<std::string> keywords = { "alignas", "alignof", "break", "case", "const", "constexpr", "continue", "default", "do", "else", "extern", "for", "goto", "if", "inline", "nullptr", "register", "restrict", "return", "signed", "sizeof", "static", "static_assert", "struct", "switch", "thread_local", "typedef", "typeof", "typeof_unqual", "union", "usigned", "volatiole", "while" };

//	A vector which holds all supported types.
static const std::deque<std::string> types = { "bool", "char", "int", "long", "short", "double", "float", "struct", " ", "void", "enum" };

//	A vector which holds all supported operators.
static const std::deque<std::string> operators = { "+", "-", "*", "/", "%", "!", "&", "|", "^", "~", "<<", ">>", "++", "--" };

//	A vector which holds all supported arthimetic operators (mathematics operators).
static const std::deque<std::string> arithmeticOperators = { "+", "-", "*", "/", "%", "++", "--" };

//	A vector which holds all supported comparison operators.
static const std::deque<std::string> comparisonOperators = { "==", "!=", "<", ">", "<=", ">=" };

//	A vector which holds all supported logical operators.
static const std::deque<std::string> logicalOperators = { "&&", "||", "!" };

//	A vector which holds all supported bitwise operatos.
static const std::deque<std::string> bitwiseOperators = { "&", "|", "^", "~", "<<", ">>" };

//	A vector which holds all supported Assignment operatos.
static const std::deque<std::string> assignmentOperators = { "=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=" };
#pragma endregion


// An enum which holds all possible token types as indexes.
const enum TokenType {
	MathOP, BitOP, LogOP, Assignment, Value,
	Variable_Definition, Variable, Function_Definition, Function_Call,
	Open_Parentheses, Close_Parentheses, Open_Body, Close_Body, Arguments, Open_Bracket, Close_Bracket,
	Unknown, Type, Line_End, Keyword, Comparison,
	Innitializer, Term, Action, Loop, Condition, TempAssignments
};

const enum VariableType
{
	Bool, Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble, UnknownType
};

static const std::map<TokenType, std::string> stringTypes = {
	{MathOP, "Math Operation"}, {BitOP, "Bitwise Operation"}, {LogOP, "Logical Operation"}, {Assignment, "Assignment"}, {Value, "Value"},
	{Variable_Definition, "Variable Definition"}, {Variable, "Variable"}, {Function_Definition, "Function Definition"}, {Function_Call, "Function Call"},
	{Open_Parentheses, "Open Parentheses"}, {Close_Parentheses, "Close Parentheses"}, {Open_Body, "Open Body"}, {Close_Body, "Close Body"}, {Arguments, "Arguments"}, {Open_Bracket, "Open Bracket"}, {Close_Bracket, "Close Bracket"},
	{Unknown, "Unknown"}, {Type, "Type"}, {Line_End, "Line End"}, {Keyword, "Keyword"}, {Comparison, "Comparison"},
	{Innitializer, "Innitializer"}, {Term, "Term"}, {Action, "Action"}, {Loop, "Loop"}, {Condition, "Condition"}, {TempAssignments, "Temp Assignments" }
};

static const std::map<enum VariableType, std::string> variableStringTypes = {
	{Bool, "Boolean"}, {Char, "Character"}, {Int, "Integer"},
	{Double, "Double"}, {Float, "Float"}, {Void, "Void"},
	{Struct, "Struct"}, {String, "String"}, {Short, "Short"},
	{Long, "Long"}, {LongLong, "Long Long"}, {LongDouble, "Long Double"},
	{UnknownType, "Unknown"}
};

static std::map<VariableType, int> typeByteSize = {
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

// A struct which represents the stracture of a token.
struct Token
{
	std::string value = "";
	int line = 0;
	TokenType generalType = Unknown;
	VariableType type = Void;
	bool isReference = false;
	bool isPointer = false;
	/*
		This function is the constructor of a token.
		@param value - The new token's value.
		@param type - The new token's type.
	*/
	Token (std::string value, int line, TokenType generalType = Unknown, VariableType type = Void) : value(value), line(line), generalType(generalType), type(type) {}
	Token(void) : value(""), line(0), generalType(Unknown), type(Void) {}

	bool operator== (const Token& token) const
	{
		return this->generalType == token.generalType && this->value == token.value && this->type == token.type;
	}

	bool operator==(const TokenType generalType) const
	{
		return this->generalType == generalType;
	}

	bool operator==(const std::string& str) const
	{
		return this->value == str;
	}

	bool operator==(const char* str) const
	{
		return this->value == str;
	}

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
class TokenTreeNode : public Token
{
	public:
		Token token;
		TokenTreeNode* parent;
		bool isArgument;
		bool inFor;
		int i;
		std::deque<TokenTreeNode*> children;

		/*
			This function is the constructor of the AST tree's node.
			@param type - The new node's token type.
			@param value - The new node's token value.
			@param isArgument - A flag which is true if is argument, else false.
		*/
		TokenTreeNode(Token token, bool isArgument, bool inFor) : parent(nullptr), isArgument(isArgument), inFor(inFor), i(0)
		{
			this->value = token.value;
			this->line = token.line;
			this->generalType = token.generalType;
			this->type = token.type;
			this->token = token;	// Just for debuging, viewing
		}

		/*
			This function is the constructor of the AST tree's node.
			@param ttn - The AST tree's node to copy from
		*/
		TokenTreeNode (TokenTreeNode* ttn)
		{
			this->deepCopy(ttn);
		}

		/*
			This function is the destructor of the AST tree's node.
			It works recursively, therefor it will call to each child destructor, goes to infinity if needed.
		*/
		~TokenTreeNode(void)
		{
			for (TokenTreeNode* child : this->children)
				delete child;

			this->children.clear();
		}

		void deepCopy(const TokenTreeNode* ttn)
		{
			this->token = ttn->token;

			this->value = ttn->value;
			this->line = ttn->line;
			this->generalType = ttn->generalType;
			this->type = ttn->type;
			this->isArgument = ttn->isArgument;
			this->parent = ttn->parent;
			this->i = ttn->i;
			this->inFor = ttn->inFor;

			for (TokenTreeNode* child : ttn->children)
				this->addChild(new TokenTreeNode(child));
		}

		bool operator==(const TokenTreeNode* ttn)
		{
			return this->i == ttn->i && this->inFor == ttn->inFor && this->isArgument == ttn->isArgument &&
				this->line == ttn->line && this->type == ttn->type && this->generalType == ttn->generalType &&
				this->value == ttn->value && this->parent == ttn->parent && this->children == ttn->children;
		}
		
		bool operator==(const Token& token)
		{
			return this->value == token.value && this->generalType == token.generalType && this->type == token.type && this->line == token.line;
		}

		bool operator==(const TokenType& generalType)
		{
			return this->generalType == generalType;
		}

		bool operator == (const std::string& str)
		{
			return this->value == str;
		}

		bool is(const Token& token)
		{
			return this->value == token.value && this->generalType == token.generalType && this->type == token.type && this->line == token.line;
		}

		bool is(const TokenType& generalType)
		{
			return this->generalType == generalType;
		}

		bool is(const std::string& str)
		{
			return this->value == str;
		}

		void setToken(const Token& token)
		{
			this->value = token.value;
			this->line = token.line;
			this->generalType = token.generalType;
			this->type = token.type;
		}

		TokenTreeNode* operator[](int index)
		{
			if (index < this->children.size())
				return this->children[index];

			return nullptr;
		}

		/*
			This function adds a child to the current node.
			@param child - The new child.
		*/
		void addChild(TokenTreeNode* child, bool front = false)
		{
			if (child != nullptr && child->generalType != Line_End)
			{
				child->parent = this;

				if (front)
					this->children.push_front(child);

				else
					this->children.push_back(child);

				for (int j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		void addChild(TokenTreeNode* child, int i)
		{
			if (child != nullptr && child->generalType != Line_End)
			{
				child->parent = this;

				this->children.insert(this->children.begin() + i, child);

				for (int j = 0; j < this->children.size(); j++)
					this->children[j]->i = j;
			}
		}

		void setChild(TokenTreeNode* child, int i)
		{
			if (child != nullptr && child->generalType != Line_End && i < this->children.size())
			{
				child->parent = this;

				if (i < 0)
					i = this->children.size() - i;

				this->children[i] = child;
			}
		}

		void removeChild(int i)
		{
			this->children.erase(this->children.begin() + i);

			for (int j = 0; j < this->children.size(); j++)
				if (this->children[j] != nullptr)
					this->children[j]->i = j;
		}

		TokenTreeNode* removeAndDelete(int i)
		{
			TokenTreeNode* temp = this->children[i];
			this->removeChild(i);
			delete temp;

			return nullptr;
		}

		void deleteChild(int i)
		{
			delete this->children[i];
			this->children[i] = nullptr;
		}

		bool inBody(void)
		{
			return inBody(this);
		}

		static bool inBody(TokenTreeNode* ttn)
		{
			if (ttn == nullptr || ttn->parent == nullptr)
				return false;

			if (Helper::vectorFind({ Loop, Condition }, ttn->parent->generalType))
				return true;

			return inBody(ttn->parent);
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		std::string ToString(void) const
		{
			return "[isArgument : " + std::to_string(this->isArgument) + "]" + std::to_string(this->generalType) + "(" + this->value + ")";
		}

		// This function call to printTree function because of "this" limitations.
		void printTree(void)
		{
			this->printTree(this);
		}

		/*
			This function prints the AST tree recursively from the given node.
			@param node - The node to begin the print from.
			@param level - The current level. (adjustable accordingly to the first node).
		*/
		void printTree(TokenTreeNode* node, int level = 0)
		{
			if (node == nullptr)
				return;

			std::cout << std::string(level, '\t') << stringTypes.at(node->generalType) + ": " << node->value;

			if (node->type != Void)
				std::cout << "\t[ " + variableStringTypes.at(node->type) + " ]";

			std::cout << std::endl;

			for (int i = 0; i < node->children.size(); i++)
			{
				this->printTree(node->children[i], level + 1);

				if (i == node->children.size() - 1)
					std::cout << std::endl;
			}
		}
};
