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

enum TokenType
{
	MathOP, BitOP, LogOP, Assignment, Value,
	Variable_Definition, Variable, Function_Definition, Function_Call,
	Open_Parentheses, Close_Parentheses, Open_Body, Close_Body, Arguments, Open_Bracket, Close_Bracket,
	Unknown, Type, Line_End, Keyword, Comparison,
	Innitializer, Term, Action, Loop, Condition, TermAssignment,
	Ternary_Condition, Ternary_Dividor
};

enum VariableType
{
	Char, Int, Double, Float, Void, Struct, String, Short, Long, LongLong, LongDouble, UnknownType, Do_While, Ternary
};

static const std::map<TokenType, std::string> stringTypes = { { MathOP, "Math Operation" }, { BitOP, "Bitwise Operation" }, { LogOP, "Logical Operation" }, { Assignment, "Assignment" }, { Value, "Value" }, { Variable_Definition, "Variable Definition" }, { Variable, "Variable" }, { Function_Definition, "Function Definition" }, { Function_Call, "Function Call" }, { Open_Parentheses, "Open Parentheses" }, { Close_Parentheses, "Close Parentheses" }, { Open_Body, "Open Body" }, { Close_Body, "Close Body" }, { Arguments, "Arguments" }, { Open_Bracket, "Open Bracket" }, { Close_Bracket, "Close Bracket" }, { Unknown, "Unknown" }, { Type, "Type" }, { Line_End, "Line End" }, { Keyword, "Keyword" }, { Comparison, "Comparison" }, { Innitializer, "Innitializer" }, { Term, "Term" }, { Action, "Action" }, { Loop, "Loop" }, { Condition, "Condition" }, { TermAssignment, "Term Assignment" }, { Ternary_Condition, "Ternary Condition" }, { Ternary_Dividor, "Ternary Dividor" }, };

static const std::map<enum VariableType, std::string> variableStringTypes = { { Char, "Character" }, { Int, "Integer" }, { Double, "Double" }, { Float, "Float" }, { Void, "Void" }, { Struct, "Struct" }, { String, "String" }, { Short, "Short" }, { Long, "Long" }, { LongLong, "Long Long" }, { LongDouble, "Long Double" }, { UnknownType, "Unknown" }, { Do_While, "Do While" }, { Ternary, "Ternary" } };

static std::map<VariableType, size_t> typeByteSize = { { Char, sizeof ( char ) }, { Int, sizeof ( int ) }, { Double, sizeof ( double ) }, { Float, sizeof ( float ) }, { Void, 0 }, { Struct, 0 }, { String, sizeof ( std::string ) }, { Short, sizeof ( short ) }, { Long, sizeof ( long ) }, { LongLong, sizeof ( long long ) }, { LongDouble, sizeof ( long double ) } };

static std::map<VariableType, std::string> asmPtr = { { Char, "BYTE PTR" }, { Int, "DWORD PTR" }, { Double, "QWORD PTR" }, { Float, "DWORD PTR" }, { Void, "DWORD PTR" }, { Struct, "DWORD PTR" }, { String, "BYTE PTR" }, { Short, "WORD PTR" }, { Long, "DWORD PTR" }, { LongLong, "QWORD PTR" }, { LongDouble, "TBYTE PTR" } };

const std::map<std::string, VariableType> strTypes = { { "char", Char }, { "int", Int }, { "double", Double }, { "float", Float }, { "void", Void }, { "struct", Struct } };

