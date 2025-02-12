#include "Parser.h"
#include "Lexer.h"

#include <ranges>
size_t Parser::tempVars = 0;

TokenTreeNode* Parser::root = new TokenTreeNode ( Token ( "root", 0 ) );
TokenTreeNode* Parser::currentParent = root;
TokenTreeNode* Parser::currentAction;
std::map<TokenType, std::function<void ( size_t& )>> Parser::heatmap = { { Keyword, []( size_t& i ) { handleKeyword ( i ); } }, { Open_Body, []( const size_t& i ) { handlePBC ( i ); } }, { Close_Body, []( const size_t& i ) { handlePBC ( i ); } }, { Open_Bracket, []( const size_t& i ) { handlePBC ( i ); } }, { Close_Bracket, []( const size_t& i ) { handlePBC ( i ); } }, { Open_Parentheses, []( const size_t& i ) { handlePBC ( i ); } }, { Close_Parentheses, []( const size_t& i ) { handlePBC ( i ); } }, { Ternary_Condition, []( size_t& i ) { handleTernary ( i ); } }, { Variable_Definition, []( const size_t& i ) { handleVariableDefinition ( i ); } }, { Function_Definition, []( size_t& i ) { handleFunctionDefinition ( i ); } }, { Function_Call, []( size_t& i ) { handleCall ( i ); } }, { LogOP, []( const size_t& i ) { handleLogicalOperand ( i ); } }, { BitOP, []( size_t& i ) { handleBitMathOperator ( i ); } }, { MathOP, []( size_t& i ) { handleBitMathOperator ( i ); } }, { Comparison, []( size_t& i ) { handleComparison ( i ); } }, { Assignment, []( size_t& i ) { handleAssignment ( i ); } }, { Condition, []( size_t& i ) { handleCondition ( i ); } }, { Loop, []( size_t& i ) { handleLoop ( i ); } } };

TokenTreeNode* Parser::parse ()
{
	generateAST ();
	finalCorrections ();
	return root;
}

size_t Parser::generateAST ( size_t from, size_t to )
{
	size_t i = 0;

	if ( i > tokens.size () )
		throw std::runtime_error ( "Max size is: " + tokens.size () );

	for ( i = from; i < to; i++ )
	{
		if ( currentParent == nullptr )
			break;

		if ( tokens[i].is ( Variable ) && currentFunctionHasVariable ( tokens[i].value ) )
			tokens[i].additionalType = currentFunctionGetVariableType ( tokens[i].value );

		if ( heatmap.contains ( tokens[i].type ) )
			heatmap[tokens[i].type] ( i );

		else
		{
			auto* child = new TokenTreeNode ( tokens[i] );
			currentParent->addChild ( child );
		}
	}

	return i;
}

std::string Parser::getCurrentFunction ( TokenTreeNode* tempParent )
{
	while ( tempParent != nullptr && !tempParent->is ( Function_Definition ) )
		tempParent = tempParent->parent;

	if ( tempParent == nullptr )
		return "";

	return tempParent->value;
}

bool Parser::functionHasVariable ( const std::string& funcName, const std::string& varName )
{
	if ( !functions.contains ( funcName ) )
		return false;

	return functions.at ( funcName ).hasVariable ( varName );
}

VariableType Parser::getVariableType ( const std::string& funcName, const std::string& varName )
{
	if ( !functions.contains ( funcName ) )
		return UnknownType;

	if ( !functions.at ( funcName ).variables.contains ( varName ) )
		return UnknownType;

	return functions.at ( funcName ).variables.at ( varName ).additionalType;
}

bool Parser::currentFunctionHasVariable ( const std::string& varName ) { return functionHasVariable ( getCurrentFunction (), varName ); }

VariableType Parser::currentFunctionGetVariableType ( const std::string& varName ) { return getVariableType ( getCurrentFunction (), varName ); }

void Parser::setVariableType ( const std::string& funcName, const std::string& varName, VariableType additionalType )
{
	if ( !functions.contains ( funcName ) )
		return;

	const bool existed = functions.at ( funcName ).variables.contains ( varName );

	functions[funcName].variables[varName] = VariableInfo ( functions.at ( funcName ).currentOffset, additionalType );

	if ( !existed )
		functions.at ( funcName ).currentOffset += typeByteSize.at ( additionalType );
}

void Parser::currentFunctionSetVariableType ( const std::string& varName, VariableType additionalType )
{
	std::string currentFunction = getCurrentFunction ();

	if ( !functions.contains ( currentFunction ) )
		return;

	setVariableType ( currentFunction, varName, additionalType );
}

