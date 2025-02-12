#include "Synthesizer.h"
#include "parser.h"
#include <ranges>
size_t Synthesizer::offset = 0;
size_t Synthesizer::bodyCount = 0;

BodiesHandler Synthesizer::bodies;
std::map<TokenType, std::function<TokenTreeNode* ( TokenTreeNode* )>> Synthesizer::heatmap { { Assignment, []( TokenTreeNode* ttn ) { return handleVariableAssignment ( ttn ); } }, { Function_Definition, []( TokenTreeNode* ttn ) { return handleFunctionDefinition ( ttn ); } }, { Function_Call, []( TokenTreeNode* ttn ) { return handleCall ( ttn ); } }, { Loop, []( TokenTreeNode* ttn ) { return handleLoop ( ttn ); } }, { Term, []( TokenTreeNode* ttn ) { return handleTermCondition ( ttn ); } }, { Close_Body, []( TokenTreeNode* ttn ) { return handleCloseBody ( ttn ); } }, { Keyword, []( TokenTreeNode* ttn ) { return handleKeyword ( ttn ); } } };

std::string Synthesizer::synthesize ( TokenTreeNode* root )
{
	generateOutput ( root );
	std::string output = ".global _main\n";

	output += "\n";

	output += bodies.str ();

	return output;
}

void Synthesizer::generateOutput ( TokenTreeNode* ttn )
{
	std::string res;

	if ( ttn == nullptr )
		return;

	if ( heatmap.contains ( ttn->type ) )
		ttn = heatmap[ttn->type] ( ttn );

	if ( ttn == nullptr )
		return;

	for ( TokenTreeNode* child : ttn->children )
		if ( child != nullptr )
			generateOutput ( child );
}

std::pair<size_t, bool> Synthesizer::getVariableOffset ( const std::string& varName )
{
	for ( const auto& funcInfo : functions | std::views::values )
		if ( funcInfo.variables.contains ( varName ) )
			return std::make_pair ( funcInfo.variables.at ( varName ).offset, true );

	throw std::runtime_error ( "Couldn't find variable offset for " + varName );
}

std::string Synthesizer::getVariableOffsetStr ( const std::string& varName ) { return std::to_string ( getVariableOffset ( varName ).first ); }

void Synthesizer::addToCurrentBody ( const std::string& str )
{
	if ( bodies.isLastEmpty () )
		addToBody ( "$Globals", str );

	else
		addToBody ( bodies.lastBody (), str );
}

std::string Synthesizer::getTokenAsm ( const TokenTreeNode* ttn )
{
	switch ( ttn->type )
	{
		case Variable_Definition:
		case Variable: return asmPtr.at ( ttn->additionalType ) + " [EBP - " + getVariableOffsetStr ( ttn->value ) + "]";

		case Function_Definition: return "_" + ttn->value.substr ( ttn->value.find ( ' ' ) + 1 );

		case Value: return ttn->value;

		case Comparison: return comparisons.at ( ttn->value );

		default: break;
	}

	throw std::runtime_error ( "The current token isn't comparison!" );
}

size_t Synthesizer::getCurrentFunctionOffset ( const TokenTreeNode* ttn )
{
	while ( ttn != nullptr && ttn->type != Function_Definition )
		ttn = ttn->parent;

	if ( ttn != nullptr )
		return functions.at ( ttn->value ).currentOffset;

	throw std::runtime_error ( "The function does not exists!" );
}

TokenTreeNode* Synthesizer::handleFunctionDefinition ( TokenTreeNode* ttn )
{
	const std::string name = "_" + ttn->value.substr ( ttn->value.find ( ' ' ) + 1 );
	bodies.pushLastBack ( name );

	bodies[name] += "\tMOV EBP, ESP\n\tSUB ESP, " + std::to_string ( functions.at ( ttn->value ).currentOffset ) + "\n\n";

	return ttn;
}