const std::map<std::string, TokenType> stringToType { { ";", Line_End }, { "(", Open_Parentheses }, { ")", Close_Parentheses }, { "{", Open_Body }, { "}", Close_Body }, { "?", Ternary_Condition }, { ":", Ternary_Dividor }, { "while", Loop }, { "for", Loop }, { "if", Condition }, { "else if", Condition }, { "else", Condition }, { "=", Assignment }, { "+=", Assignment }, { "-=", Assignment }, { "*=", Assignment }, { "/=", Assignment }, { "%=", Assignment }, { "&=", Assignment }, { "|=", Assignment }, { "^=", Assignment }, { "<<=", Assignment }, { ">>=", Assignment }, { "char", Type }, { "int", Type }, { "long", Type }, { "short", Type }, { "double", Type }, { "float", Type }, { "struct", Type }, { " ", Type }, { "void", Type }, { "enum", Type }, { "alignas", Keyword }, { "alignof", Keyword }, { "break", Keyword }, { "case", Keyword }, { "const", Keyword }, { "constexpr", Keyword }, { "continue", Keyword }, { "default", Keyword }, { "do", Keyword }, { "else", Keyword }, { "extern", Keyword }, { "for", Keyword }, { "goto", Keyword }, { "if", Keyword }, { "inline", Keyword }, { "nullptr", Keyword }, { "register", Keyword }, { "restrict", Keyword }, { "return", Keyword }, { "signed", Keyword }, { "sizeof", Keyword }, { "static", Keyword }, { "static_assert", Keyword }, { "struct", Keyword }, { "switch", Keyword }, { "thread_local", Keyword }, { "typedef", Keyword }, { "typeof", Keyword }, { "typeof_unqual", Keyword }, { "union", Keyword }, { "usigned", Keyword }, { "volatile", Keyword }, { "while", Keyword }, { "+", MathOP }, { "-", MathOP }, { "*", MathOP }, { "/", MathOP }, { "%", MathOP }, { "++", MathOP }, { "--", MathOP }, { "&", BitOP }, { "|", BitOP }, { "^", BitOP }, { "~", BitOP }, { "<<", BitOP }, { ">>", BitOP }, { "&&", LogOP }, { "||", LogOP }, { "!", LogOP }, { "==", Comparison }, { "!=", Comparison }, { "<", Comparison }, { ">", Comparison }, { "<=", Comparison }, { ">=", Comparison } };

struct Token
{
	std::string value;
	size_t line = 0;
	TokenType type = Unknown;
	VariableType additionalType = Void;
	bool isReference = false;
	bool isPointer = false;
	bool isUnsigned = false;

	Token ( std::string value, const size_t line, const TokenType type = Unknown, const VariableType additionalType = Void ) : value ( std::move ( value ) ), line ( line ), type ( type ), additionalType ( additionalType ) {}
	Token () = default;

	template <typename... Args>
	[[nodiscard]] bool is ( const std::string& first, const Args... args ) const { return ( this->value == first ) || (( this->value == args ) || ...); }

	template <typename... Args>
	[[nodiscard]] bool is ( const TokenType first, const Args... args ) const { return ( this->type == first ) || (( this->type == args ) || ...); }

	template <typename... Args>
	[[nodiscard]] bool is ( const VariableType first, const Args... args ) const { return ( this->additionalType == first ) || (( this->additionalType == args ) || ...); }

	[[nodiscard]] bool is ( const std::deque<std::string>& args ) const { return Helper::vectorFind ( args, this->value ); }

	friend std::ostream& operator<< ( std::ostream& os, const Token& t ) { return os << "{" << stringTypes.at ( t.type ) << ", " << t.value << "}"; }
};

class TokenTreeNode : public Token
{
	public:
		TokenTreeNode* parent;
		std::deque<TokenTreeNode*> children;
		long long i;

		explicit TokenTreeNode ( const Token& token )
			: parent ( nullptr ), i ( 0 )
		{
			this->value = token.value;
			this->line = token.line;
			this->type = token.type;
			this->additionalType = token.additionalType;
			this->isReference = token.isReference;
			this->isPointer = token.isPointer;
			this->isUnsigned = token.isUnsigned;
		}

		explicit TokenTreeNode ( const TokenTreeNode* ttn, const bool withChildren = true )
		{
			this->value = ttn->value;
			this->line = ttn->line;
			this->type = ttn->type;
			this->additionalType = ttn->additionalType;
			this->isReference = ttn->isReference;
			this->isPointer = ttn->isPointer;
			this->isUnsigned = ttn->isUnsigned;
			this->parent = ttn->parent;
			this->i = ttn->i;

			if ( withChildren )
				for ( const TokenTreeNode* child : ttn->children )
					this->addChild ( new TokenTreeNode ( child ) );
		}