void Parser::removeVariable ( const std::string& funcName, const std::string& varName )
{
	if ( !functionHasVariable ( funcName, varName ) )
		return;

	functions[funcName].variables.erase ( varName );
}

void Parser::currentFunctionRemoveVariable ( const std::string& varName )
{
	if ( !currentFunctionHasVariable ( varName ) )
		return;

	removeVariable ( getCurrentFunction (), varName );
}

void Parser::handleParentheses ( size_t& i, bool hasOpen )
{
	if ( !tokens[i].is ( Open_Parentheses ) && hasOpen )
		throw std::runtime_error ( "Cannot handle parentheses without parentheses!" );

	size_t counter = 1;

	size_t j = 0;
	for ( j = i + 1; j < tokens.size () && counter != 0; j++ )
	{
		if ( tokens[j].is ( Open_Parentheses ) )
			counter++;

		else if ( tokens[j].is ( Close_Parentheses ) )
			counter--;
	}

	if ( counter != 0 )
		throw std::runtime_error ( "No close parentheses were found!" );

	if ( !hasOpen )
		j--;

	i = generateAST ( i, j );
}

void Parser::handlePBC ( const size_t& i )
{
	auto* child = new TokenTreeNode ( tokens[i] );

	if ( tokens[i].is ( Close_Body, Close_Bracket, Close_Parentheses ) )
	{
		while ( !currentParent->is ( Ternary ) && ( tokens[i].is ( Close_Body ) && !currentParent->is ( Open_Body ) || tokens[i].is ( Close_Bracket ) && !currentParent->is ( Open_Bracket ) || tokens[i].is ( Close_Parentheses ) && !currentParent->is ( Open_Parentheses ) ) && !currentParent->is ( Innitializer, Term, Action ) )
		{
			currentParent = currentParent->parent;

			if ( currentParent == nullptr )
				throw std::runtime_error ( "This is nullptr!" );
		}

		currentParent->addChild ( child );
	}

	else
		currentParent->addChild ( child );

	if ( tokens[i].is ( Open_Body, Open_Bracket, Open_Parentheses ) )
		currentParent = child;

	else
	{
		currentParent = currentParent->parent;

		if ( currentParent->is ( Condition, Loop, LogOP, MathOP, BitOP ) )
			currentParent = currentParent->parent;
	}

	if ( tokens[i].is ( Close_Body ) && currentParent->is ( Function_Definition ) )
		currentParent = currentParent->parent;
}

void Parser::handleArguments ( size_t& i )
{
	if ( !currentParent->is ( Function_Definition, Function_Call ) )
		throw std::runtime_error ( "Cannot handle arguments without function definition or call as parent!" );

	auto* arguments = new TokenTreeNode ( Token ( "", tokens[i].line, Arguments ) );
	currentParent->addChild ( arguments );
	currentParent = arguments;

	handleParentheses ( i );

	currentParent = arguments->parent;

	if ( arguments->children.empty () )
		arguments->parent->removeAndDelete ( arguments->i );
}

void Parser::handleVariableDefinition ( const size_t& i )
{
	if ( !tokens[i].is ( Variable_Definition ) )
		throw std::runtime_error ( "Cannot handle variable definition without a variable definition!" );
	currentFunctionSetVariableType ( tokens[i].value, tokens[i].additionalType );

	auto* child = new TokenTreeNode ( tokens[i] );
	currentParent->addChild ( child );
}

void Parser::handleFunctionDefinition ( size_t& i )
{
	if ( !tokens[i].is ( Function_Definition ) )
		throw std::runtime_error ( "Cannot handle function definition without a function definition!" );

	auto* child = new TokenTreeNode ( tokens[i] );
	currentParent->addChild ( child );

	const FunctionInfo info ( true, tokens[i].line, tokens[i].additionalType, child );
	functions[tokens[i].value] = info;
	currentParent = child;

	for ( ; i < tokens.size (); i++ )
		if ( tokens[i].is ( Open_Parentheses ) )
			break;

	handleArguments ( i );

	i--;
}

void Parser::handleAssignmentWithOperator ( const size_t& i, TokenTreeNode* temp )
{
	if ( !tokens[i].is ( Assignment ) )
		throw std::runtime_error ( "Cannot handle assignment without assignment!" );

	Token tn ( currentParent->value, currentParent->line, currentParent->type, currentParent->additionalType );
	tn.value.pop_back ();
	tn.type = Lexer::getTokenType ( tn );
	currentParent->setToken ( Token ( "=", currentParent->line, Assignment ) );

	temp = new TokenTreeNode ( tn );
	temp->addChild ( new TokenTreeNode ( currentParent->children.front () ) );
	temp->addChild ( currentParent->children.back () );
	currentParent->setChild ( temp, 1 );
}