TokenTreeNode* Synthesizer::handleCall ( TokenTreeNode* ttn )
{
	const std::deque<TokenTreeNode*> arguments = functions.at ( ttn->value ).start->children[0]->children;
	std::deque<std::string> varNames;

	for ( const TokenTreeNode* argument : arguments )
		if ( argument->is ( Variable_Definition ) )
			varNames.push_back ( argument->value );

	std::string str;

	for ( const TokenTreeNode* child : ttn->children[0]->children )
	{
		str = "\tPUSH ";

		if ( child->is ( Variable ) )
			str += getVariableOffsetStr ( child->value );

		else if ( child->is ( Value ) )
			str += child->value;

		else if ( child->is ( Function_Call ) )
			str += asmPtr.at ( functions.at ( child->value ).rType ) + " [EBP - " + getVariableOffsetStr ( varNames[child->i] ) + "]";

		addToCurrentBody ( str + "\n" );
	}

	str = "\tCALL _" + ttn->value + "\n\n";
	addToCurrentBody ( str );

	return ttn;
}

TokenTreeNode* Synthesizer::handleVariableAssignment ( TokenTreeNode* ttn )
{
	if ( ttn->children.size () != 2 )
		throw std::runtime_error ( "An Assignment Token must have 2 children!" );

	std::string str;

	if ( ttn->children[1]->is ( LogOP ) )
		handleOrAnd ( ttn, ttn->children[1]->is ( "&&" ) );

	else if ( Helper::vectorFind ( { MathOP, BitOP }, ttn->children[1]->type ) )
		ttn = handleMath ( ttn );

	else if ( ttn->children[1]->is ( Comparison ) )
		handleComparison ( ttn );

	else if ( ttn->children[1]->is ( Variable ) )
	{
		str = "\tMOV EAX, " + getTokenAsm ( ttn->children[1] ) + "\n";
		str += "\tMOV " + getTokenAsm ( ttn->children[0] ) + ", EAX\n\n";
		addToCurrentBody ( str );
	}

	else if ( ttn->children[1]->is ( Value ) )
	{
		str += "\tMOV " + getTokenAsm ( ttn->children[0] ) + ", " + getTokenAsm ( ttn->children[1] ) + "\n\n";
		addToCurrentBody ( str );
	}

	else if ( ttn->children[1]->is ( Function_Call ) )
	{
		handleCall ( ttn->children[1] );

		str += "\tMOV " + getTokenAsm ( ttn->children[0] ) + ", EAX\n\n";
		addToCurrentBody ( str );
		ttn->removeAndDelete ( 1 );

		return nullptr;
	}

	return ttn;
}

void Synthesizer::handleAddSub ( const TokenTreeNode* ttn )
{
	const std::string command = ttn->children[1]->value == "+" ? "ADD" : "SUB";
	addToCurrentBody ( "\t" + command + " EAX, EBX\n" );
}

void Synthesizer::handleMulDiv ( const TokenTreeNode* ttn )
{
	const std::string command = ttn->children[1]->value == "*" ? "IMUL" : "IDIV";

	std::string str = "\tCDQ\n";
	str += "\t" + command + " EAX, EBX\n";
	addToCurrentBody ( str );
}

void Synthesizer::handleModulo ( TokenTreeNode* ttn )
{
	std::string str = "\tCDQ\n";
	str += "\tIDIV EBX\n";
	str += "\tMOV EAX, EDX\n";
	addToCurrentBody ( str );
}

void Synthesizer::handleBitwise ( const TokenTreeNode* ttn )
{
	if ( math.contains ( ttn->value ) )
		addToCurrentBody ( "\t" + math.at ( ttn->value ) + " EAX, EBX\n" );

	else
		throw std::runtime_error ( "\"" + ttn->value + "\" is not a bitwise operator!" );
}

std::string Synthesizer::handleMathOpFloat ( const TokenTreeNode* ttn )
{
	if ( fmath.contains ( ttn->value ) )
		return fmath.at ( ttn->value );

	throw std::runtime_error ( "The current Token is not a floated math operator!" );
}

void Synthesizer::handleFloatOp ( const TokenTreeNode* ttn )
{
	std::string str = "\tFLD DWORD PTR " + getTokenAsm ( ttn->children[1]->children[0] ) + "\n";
	str += "\t" + handleMathOpFloat ( ttn->children[1] ) + "DWORD PTR " + getTokenAsm ( ttn->children[1]->children[1] ) + "\n";
	str += "\tFSTP DWORD PTR " + getTokenAsm ( ttn->children[0] ) + "\n\n";
	addToCurrentBody ( str );
}