		~TokenTreeNode ()
		{
			for ( const auto* child : this->children )
				delete child;

			this->children.clear ();
		}

		bool operator== ( const TokenTreeNode* ttn ) const { return this->i == ttn->i && this->line == ttn->line && this->additionalType == ttn->additionalType && this->type == ttn->type && this->value == ttn->value && this->parent == ttn->parent && this->children == ttn->children; }

		bool operator== ( const Token& token ) const { return this->value == token.value && this->type == token.type && this->additionalType == token.additionalType && this->line == token.line; }

		void setToken ( const Token& token )
		{
			this->value = token.value;
			this->line = token.line;
			this->type = token.type;
			this->additionalType = token.additionalType;
		}

		void addChild ( TokenTreeNode* child, const bool front = false )
		{
			if ( child != nullptr && child->type != Line_End )
			{
				child->parent = this;

				if ( front )
					this->children.push_front ( child );

				else
					this->children.push_back ( child );

				for ( long long j = 0; j < this->children.size (); j++ )
					this->children[j]->i = j;
			}
		}

		void addChild ( TokenTreeNode* child, const long long i )
		{
			if ( child != nullptr && child->type != Line_End )
			{
				child->parent = this;

				this->children.insert ( this->children.begin () + i, child );

				for ( long long j = 0; j < this->children.size (); j++ )
					this->children[j]->i = j;
			}
		}

		void setChild ( TokenTreeNode* child, const long long i )
		{
			if ( i >= this->children.size () && i >= 0 )
				throw std::runtime_error ( "Out of bounds!" );

			if ( child != nullptr && child->type != Line_End && i < this->children.size () )
			{
				child->parent = this;

				this->children[i] = child;
			}
		}

		void removeChild ( long long i )
		{
			if ( i >= static_cast<long long> (this->children.size ()) && i >= 0 )
				throw std::runtime_error ( "Out of bounds!" );

			if ( i < 0 )
				i = static_cast<long long> (this->children.size () + i);

			this->children.erase ( this->children.begin () + i );

			for ( long long j = 0; j < this->children.size (); j++ )
				if ( this->children[j] != nullptr )
					this->children[j]->i = j;
		}

		void deleteChild ( long long i )
		{
			if ( i >= static_cast<long long> (this->children.size ()) && i >= 0 )
				throw std::runtime_error ( "Out of bounds!" );

			if ( i < 0 )
				i = static_cast<long long> (this->children.size () + i);

			delete this->children[i];
			this->children[i] = nullptr;

			for ( long long j = 0; j < this->children.size (); j++ )
				if ( this->children[j] != nullptr )
					this->children[j]->i = j;
		}

		TokenTreeNode* removeAndDelete ( const long long i )
		{
			this->deleteChild ( i );
			this->removeChild ( i );

			return nullptr;
		}

		[[nodiscard]] bool inBody () const { return inBody ( this ); }

		static bool inBody ( const TokenTreeNode* ttn )
		{
			if ( ttn == nullptr || ttn->parent == nullptr )
				return false;

			if ( ttn->parent->is ( Loop, Condition ) )
				return true;

			return inBody ( ttn->parent );
		}

		/*
			This function returns the node as string.
			@return The node as string.
		*/
		[[nodiscard]] std::string ToString () const { return std::to_string ( this->type ) + "(" + this->value + ")"; }

		void printTree () { this->printTree ( this ); }

		void printTree ( const TokenTreeNode* node, const size_t level = 0 )
		{
			if ( node == nullptr )
				return;

			std::cout << std::string ( level, '\t' ) << stringTypes.at ( node->type ) + ": " << node->value;

			if ( node->additionalType != Void )
				std::cout << "\t[ " + variableStringTypes.at ( node->additionalType ) + " ]";

			std::cout << std::endl;

			for ( size_t i = 0; i < node->children.size (); i++ )
			{
				this->printTree ( node->children[i], level + 1 );

				if ( i == node->children.size () - 1 )
					std::cout << std::endl;
			}
		}
};