void Parser::handleAssignment ( size_t& i )
{
	if ( !tokens[i].is ( Assignment ) )
		throw std::runtime_error ( "Cannot handle assignment without assignment!" );

	if ( currentParent->children.empty () )
		throw std::runtime_error ( "Assignment must be to a Variable!" );

	if ( !currentParent->children.back ()->is ( Variable, Variable_Definition ) )
		throw std::runtime_error ( "Assignment must be to a Value, Variable or a Function Call return!" );

	TokenTreeNode* lastParent = currentParent;

	TokenTreeNode* temp = currentParent->children.back ();
	currentParent->children.pop_back ();

	auto* child = new TokenTreeNode ( tokens[i] );
	currentParent->addChild ( child );
	child->addChild ( temp );

	currentParent = child;

	size_t j = i + 1;
	while ( j < tokens.size () && Helper::vectorFind ( { MathOP, BitOP, LogOP, Value, Variable, Open_Parentheses, Close_Parentheses, Function_Call, Ternary_Condition, Ternary_Dividor, Comparison }, tokens[j].type ) )
		j++;

	if ( tokens[j].is ( Open_Body ) )
		j--;

	const size_t before = i + 1;
	i = generateAST ( i + 1, j + 1 ) - 1;

	if ( tokens[i + 1].is ( Line_End ) )
		i++;

	for ( size_t k = before; k < j + 1; k++ )
	{
		if ( tokens[k].is ( Ternary_Condition ) )
		{
			currentParent = lastParent;
			return;
		}
	}

	currentParent = child;

	if ( Helper::vectorFind ( assignmentOperators, currentParent->value, 1 ) )
		handleAssignmentWithOperator ( i, temp );

	currentParent = child->parent;
	i--;
}

void Parser::handleBitMathOperator ( size_t& i )
{
	if ( !tokens[i].is ( bitwiseOperators ) && !tokens[i].is ( arithmeticOperators ) )
		throw std::runtime_error ( "Cannot handle operator without an operator!" );

	const bool inPar = currentParent->is ( Open_Parentheses );
	size_t j = 0;
	for ( j = i + 1; j < tokens.size (); j++ )
		if ( !tokens[j].is ( Value, Variable, Variable_Definition, Function_Call, Open_Parentheses, Close_Parentheses ) )
			break;

	TokenTreeNode* temp = currentParent->children.back ();
	currentParent->children.pop_back ();

	auto* child = new TokenTreeNode ( tokens[i] );
	child->addChild ( temp );
	currentParent->addChild ( child );
	currentParent = child;

	i = generateAST ( i + 1, j ) - 1;

	if ( !inPar )
		currentParent = child->parent;
}

void Parser::handleCall ( size_t& i )
{
	if ( !tokens[i].is ( Function_Call ) )
		throw std::runtime_error ( "Cannot handle call without a call!" );

	auto* child = new TokenTreeNode ( Token ( tokens[i].value, tokens[i].line, Function_Call ) );
	currentParent->addChild ( child );
	currentParent = child;

	child = new TokenTreeNode ( Token ( "", tokens[i].line, Arguments ) );
	currentParent->addChild ( child );
	currentParent = child;

	i += 2;

	handleParentheses ( i, false );

	currentParent = child->parent->parent;

	if ( child->children.empty () )
		child->parent->removeAndDelete ( child->i );
}