TokenTreeNode* Synthesizer::handleMath ( TokenTreeNode* ttn )
{
	if ( ttn->children[1]->children[0]->additionalType == Float )
	{
		handleFloatOp ( ttn );
		return ttn;
	}

	std::string str = "\tMOV EAX, " + getTokenAsm ( ttn->children[1]->children[0] ) += "\n";
	str += "\tMOV EBX, " + getTokenAsm ( ttn->children[1]->children[1] ) += "\n";
	addToCurrentBody ( str );

	if ( ttn->children[1]->is ( "*", "/", "%" ) )
		addToCurrentBody ( "\tCDQ\n" );

	if ( !ttn->children[1]->is ( "%" ) )
		addToCurrentBody ( "\t" + math.at ( ttn->children[1]->value ) + " EAX, EBX\n" );

	else
		addToCurrentBody ( "\tMOV EAX, EDX\n" );

	str = "\tMOV " + getTokenAsm ( ttn->children[0] ) += ", EAX\n\n";
	ttn->parent->removeAndDelete ( ttn->i );
	addToCurrentBody ( str );

	return nullptr;
}

void Synthesizer::handleOrAnd ( const TokenTreeNode* ttn, const bool isAnd )
{
	std::string str;
	str += "\tMOV eax, " + getTokenAsm ( ttn->children[1]->children[0] ) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tSETNZ AL\n\n";
	str += "\tMOV eax, " + getTokenAsm ( ttn->children[1]->children[1] ) + "\n";
	str += "\tCMP EBX, 0\n";
	str += "\tSETNZ BL\n\n";

	if ( isAnd )
		str += "\tAND AL, BL\n";

	else
		str += "\tOR AL, BL\n";

	str += "\tMOVZX EAX, AL\n\n";
	str += "\tMOV " + getTokenAsm ( ttn->children[0] ) + ", EAX\n\n";
	addToCurrentBody ( str );
}

void Synthesizer::handleComparison ( const TokenTreeNode* ttn )
{
	std::string str;
	str += "\tMOV EAX, " + getTokenAsm ( ttn->children[1]->children[0] ) + "\n";
	str += "\tCMP EAX, " + getTokenAsm ( ttn->children[1]->children[1] ) + "\n";
	str += "\tSET" + getTokenAsm ( ttn->children[1] ).substr ( 1 ) + " AL\n";
	str += "\tMOVZX EAX, AL\n";
	str += "\tMOV " + getTokenAsm ( ttn->children[0] ) + ", EAX\n\n";
	addToCurrentBody ( str );
}