void Parser::handleReturn ( size_t& i )
{
	if ( !tokens[i].is ( "return" ) )
		throw std::runtime_error ( "Must be return!" );

	bool notRegular = false;

	size_t j = 0;
	for ( j = i + 1; j < tokens.size (); j++ )
		if ( tokens[j].is ( Line_End ) )
			break;

	j++;

	for ( size_t k = i + 1; k < j; k++ )
	{
		if ( tokens[k].is ( Line_End ) )
			break;

		if ( !tokens[k].is ( Value, Variable, Variable_Definition ) )
			notRegular = true;
	}

	if ( notRegular )
	{
		TokenTreeNode* lastParent = currentParent;
		VariableType additionalType = UnknownType;

		for ( size_t k = i + 1; k < j; k++ )
			if ( tokens[k].is ( Value, Variable, Variable_Definition, Function_Call ) )
				additionalType = tokens[k].additionalType;

		const std::string name = getCurrentFunction () + "$$temp" + std::to_string ( tempVars++ );
		currentFunctionSetVariableType ( name, additionalType );

		auto* assignment = new TokenTreeNode ( Token ( "=", tokens[i].line, Assignment ) );
		assignment->addChild ( new TokenTreeNode ( Token ( name, tokens[i].line, Variable_Definition ) ) );
		currentParent->addChild ( assignment );
		currentParent = assignment;

		i = generateAST ( i + 1, j ) - 2;

		currentParent = lastParent;
		currentParent->addChild ( new TokenTreeNode ( Token ( "return", tokens[i].line, Keyword ) ) );
		currentParent->children.back ()->addChild ( new TokenTreeNode ( Token ( name, tokens[i].line, Variable, additionalType ) ) );
	}

	else
	{
		TokenTreeNode* lastParent = currentParent;

		currentParent->addChild ( new TokenTreeNode ( Token ( "return", tokens[i].line, Keyword ) ) );
		currentParent = currentParent->children.back ();
		i = generateAST ( i + 1, j ) - 1;

		currentParent = lastParent;
	}
}

void Parser::handleKeyword ( size_t& i )
{
	if ( tokens[i].is ( "return" ) )
		handleReturn ( i );

	else
	{
		currentParent->addChild ( new TokenTreeNode ( tokens[i] ) );
		currentParent = currentParent->children.back ();
	}
}

void Parser::handleComparison ( size_t& i )
{
	if ( !tokens[i].is ( Comparison ) )
		throw std::runtime_error ( "Cannot handle comparison without comparison!" );

	TokenTreeNode* parent = currentParent;
	auto* child = new TokenTreeNode ( tokens[i] );
	TokenTreeNode* before = parent->children.back ();

	parent->children.pop_back ();
	child->addChild ( before );

	parent->addChild ( child );

	currentParent = child;

	size_t j = i + 1;
	while ( j < tokens.size () && Helper::vectorFind ( { MathOP, BitOP, Variable, Value, Variable }, tokens[j].type ) )
		j++;

	i = generateAST ( i + 1, j ) - 1;

	currentParent = parent;
}

void Parser::handleLogicalOperand ( const size_t& i )
{
	if ( !tokens[i].is ( "||", "&&" ) )
		throw std::runtime_error ( "Cannot handle logical operand without logical operand!" );

	while ( !currentParent->is ( Term, Open_Body, Open_Parentheses, Assignment ) )
		currentParent = currentParent->parent;

	TokenTreeNode* temp = currentParent->children.back ();
	currentParent->children.pop_back ();
	auto* child = new TokenTreeNode ( tokens[i] );
	currentParent->addChild ( child );
	child->addChild ( temp );
	currentParent = child;
}

void Parser::handleCondition ( size_t& i )
{
	if ( !tokens[i].is ( Condition ) )
		throw std::runtime_error ( "Cannot handle condition without condition!" );

	if ( tokens[i].is ( "else" ) )
		return;

	auto* condition = new TokenTreeNode ( tokens[i] );
	currentParent->addChild ( condition );
	currentParent = condition;

	auto* term = new TokenTreeNode ( Token ( "", tokens[i].line, Term ) );
	condition->addChild ( term );
	currentParent = term;

	term->addChild ( new TokenTreeNode ( Token ( "", tokens[i].line, TermAssignment ) ) );

	i += 1;

	handleParentheses ( i );
	currentParent = condition;
	i--;
}

size_t Parser::getTernaryDividor ( const size_t& i )
{
	size_t dividors = 0, j = 0;

	for ( j = i + 1; j < tokens.size (); j++ )
	{
		if ( tokens[j].is ( Ternary_Condition ) )
			dividors--;

		if ( tokens[j].is ( Ternary_Dividor ) )
			dividors++;

		if ( dividors == 1 )
			break;
	}

	if ( j >= tokens.size () )
		throw std::runtime_error ( "Couldn't find ternary dividor which matches your code!" );

	return j;
}

size_t Parser::getTernaryEnd ( size_t dividor )
{
	size_t end = 0, parentheses = 0;
	for ( end = dividor + 1; end < tokens.size (); end++ )
	{
		if ( tokens[end].is ( Open_Parentheses ) )
			parentheses--;

		if ( tokens[end].is ( Close_Parentheses ) )
			parentheses++;

		if ( tokens[end].is ( Line_End ) || tokens[end].is ( "," ) || parentheses == 1 )
			break;
	}

	if ( end >= tokens.size () )
		throw std::runtime_error ( "Could not find the end of the ternary!" );

	if ( tokens[end].is ( "," ) || parentheses == 1 )
		end--;

	end++;

	return end;
}