TokenTreeNode* Synthesizer::handleCloseBody ( TokenTreeNode* ttn )
{
	if ( ttn->parent->parent != nullptr && ttn->parent->parent->is ( Function_Definition ) && ttn->parent->children.back () == ttn && ttn->parent->children.size () != 1 && !ttn->parent->children.at ( ttn->i - 1 )->is ( "return" ) )
	{
		addToCurrentBody ( "\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n\n" );
		bodies.popLastBack ();
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleKeyword ( TokenTreeNode* ttn )
{
	if ( ttn->is ( "return" ) )
	{
		std::string res = "\tMOV EAX, " + getTokenAsm ( ttn->children[0] ) + "\n";
		res += "\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n\n";
		addToCurrentBody ( res );
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleLoopFor ( const TokenTreeNode* ttn )
{
	const std::string name = getBodyName ();

	for ( TokenTreeNode* child : ttn->children[0]->children )
		generateOutput ( child );

	addToCurrentBody ( "\tJMP " + name + "_LOOP\n" );
	bodies.pushLastBack ( name + "_LOOP" );

	handleTermLoop ( ttn->children[1], name + "_LOOP" );

	for ( TokenTreeNode* child : ttn->children[2]->children )
		generateOutput ( child );

	for ( TokenTreeNode* child : ttn->children[1]->children )
		generateOutput ( child );

	addToCurrentBody ( "\tJMP " + name + "_LOOP\n" );
	bodies.pushLastBack ( name + "_LOOP_FINAL" );

	ttn->parent->removeAndDelete ( ttn->i );
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopWhile ( TokenTreeNode* ttn )
{
	const std::string name = getBodyName ();

	addToCurrentBody ( "\tJMP " + name + "_LOOP\n" );
	bodies.pushLastBack ( name + "_LOOP" );

	auto* term = new TokenTreeNode ( ttn->children[0] );
	ttn->addChild ( term, static_cast<long long> (1) );
	handleTermLoop ( term, name + "_LOOP" );

	for ( TokenTreeNode* child : ttn->children[1]->children )
		generateOutput ( child );

	addToCurrentBody ( "\tJMP " + name + "_LOOP\n" );
	bodies.pushLastBack ( name + "_LOOP_FINAL" );

	ttn->parent->removeAndDelete ( ttn->i );
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopDoWhile ( const TokenTreeNode* ttn )
{
	const std::string name = getBodyName ();

	bodies.addToCurrentBody ( "\tJMP " + name + "_LOOP\n" );
	bodies.pushLastBack ( name + "_LOOP" );

	for ( TokenTreeNode* child : ttn->children[1]->children )
		generateOutput ( child );

	handleTermLoop ( ttn->children[0], name + "_LOOP" );

	bodies.pushLastBack ( name + "_LOOP_FINAL" );

	ttn->parent->removeAndDelete ( ttn->i );
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoop ( TokenTreeNode* ttn )
{
	if ( ttn->value == "for" )
		ttn = handleLoopFor ( ttn );

	else if ( ttn->value == "while" )
	{
		if ( ttn->additionalType == Do_While )
			ttn = handleLoopDoWhile ( ttn );

		else
			ttn = handleLoopWhile ( ttn );
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleTermCondition ( TokenTreeNode* ttn )
{
	if ( !ttn->is ( Term ) )
		throw std::runtime_error ( "To handle a Term a Term Token must be passed!" );

	if ( ttn->children.size () < 2 )
		throw std::runtime_error ( "Term Token must have 2 children!" );

	const std::string name = getBodyName ();

	for ( auto* child : ttn->children[0]->children )
		generateOutput ( child );

	std::string str = "\tMOV EAX, " + getTokenAsm ( ttn->children[0]->children.back ()->children[0] ) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJNZ " + name + "\n";

	long long i = ttn->parent->i;
	if ( i < ttn->parent->parent->children.size () && Helper::vectorFind ( { "else if", "else" }, ttn->parent->parent->children[i + 1]->value ) )
		str += "\tJMP " + name + "_ELSE\n\n";

	else
		str += "\tJMP " + name + "_FINAL\n\n";

	addToCurrentBody ( str );
	bodies.pushLastBack ( name );

	for ( const auto* child : ttn->children )
		ttn->removeAndDelete ( child->i );

	for ( TokenTreeNode* child : ttn->parent->children[1]->children )
		generateOutput ( child );

	for ( long long j = 0; j < ttn->parent->children[1]->children.size (); j++ )
		ttn->parent->children[1]->removeAndDelete ( j );

	i = ttn->parent->i;
	if ( i < ttn->parent->parent->children.size () && Helper::vectorFind ( { "else if", "else" }, ttn->parent->parent->children[i + 1]->value ) )
	{
		addToCurrentBody ( "\tJMP " + name + "_FINAL\n" );
		bodies.pushLastBack ( name + "_ELSE" );

		generateOutput ( ttn->parent->parent->children[i + 1] );

		ttn->parent->parent->removeAndDelete ( i + 1 );

		addToCurrentBody ( "\tJMP " + name + "_FINAL\n" );
		bodies.pushLastBack ( name + "_FINAL" );
	}

	else
	{
		addToCurrentBody ( "\tJMP " + name + "_FINAL\n" );
		bodies.pushLastBack ( name + "_FINAL" );
	}

	ttn->parent->removeAndDelete ( ttn->i );

	return nullptr;
}

void Synthesizer::handleTermLoop ( const TokenTreeNode* ttn, const std::string& targetName )
{
	if ( !ttn->is ( Term ) )
		throw std::runtime_error ( "To handle a Term a Term Token must be passed!" );

	if ( ttn->children.size () < 2 )
		throw std::runtime_error ( "Term Token must have 2 children!" );

	for ( TokenTreeNode* child : ttn->children[0]->children )
		generateOutput ( child );

	std::string name = bodies.lastBody ();
	if ( !targetName.empty () )
		name = targetName;

	std::string str = "\tMOV EAX, " + getTokenAsm ( ttn->children[1] ) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJZ " + name + "_FINAL\n\n";

	addToCurrentBody ( str );
	bodies.pushLastBack ( name );

	ttn->parent->removeAndDelete ( ttn->i );
}