void Parser::handleCallTernary ( size_t& i, size_t dividor, size_t end )
{
	TokenTreeNode* lastParent = currentParent->parent;
	while ( lastParent->parent != nullptr && !lastParent->parent->is ( Open_Body, Open_Parentheses, Innitializer, Term, TermAssignment, Action ) )
		lastParent = lastParent->parent;

	auto* comparison = new TokenTreeNode ( currentParent->children.back () );
	std::string name = getCurrentFunction () + "$$temp" + std::to_string ( tempVars++ );

	lastParent->parent->removeChild ( lastParent->i );

	TokenTreeNode* arguments = lastParent->children.back ();

	while ( !arguments->is ( Arguments ) )
		arguments = arguments->children.back ();

	arguments->removeAndDelete ( -1 );

	auto* temp = new TokenTreeNode ( Token ( "root", 0 ) );
	currentParent = temp;

	generateAST ( i + 1, dividor );

	auto* value1 = new TokenTreeNode ( currentParent->children.back () );

	while ( !value1->children.empty () )
		value1 = value1->children.back ();

	VariableType additionalType = value1->additionalType;
	currentFunctionSetVariableType ( name, additionalType );
	delete value1;

	currentParent = lastParent->parent;

	while ( !currentParent->is ( Open_Body, Open_Parentheses, Term, TermAssignment, Action, Innitializer ) )
		currentParent = currentParent->parent;

	auto* tempAssignment = new TokenTreeNode ( Token ( "=", tokens[i].line, Assignment ) );
	tempAssignment->addChild ( new TokenTreeNode ( TokenTreeNode ( Token ( name, tokens[i].line, Variable_Definition, additionalType ) ) ) );
	tempAssignment->addChild ( comparison );
	currentParent->addChild ( tempAssignment, lastParent->i );

	currentParent = tempAssignment;

	i = generateAST ( i, end - 1 );

	while ( !currentParent->is ( Open_Body, Open_Parentheses, Term, TermAssignment, Action, Innitializer ) )
		currentParent = currentParent->parent;

	currentParent->addChild ( lastParent );

	arguments->addChild ( new TokenTreeNode ( Token ( name, tokens[i].line, Variable, additionalType ) ) );
	currentParent = arguments;
}

void Parser::handleTernary ( size_t& i )
{
	size_t dividor = getTernaryDividor ( i );
	size_t end = getTernaryEnd ( dividor );

	if ( currentParent->is ( Arguments ) && currentParent->parent->is ( Function_Call ) )
	{
		handleCallTernary ( i, dividor, end );
		return;
	}

	TokenTreeNode* lastParent = currentParent;

	if ( !currentParent->parent->is ( Ternary ) )
		lastParent = currentParent->parent;

	if ( lastParent->is ( Arguments ) && lastParent->parent->is ( Function_Call ) )
		lastParent = currentParent->parent->parent;

	if ( currentParent->is ( Keyword, Assignment ) || currentParent->is ( Open_Parentheses ) && currentParent->parent->is ( Arguments ) )
		currentAction = new TokenTreeNode ( currentParent, currentParent->is ( Assignment ) );

	if ( currentAction->is ( Assignment ) )
		for ( long long j = 1; j < currentAction->children.size (); j++ )
			currentAction->removeAndDelete ( j );

	auto* comparison = new TokenTreeNode ( currentParent->children.back () );
	currentParent->removeAndDelete ( currentParent->children.back ()->i );

	if ( lastParent != currentParent )
		currentParent->parent->removeAndDelete ( currentParent->i );

	currentParent = lastParent;
	auto* condition = new TokenTreeNode ( Token ( "if", tokens[i].line, Condition, Ternary ) );

	currentParent->addChild ( condition );
	currentParent = condition;

	auto* term = new TokenTreeNode ( Token ( "", tokens[i].line, Term ) );
	currentParent->addChild ( term );
	term->addChild ( new TokenTreeNode ( Token ( "", tokens[i].line, TermAssignment ) ) );
	term->addChild ( comparison );

	auto* body = new TokenTreeNode ( Token ( "{", tokens[i].line, Open_Body ) );
	condition->addChild ( body );
	currentParent = body;

	generateAST ( i + 1, dividor );
	TokenTreeNode* value1 = body->children.back ();

	if ( value1->is ( Value, Variable, Variable_Definition, Open_Parentheses, LogOP, BitOP, MathOP, Comparison, Assignment ) )
	{
		body->removeChild ( -1 );

		body->addChild ( new TokenTreeNode ( currentAction ) );
		body->children.back ()->addChild ( value1 );
	}

	body->addChild ( new TokenTreeNode ( Token ( "}", tokens[i].line, Close_Body ) ) );

	currentParent = body->parent->parent;

	condition = new TokenTreeNode ( Token ( "else", tokens[i].line, Condition, Ternary ) );
	currentParent->addChild ( condition );
	currentParent = condition;

	body = new TokenTreeNode ( Token ( "{", tokens[i].line, Open_Body ) );
	condition->addChild ( body );
	currentParent = body;

	generateAST ( dividor + 1, end );

	TokenTreeNode* value2 = body->children.back ();

	if ( value2->is ( Value, Variable, Variable_Definition, Open_Parentheses, LogOP, BitOP, MathOP, Comparison, Assignment ) )
	{
		body->removeChild ( -1 );

		body->addChild ( new TokenTreeNode ( currentAction ) );
		body->children.back ()->addChild ( value2 );
	}

	body->addChild ( new TokenTreeNode ( Token ( "}", tokens[i].line, Close_Body ) ) );

	currentParent = lastParent;
	i = end - 1;
}

size_t Parser::findNextSemicolon ( size_t i )
{
	size_t sem = i;
	while ( sem < tokens.size () && !tokens[sem].is ( Line_End ) )
		sem++;

	if ( sem >= tokens.size () )
		throw std::runtime_error ( "Could not find the next semicolon!" );

	return sem;
}

void Parser::handleFor ( size_t& i )
{
	size_t sem1 = findNextSemicolon ( i );
	size_t sem2 = findNextSemicolon ( sem1 );
	size_t sem3 = findNextSemicolon ( sem2 );

	currentParent->addChild ( new TokenTreeNode ( tokens[i] ) );

	TokenTreeNode* loop = currentParent;

	auto* innitializer = new TokenTreeNode ( Token ( "", currentParent->line, Innitializer ) );
	loop->addChild ( innitializer );
	currentParent = innitializer;

	generateAST ( i + 1, sem1 + 1 );

	auto* term = new TokenTreeNode ( Token ( "", currentParent->line, Term ) );
	loop->addChild ( term );
	currentParent = term;

	term->addChild ( new TokenTreeNode ( Token ( "", tokens[i].line, TermAssignment ) ) );

	generateAST ( sem1 + 1, sem2 + 1 );

	auto* action = new TokenTreeNode ( Token ( "", currentParent->line, Action ) );
	loop->addChild ( action );
	currentParent = action;

	generateAST ( sem2 + 1, sem3 );
	currentParent = loop;

	i = sem3;
}

void Parser::handleWhile ( size_t& i )
{
	size_t end = 0;

	for ( end = i; end < tokens.size (); end++ )
		if ( tokens[end].is ( Close_Parentheses ) && tokens[end + 1].is ( Open_Body ) )
			break;

	currentParent->addChild ( new TokenTreeNode ( tokens[i] ) );

	TokenTreeNode* loop = currentParent;

	auto* term = new TokenTreeNode ( Token ( "", currentParent->line, Term ) );
	loop->addChild ( term );
	currentParent = term;

	term->addChild ( new TokenTreeNode ( Token ( "", tokens[i].line, TermAssignment ) ) );

	i = generateAST ( i + 1, end );
	currentParent = loop;
}

void Parser::handleDoWhile ( size_t& i )
{
	size_t bodies = 0, end = 0;
	for ( end = i + 1; end < tokens.size (); end++ )
	{
		if ( tokens[end].is ( Open_Body ) )
			bodies++;

		else if ( tokens[end].is ( Close_Body ) )
			bodies--;

		if ( bodies == 0 )
			break;
	}

	if ( bodies != 0 )
		throw std::runtime_error ( "Error: No end of body found" );

	const size_t endBody = end;

	for ( end = endBody + 1; end < tokens.size (); end++ )
		if ( tokens[end].is ( Line_End ) && tokens[end - 1].is ( Close_Parentheses ) )
			break;

	const size_t endWhile = end + 1;

	if ( endWhile >= tokens.size () )
		throw std::runtime_error ( "Error: No match line end was found" );

	tokens[endBody + 1].additionalType = Do_While;
	auto* loop = new TokenTreeNode ( Token ( "while", tokens[endBody + 1].line, Loop, Do_While ) );
	currentParent->addChild ( loop );
	currentParent = loop;

	loop->addChild ( new TokenTreeNode ( Token ( "", tokens[endBody + 1].line, Term ) ) );
	currentParent = loop->children.back ();
	currentParent->addChild ( new TokenTreeNode ( Token ( "", tokens[i].line, TermAssignment ) ) );

	end = generateAST ( endBody + 2, endWhile );

	currentParent = loop;
	const size_t from = i + 1;
	generateAST ( from, endBody + 1 );

	i = end - 1;
	currentParent = loop->parent;
	loop->additionalType = Do_While;
}

void Parser::handleLoop ( size_t& i )
{
	if ( tokens[i].is ( "do" ) )
	{
		handleDoWhile ( i );
		return;
	}

	currentParent->addChild ( new TokenTreeNode ( tokens[i] ) );
	currentParent = currentParent->children.back ();

	if ( tokens[i].is ( "for" ) )
		handleFor ( i );

	else if ( tokens[i].is ( "while" ) && !tokens[i].is ( Do_While ) )
		handleWhile ( i );
}

void Parser::finalCorrections ()
{
	correctParentheses ( root );
	removeNoneVariablesArguments ();
	correctOneChildCondition ( root );
	correctOperands ( root );
	for ( const auto& funcInfo : functions | std::views::values )
	{
		for ( const auto& varName : funcInfo.variables | std::views::keys )
		{
			if ( !varName.ends_with ( "$return" ) )
			{
				const size_t pos = varName.rfind ( '$' );
				std::string target = pos != std::string::npos ? varName.substr ( pos + 1 ) : "";
				fixVariables ( root, target, varName );
			}
		}
	}

	correctAssignment ( root );
}

void Parser::correctMathPriorities ( TokenTreeNode* tempParent ) {}

void Parser::correctParentheses ( TokenTreeNode* tempParent )
{
	if ( tempParent == nullptr )
		return;

	for ( TokenTreeNode* child : tempParent->children )
		correctParentheses ( child );

	if ( tempParent->is ( Open_Parentheses ) )
	{
		TokenTreeNode* open = tempParent;

		if ( open->is ( Open_Parentheses ) && !open->children.empty () && open->children.back ()->is ( Close_Parentheses ) && open->parent->is ( Arguments ) )
		{
			TokenTreeNode* parent = open->parent;
			open->removeAndDelete ( -1 );

			for ( const TokenTreeNode* child : open->children )
				parent->addChild ( new TokenTreeNode ( child ) );

			parent->removeChild ( open->i );
		}

		else if ( open->children.size () == 2 || open->children.size () == 1 && !open->children.front ()->is ( Close_Parentheses ) )
		{
			TokenTreeNode* parent = open->parent;
			auto* front = new TokenTreeNode ( open->children.front () );

			const long long i = open->i;

			open->parent->removeAndDelete ( open->i );
			parent->addChild ( front, i );
		}

		else if ( open->children.size () == 1 && open->children.front ()->is ( Close_Parentheses ) || open->children.empty () )
			tempParent->parent->removeAndDelete ( tempParent->i );
	}

	else if ( !tempParent->children.empty () && tempParent->children.back ()->is ( Close_Parentheses ) )
		tempParent->removeAndDelete ( static_cast<long long> (tempParent->children.size () - 1) );
}

void Parser::removeNoneVariablesArguments ()
{
	for ( TokenTreeNode* child : root->children )
	{
		if ( child->is ( Function_Definition ) && functions.at ( child->value ).stage && child->children[0]->is ( Arguments ) )
		{
			for ( const TokenTreeNode* argument : child->children[0]->children )
				if ( !argument->is ( Variable_Definition ) )
					child->children[0]->removeAndDelete ( argument->i );

			if ( child->children[0]->children.empty () )
				child->removeAndDelete ( 0 );
		}
	}
}

void Parser::fixVariables ( TokenTreeNode* tempParent, const std::string& target, const std::string& replace )
{
	for ( TokenTreeNode* child : tempParent->children )
		fixVariables ( child, target, replace );

	if ( tempParent->is ( Variable ) && tempParent->value == target )
		tempParent->value = replace;
}

void Parser::correctOperands ( TokenTreeNode* tempParent )
{
	for ( TokenTreeNode* child : tempParent->children )
		correctOperands ( child );

	if ( Helper::vectorFind ( { LogOP, Comparison }, tempParent->type ) || Helper::vectorFind ( { MathOP, BitOP }, tempParent->type ) && !tempParent->parent->is ( Assignment ) )
	{
		const std::string name = getCurrentFunction ( tempParent ) + "$$temp" + std::to_string ( tempVars++ );

		auto* assignment = new TokenTreeNode ( Token ( "=", tempParent->line, Assignment ) );
		auto* temp = new TokenTreeNode ( Token ( name, tempParent->line, Variable_Definition, Int ) );
		currentFunctionSetVariableType ( name, temp->additionalType );

		TokenTreeNode* parent = tempParent->parent;
		const long long i = tempParent->i;

		assignment->addChild ( temp );
		assignment->addChild ( new TokenTreeNode ( tempParent ) );

		if ( parent->is ( Term ) )
		{
			parent->children[0]->addChild ( assignment );
			parent->removeAndDelete ( tempParent->i );
		}

		else
			parent->setChild ( assignment, i );
	}
}

void Parser::correctAssignment ( TokenTreeNode* tempParent )
{
	if ( tempParent == nullptr )
		return;

	for ( TokenTreeNode* child : tempParent->children )
		correctAssignment ( child );

	if ( !tempParent->is ( Assignment ) || tempParent->parent == nullptr )
		return;

	if ( tempParent->parent->is ( TermAssignment ) && tempParent->is ( Assignment ) && tempParent->i == tempParent->parent->children.size () - 1 )
		tempParent->parent->parent->addChild ( new TokenTreeNode ( Token ( tempParent->children.front ()->value, tempParent->line, Variable, tempParent->children.front ()->additionalType ) ) );

	if ( tempParent->parent->is ( Assignment, LogOP, MathOP, BitOP, Comparison ) )
	{
		TokenTreeNode* body = tempParent->parent->parent;
		TokenTreeNode* before = tempParent->parent;

		while ( body != nullptr && !body->is ( Open_Body, Innitializer, Term, TermAssignment, Action ) )
		{
			before = body;
			body = body->parent;
		}

		if ( body == nullptr )
			throw std::runtime_error ( "Could not fix assignment!" );

		Token tn = Token ( tempParent->children[0]->value, tempParent->line, Variable, tempParent->additionalType );

		auto* assignment = new TokenTreeNode ( tempParent );
		assignment->parent->addChild ( new TokenTreeNode ( tn ), tempParent->i );
		body->addChild ( assignment, before->i );
		tempParent->parent->removeAndDelete ( tempParent->i );
	}

	else if ( tempParent->parent->is ( Term ) )
	{
		TokenTreeNode* assignment = tempParent;

		Token tn = Token ( assignment->children[0]->value, assignment->line, Variable, assignment->additionalType );

		assignment->parent->addChild ( new TokenTreeNode ( tn ) );
		assignment->parent->children[0]->addChild ( new TokenTreeNode ( assignment ) );
		assignment->parent->removeAndDelete ( assignment->i );
	}

	else if ( tempParent->parent->is ( Keyword ) )
	{
		TokenTreeNode* assignment = tempParent;

		Token tn = Token ( assignment->children[0]->value, assignment->line, Variable, assignment->additionalType );

		assignment->parent->addChild ( new TokenTreeNode ( tn ) );
		assignment->parent->parent->addChild ( new TokenTreeNode ( assignment ), assignment->parent->i );
		assignment->parent->removeAndDelete ( assignment->i );
	}
}

void Parser::correctOneChildCondition ( TokenTreeNode* tempParent )
{
	if ( tempParent == nullptr )
		return;

	for ( TokenTreeNode* child : tempParent->children )
		correctOneChildCondition ( child );

	if ( tempParent->is ( LogOP ) && tempParent->children[1]->is ( Value ) )
	{
		TokenTreeNode* temp = tempParent->children.back ();
		tempParent->children.pop_back ();

		auto* child = new TokenTreeNode ( Token ( ">", tempParent->line, Comparison ) );
		child->addChild ( temp );
		child->addChild ( new TokenTreeNode ( Token ( "0", tempParent->line, Value, temp->additionalType ) ) );
		tempParent->addChild ( child );
	}
}

void Parser::changeValuesToBool ( TokenTreeNode* tempParent )
{
	for ( TokenTreeNode* child : tempParent->children )
		changeValuesToBool ( child );

	if ( tempParent->is ( Value ) && tempParent->parent != nullptr && Helper::vectorFind ( { LogOP, BitOP, MathOP }, tempParent->parent->type ) )
		if ( Helper::vectorFind ( { Int, Double, Float, Short, Long, LongLong, LongDouble }, tempParent->additionalType ) )
			std::stoi ( tempParent->value ) > 0 ? tempParent->value = "1" : tempParent->value = "0";
}
