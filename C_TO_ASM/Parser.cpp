#include "Parser.h"
#include "Lexer.h"

size_t Parser::tempVars = 0;
size_t Parser::varCounter = 0;
size_t Parser::funcCounter = 0;

TokenTreeNode* Parser::root = new TokenTreeNode(Token("root", 0));
TokenTreeNode* Parser::currentParent = root;
TokenTreeNode* Parser::currentAction = nullptr;
std::deque<TokenTreeNode*> Parser::lastPBC;

std::map<TokenType, std::function<void (size_t&)>> Parser::heatmap = { { Keyword, [](size_t& i) { handleKeyword(i); } }, { OpenBody, [](const size_t& i) { handlePBC(i); } }, { CloseBody, [](const size_t& i) { handlePBC(i); } }, { OpenBracket, [](const size_t& i) { handlePBC(i); } }, { CloseBracket, [](const size_t& i) { handlePBC(i); } }, { OpenParentheses, [](const size_t& i) { handlePBC(i); } }, { CloseParentheses, [](const size_t& i) { handlePBC(i); } }, { TernaryCondition, [](size_t& i) { handleTernary(i); } }, { VariableDefinition, [](const size_t& i) { handleVariableDefinition(i); } }, { FunctionDefinition, [](size_t& i) { handleFunctionDefinition(i); } }, { FunctionCall, [](size_t& i) { handleCall(i); } }, { LogOP, [](const size_t& i) { handleLogicalOperand(i); } }, { BitOP, [](size_t& i) { handleBitMathOperator(i); } }, { MathOP, [](size_t& i) { handleBitMathOperator(i); } }, { Comparison, [](size_t& i) { handleComparison(i); } }, { Assignment, [](size_t& i) { handleAssignment(i); } }, { Condition, [](size_t& i) { handleCondition(i); } }, { Loop, [](size_t& i) { handleLoop(i); } } };

TokenTreeNode* Parser::parse()
{
	generateAST();
	finalCorrections();
	return root;
}

size_t Parser::generateAST(size_t from, size_t to)
{
	size_t i = 0;

	if(i > tokens.size())
		throw std::runtime_error("Max size is: " + tokens.size());

	for(i = from; i < to; i++)
	{
		if(currentParent == nullptr)
			break;

		if(tokens[i].is(Variable) && currentFunctionHasVariable(tokens[i].value))
			tokens[i].additionalType = currentFunctionGetVariableType(tokens[i].value);

		if(heatmap.contains(tokens[i].type))
			heatmap[tokens[i].type](i);

		else
		{
			auto* child = new TokenTreeNode(tokens[i]);
			currentParent->addChild(child);
		}
	}

	return i;
}

FunctionHeader Parser::getCurrentFunction(TokenTreeNode* tempParent)
{
	while(tempParent != nullptr && !tempParent->is(FunctionDefinition))
		tempParent = tempParent->parent;

	if(tempParent == nullptr)
		return FunctionHeader("", UnknownType);

	return FunctionHeader(tempParent->value, tempParent->additionalType);
}

bool Parser::functionHasVariable(const std::string& funcName, const std::string& varName)
{
	if(!functions.contains(funcName))
		return false;

	return functions[funcName].hasVariable(varName);
}

VariableType Parser::getVariableType(const std::string& funcName, const std::string& varName)
{
	if(!functions.contains(funcName))
		return UnknownType;

	if(!functions[funcName].variables.contains(varName))
		return UnknownType;

	return functions[funcName].variables.at(varName).additionalType;
}

bool Parser::currentFunctionHasVariable(const std::string& varName) { return functionHasVariable(getCurrentFunction().name, varName); }

VariableType Parser::currentFunctionGetVariableType(const std::string& varName) { return getVariableType(getCurrentFunction().name, varName); }

void Parser::setVariableType(const std::string& funcName, const std::string& varName, VariableType additionalType)
{
	const bool existed = functions[funcName].variables.contains(varName);
	size_t offset = -1;

	if (!existed && funcName != "" && !varName.ends_with("$return"))
		offset = functions[funcName].currentOffset + variableTypeSize.at(additionalType);

	functions[funcName].variables[varName] = VariableInfo(offset, additionalType);

	if(!existed && funcName != "" && !varName.ends_with("$return"))
		functions[funcName].currentOffset = offset;
}

void Parser::currentFunctionSetVariableType(const std::string& varName, VariableType additionalType)
{
	std::string currentFunction = getCurrentFunction().name;
	setVariableType(currentFunction, varName, additionalType);
}

void Parser::removeVariable(const std::string& funcName, const std::string& varName)
{
	if(!functionHasVariable(funcName, varName))
		return;

	functions[funcName].variables.erase(varName);
}

void Parser::currentFunctionRemoveVariable(const std::string& varName)
{
	if(!currentFunctionHasVariable(varName))
		return;

	removeVariable(getCurrentFunction().name, varName);
}

void Parser::handleParentheses(size_t& i, bool hasOpen)
{
	if (!tokens[i].is(OpenParentheses) && hasOpen)
		throw std::runtime_error("Cannot handle parentheses without parentheses!");

	size_t counter = 1;

	size_t j = i + 1;
	if(!hasOpen)
		j--;

	for(; j < tokens.size() && counter != 0; j++)
	{
		if (tokens[j].is(OpenParentheses))
			counter++;

		else if (tokens[j].is(CloseParentheses))
			counter--;
	}

	if (counter != 0)
		throw std::runtime_error("No close parentheses were found!");

	if (!hasOpen)
		j--;

	i = generateAST(i, j);
}

void Parser::handlePBC(const size_t& i)
{
	auto* child = new TokenTreeNode(tokens[i]);
	std::map<TokenType, TokenType> opposits = { { OpenBody, CloseBody }, {CloseBody, OpenBody}, {OpenBracket, CloseBracket}, {CloseBracket, OpenBracket}, {OpenParentheses, CloseParentheses}, {CloseParentheses, OpenParentheses} };

	if(tokens[i].is(CloseBody, CloseBracket, CloseParentheses))
	{
		if (lastPBC.back()->type == opposits.at(tokens[i].type))
		{
			currentParent = lastPBC.back();
			lastPBC.pop_back();

			currentParent->addChild(child);

			while (currentParent->is(OpenBody, Innitializer, Term, TermAssignment, Action))
			{
				if (currentParent->is("for") && currentParent->children.size() < 4)
					break;

				else if (currentParent->is("while") && currentParent->children.size() < 2)
					break;

				currentParent = currentParent->parent;
			}
		}
	}

	else
		currentParent->addChild(child);

	if (tokens[i].is(OpenBody, OpenBracket, OpenParentheses))
	{
		currentParent = child;
		lastPBC.push_back(child);
	}

	else
	{
		if(currentParent->is(Condition, Loop, LogOP, MathOP, BitOP))
			currentParent = currentParent->parent;
	}

	if(tokens[i].is(CloseBody) && currentParent->is(FunctionDefinition))
		currentParent = currentParent->parent;
}

void Parser::handleArguments(size_t& i)
{
	if(!currentParent->is(FunctionDefinition, FunctionCall))
		throw std::runtime_error("Cannot handle arguments without function definition or call as parent!");

	auto* arguments = new TokenTreeNode(Token("", tokens[i].line, Arguments));
	currentParent->addChild(arguments);
	currentParent = arguments;

	handleParentheses(i);
	currentParent = arguments->parent;

	if(arguments->children[0]->children.empty())
		arguments->parent->removeAndDelete(arguments->i);
}

void Parser::handleVariableDefinition(const size_t& i)
{
	if(!tokens[i].is(VariableDefinition))
		throw std::runtime_error("Cannot handle variable definition without a variable definition!");

	currentFunctionSetVariableType(tokens[i].value, tokens[i].additionalType);

	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);
}

void Parser::handleFunctionDefinition(size_t& i)
{
	if(!tokens[i].is(FunctionDefinition))
		throw std::runtime_error("Cannot handle function definition without a function definition!");

	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);

	functions[tokens[i].value].start = child;
	functions[tokens[i].value].returnVar = tokens[i].value + "$return";
	functions[tokens[i].value].variables[tokens[i].value + "$return"] = VariableInfo(-1, tokens[i].additionalType);

	std::string data = tokens[i].is(Char) ? "'0'" : "0";
	dataSection[tokens[i].value + "$return"] = { Token(data, tokens[i].line, Value, tokens[i].additionalType) };

	currentParent = child;

	for(; i < tokens.size(); i++)
		if(tokens[i].is(OpenParentheses))
			break;

	handleArguments(i);

	i--;
}

void Parser::handleAssignmentWithOperator(const size_t& i)
{
	Token tn(currentParent->value, currentParent->line, currentParent->type, currentParent->additionalType);
	tn.value.pop_back();
	tn.type = Lexer::getTokenType(tn);
	currentParent->setToken(Token("=", currentParent->line, Assignment));

	auto* temp = new TokenTreeNode(tn);
	temp->addChild(new TokenTreeNode(currentParent->children.front()));
	temp->addChild(currentParent->children.back());
	currentParent->setChild(temp, 1);
}

void Parser::handleAssignment(size_t& i)
{
	if(!tokens[i].is(Assignment))
		throw std::runtime_error("Cannot handle assignment without assignment!");

	if(currentParent->children.empty())
		throw std::runtime_error("Assignment must be to a Variable!");

	if(!currentParent->children.back()->is(Variable, VariableDefinition))
		throw std::runtime_error("Assignment must be to a Value, Variable or a Function Call return!");

	TokenTreeNode* lastParent = currentParent;

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();
	
	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);
	child->addChild(temp);

	currentParent = child;

	size_t j = i + 1;
	while(j < tokens.size() && Helper::vectorFind({ MathOP, BitOP, LogOP, Value, Variable, OpenParentheses, CloseParentheses, FunctionCall, TernaryCondition, TernaryDividor, Comparison }, tokens[j].type))
		j++;

	if(tokens[j].is(OpenBody))
		j--;

	const size_t before = i + 1;
	i = generateAST(i + 1, j + 1) - 1;

	if(tokens[i + 1].is(LineEnd))
		i++;

	for(size_t k = before; k < j + 1; k++)
	{
		if(tokens[k].is(TernaryCondition))
		{
			currentParent = lastParent;
			return;
		}
	}

	currentParent = child;

	if(Helper::vectorFind(assignmentOperators, currentParent->value, 1))
		handleAssignmentWithOperator(i);

	currentParent = child->parent;
	i--;
}

void Parser::handleBitMathOperator(size_t& i)
{
	if(!tokens[i].is(bitwiseOperators) && !tokens[i].is(arithmeticOperators))
		throw std::runtime_error("Cannot handle operator without an operator!");

	const bool inPar = currentParent->is(OpenParentheses);
	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
		if(!tokens[j].is(Value, Variable, VariableDefinition, FunctionCall, OpenParentheses, CloseParentheses))
			break;

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(tokens[i]);
	child->addChild(temp);
	currentParent->addChild(child);
	currentParent = child;

	i = generateAST(i + 1, j) - 1;

	if(!inPar)
		currentParent = child->parent;
}

void Parser::handleCall(size_t& i)
{
	if(!tokens[i].is(FunctionCall))
		throw std::runtime_error("Cannot handle call without a call!");

	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);
	currentParent = child;

	child = new TokenTreeNode(Token("", tokens[i].line, Arguments));
	currentParent->addChild(child);
	currentParent = child;

	i += 2;

	handleParentheses(i, false);

	size_t offset = 0;
	for (const auto& arg : currentParent->children)
		offset += 4;

	functions[getCurrentFunction(currentParent).name].currentOffset += offset;

	currentParent = child->parent->parent;
}

void Parser::handleReturn(size_t& i)
{
	if(!tokens[i].is("return"))
		throw std::runtime_error("Must be return!");

	bool notRegular = false;

	size_t j = 0;
	for(j = i + 1; j < tokens.size(); j++)
		if(tokens[j].is(LineEnd))
			break;

	j++;

	for(size_t k = i + 1; k < j; k++)
	{
		if(tokens[k].is(LineEnd))
			break;

		if(!tokens[k].is(Value, Variable, VariableDefinition))
			notRegular = true;
	}

	if(notRegular)
	{
		TokenTreeNode* lastParent = currentParent;
		VariableType additionalType = UnknownType;

		for (size_t k = i + 1; k < j; k++)
		{
			if (tokens[k].is(Value, Variable, VariableDefinition, FunctionCall))
			{
				additionalType = tokens[k].additionalType;
				break;
			}
		}

		const std::string name = getCurrentFunction().name + "$$temp" + std::to_string(tempVars++);
		currentFunctionSetVariableType(name, additionalType);

		auto* assignment = new TokenTreeNode(Token("=", tokens[i].line, Assignment));
		assignment->addChild(new TokenTreeNode(Token(name, tokens[i].line, VariableDefinition, additionalType)));
		currentParent->addChild(assignment);
		currentParent = assignment;

		i = generateAST(i + 1, j) - 2;

		currentParent = lastParent;
		currentParent->addChild(new TokenTreeNode(Token("return", tokens[i].line, Keyword)));
		currentParent->children.back()->addChild(new TokenTreeNode(Token(name, tokens[i].line, Variable, additionalType)));
	}

	else
	{
		TokenTreeNode* lastParent = currentParent;

		currentParent->addChild(new TokenTreeNode(Token("return", tokens[i].line, Keyword)));
		currentParent = currentParent->children.back();
		i = generateAST(i + 1, j) - 1;

		currentParent = lastParent;
	}
}

void Parser::handleKeyword(size_t& i)
{
	if(tokens[i].is("return"))
		handleReturn(i);

	else
	{
		currentParent->addChild(new TokenTreeNode(tokens[i]));
		currentParent = currentParent->children.back();
	}
}

void Parser::handleComparison(size_t& i)
{
	if(!tokens[i].is(Comparison))
		throw std::runtime_error("Cannot handle comparison without comparison!");

	TokenTreeNode* parent = currentParent;
	auto* child = new TokenTreeNode(tokens[i]);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	currentParent = child;

	size_t j = i + 1;
	while(j < tokens.size() && Helper::vectorFind({ MathOP, BitOP, Variable, Value, Variable }, tokens[j].type))
		j++;

	i = generateAST(i + 1, j) - 1;

	currentParent = parent;
}

void Parser::handleLogicalOperand(const size_t& i)
{
	if(!tokens[i].is("||", "&&"))
		throw std::runtime_error("Cannot handle logical operand without logical operand!");

	while(!currentParent->is(Term, OpenBody, OpenParentheses, Assignment))
		currentParent = currentParent->parent;

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();
	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);
	child->addChild(temp);
	currentParent = child;
}

void Parser::handleCondition(size_t& i)
{
	if(!tokens[i].is(Condition))
		throw std::runtime_error("Cannot handle condition without condition!");

	if(tokens[i].is("else"))
		return;

	auto* condition = new TokenTreeNode(tokens[i]);
	currentParent->addChild(condition);
	currentParent = condition;

	auto* term = new TokenTreeNode(Token("", tokens[i].line, Term));
	condition->addChild(term);
	currentParent = term;

	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	i += 1;

	handleParentheses(i);
	currentParent = condition;
	i--;
}

size_t Parser::getTernaryDividor(const size_t& i)
{
	size_t dividors = 0, j = 0;

	for(j = i + 1; j < tokens.size(); j++)
	{
		if(tokens[j].is(TernaryCondition))
			dividors--;

		if(tokens[j].is(TernaryDividor))
			dividors++;

		if(dividors == 1)
			break;
	}

	if(j >= tokens.size())
		throw std::runtime_error("Couldn't find ternary dividor which matches your code!");

	return j;
}

size_t Parser::getTernaryEnd(size_t dividor)
{
	size_t end = 0, parentheses = 0;
	for(end = dividor + 1; end < tokens.size(); end++)
	{
		if(tokens[end].is(OpenParentheses))
			parentheses--;

		if(tokens[end].is(CloseParentheses))
			parentheses++;

		if(tokens[end].is(LineEnd) || tokens[end].is(",") || parentheses == 1)
			break;
	}

	if(end >= tokens.size())
		throw std::runtime_error("Could not find the end of the ternary!");

	if(tokens[end].is(",") || parentheses == 1)
		end--;

	end++;

	return end;
}

void Parser::handleCallTernary(size_t& i, size_t dividor, size_t end)
{
	TokenTreeNode* lastParent = currentParent->parent;
	while(lastParent->parent != nullptr && !lastParent->parent->is(OpenBody, OpenParentheses, Innitializer, Term, TermAssignment, Action))
		lastParent = lastParent->parent;

	auto* comparison = new TokenTreeNode(currentParent->children.back());
	std::string name = getCurrentFunction().name + "$$temp" + std::to_string(tempVars++);

	lastParent->parent->removeChild(lastParent->i);

	TokenTreeNode* arguments = lastParent->children.back();

	while(!arguments->is(Arguments))
		arguments = arguments->children.back();

	arguments->removeAndDelete(arguments->children.size() - 1);

	auto* temp = new TokenTreeNode(Token("root", 0));
	currentParent = temp;

	generateAST(i + 1, dividor);

	auto* value1 = new TokenTreeNode(currentParent->children.back());

	while(!value1->children.empty())
		value1 = value1->children.back();

	VariableType additionalType = value1->additionalType;
	currentFunctionSetVariableType(name, additionalType);
	delete value1;

	currentParent = lastParent->parent;

	while(!currentParent->is(OpenBody, OpenParentheses, Term, TermAssignment, Action, Innitializer))
		currentParent = currentParent->parent;

	auto* tempAssignment = new TokenTreeNode(Token("=", tokens[i].line, Assignment));
	tempAssignment->addChild(new TokenTreeNode(TokenTreeNode(Token(name, tokens[i].line, VariableDefinition, additionalType))));
	tempAssignment->addChild(comparison);
	currentParent->addChild(tempAssignment, lastParent->i);

	currentParent = tempAssignment;

	i = generateAST(i, end - 1);

	while(!currentParent->is(OpenBody, OpenParentheses, Term, TermAssignment, Action, Innitializer))
		currentParent = currentParent->parent;

	currentParent->addChild(lastParent);

	arguments->addChild(new TokenTreeNode(Token(name, tokens[i].line, Variable, additionalType)));
	currentParent = arguments;
}

void Parser::handleTernary(size_t& i)
{
	size_t dividor = getTernaryDividor(i);
	size_t end = getTernaryEnd(dividor);

	if(currentParent->is(Arguments) && currentParent->parent->is(FunctionCall))
	{
		handleCallTernary(i, dividor, end);
		return;
	}

	TokenTreeNode* lastParent = currentParent;

	if(!currentParent->parent->is(Ternary))
		lastParent = currentParent->parent;

	if(lastParent->is(Arguments) && lastParent->parent->is(FunctionCall))
		lastParent = currentParent->parent->parent;

	if(currentParent->is(Keyword, Assignment) || currentParent->is(OpenParentheses) && currentParent->parent->is(Arguments))
		currentAction = new TokenTreeNode(currentParent, currentParent->is(Assignment));

	if(currentAction->is(Assignment))
		for(size_t j = 1; j < currentAction->children.size(); j++)
			currentAction->removeAndDelete(j);

	auto* comparison = new TokenTreeNode(currentParent->children.back());
	currentParent->removeAndDelete(currentParent->children.back()->i);

	if(lastParent != currentParent)
		currentParent->parent->removeAndDelete(currentParent->i);

	currentParent = lastParent;
	auto* condition = new TokenTreeNode(Token("if", tokens[i].line, Condition, Ternary));

	currentParent->addChild(condition);
	currentParent = condition;

	auto* term = new TokenTreeNode(Token("", tokens[i].line, Term));
	currentParent->addChild(term);
	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));
	term->addChild(comparison);

	auto* body = new TokenTreeNode(Token("{", tokens[i].line, OpenBody));
	condition->addChild(body);
	currentParent = body;

	generateAST(i + 1, dividor);
	TokenTreeNode* value1 = body->children.back();

	if(value1->is(Value, Variable, VariableDefinition, OpenParentheses, LogOP, BitOP, MathOP, Comparison, Assignment))
	{
		body->removeChild(body->children.size() - 1);

		body->addChild(new TokenTreeNode(currentAction));
		body->children.back()->addChild(value1);
	}

	body->addChild(new TokenTreeNode(Token("}", tokens[i].line, CloseBody)));

	currentParent = body->parent->parent;

	condition = new TokenTreeNode(Token("else", tokens[i].line, Condition, Ternary));
	currentParent->addChild(condition);
	currentParent = condition;

	body = new TokenTreeNode(Token("{", tokens[i].line, OpenBody));
	condition->addChild(body);
	currentParent = body;

	generateAST(dividor + 1, end);

	TokenTreeNode* value2 = body->children.back();

	if(value2->is(Value, Variable, VariableDefinition, OpenParentheses, LogOP, BitOP, MathOP, Comparison, Assignment))
	{
		body->removeChild(body->children.size() - 1);

		body->addChild(new TokenTreeNode(currentAction));
		body->children.back()->addChild(value2);
	}

	body->addChild(new TokenTreeNode(Token("}", tokens[i].line, CloseBody)));

	currentParent = lastParent;
	i = end - 1;
}

size_t Parser::findNextSemicolon(size_t i)
{
	size_t sem = i;
	while(sem < tokens.size() && !tokens[sem].is(LineEnd))
		sem++;

	if(sem >= tokens.size())
		throw std::runtime_error("Could not find the next semicolon!");

	return sem;
}

void Parser::handleFor(size_t& i)
{
	size_t sem1 = findNextSemicolon(i);
	size_t sem2 = findNextSemicolon(sem1 + 1);
	size_t sem3 = 0;

	for (sem3 = sem2 + 1; sem3 < tokens.size(); sem3++)
		if (tokens[sem3].is(OpenBody))
			break;

	if (sem3 >= tokens.size())
		throw std::runtime_error("no closers!");

	sem3--;

	TokenTreeNode* loop = currentParent;

	auto* innitializer = new TokenTreeNode(Token("", currentParent->line, Innitializer));
	loop->addChild(innitializer);
	currentParent = innitializer;

	generateAST(i + 1, sem1 + 1);

	auto* term = new TokenTreeNode(Token("", currentParent->line, Term));
	loop->addChild(term);
	currentParent = term;

	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	generateAST(sem1 + 1, sem2 + 1);

	auto* action = new TokenTreeNode(Token("", currentParent->line, Action));
	loop->addChild(action);
	currentParent = action;

	generateAST(sem2 + 1, sem3);
	currentParent = loop;

	i = sem3;
}

void Parser::handleWhile(size_t& i)
{
	size_t end = 0;

	for(end = i; end < tokens.size(); end++)
		if(tokens[end].is(CloseParentheses) && tokens[end + 1].is(OpenBody))
			break;

	TokenTreeNode* loop = currentParent;

	auto* term = new TokenTreeNode(Token("", currentParent->line, Term));
	loop->addChild(term);
	currentParent = term;

	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	i = generateAST(i + 1, end);
	currentParent = loop;
}

void Parser::handleDoWhile(size_t& i)
{
	size_t bodies = 0, end = 0;
	for(end = i + 1; end < tokens.size(); end++)
	{
		if(tokens[end].is(OpenBody))
			bodies++;

		else if(tokens[end].is(CloseBody))
			bodies--;

		if(bodies == 0)
			break;
	}

	if(bodies != 0)
		throw std::runtime_error("Error: No end of body found");

	const size_t endBody = end;

	for(end = endBody + 1; end < tokens.size(); end++)
		if(tokens[end].is(LineEnd) && tokens[end - 1].is(CloseParentheses))
			break;

	const size_t endWhile = end + 1;

	if(endWhile >= tokens.size())
		throw std::runtime_error("Error: No match line end was found");

	tokens[endBody + 1].additionalType = DoWhile;
	auto* loop = new TokenTreeNode(Token("while", tokens[endBody + 1].line, Loop, DoWhile));
	currentParent->addChild(loop);
	currentParent = loop;

	loop->addChild(new TokenTreeNode(Token("", tokens[endBody + 1].line, Term)));
	currentParent = loop->children.back();
	currentParent->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	end = generateAST(endBody + 2, endWhile);

	currentParent = loop;
	const size_t from = i + 1;
	generateAST(from, endBody + 1);

	i = end - 1;
	currentParent = loop->parent;
	loop->additionalType = DoWhile;
}

void Parser::handleLoop(size_t& i)
{
	if(tokens[i].is("do"))
	{
		handleDoWhile(i);
		return;
	}

	currentParent->addChild(new TokenTreeNode(tokens[i]));
	currentParent = currentParent->children.back();

	if(tokens[i].is("for"))
		handleFor(i);

	else if(tokens[i].is("while") && !tokens[i].is(DoWhile))
		handleWhile(i);
}

void Parser::finalCorrections()
{
	correctParentheses(root);
	removeNoneVariablesArguments();
	correctOneChildCondition(root);
	correctOperands(root);
	correctAssignment(root);
	correctFunctionCallUsage(root);

	for (auto& function : functions)
	{
		size_t offset = function.second.currentOffset;
		for (auto& var : function.second.variables)
		{
			offset -= variableTypeSize[var.second.additionalType];
			var.second.offset = offset;
		}
	}
	//fixNames();
}

void Parser::correctParentheses(TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(TokenTreeNode* child : tempParent->children)
		correctParentheses(child);

	if(tempParent->is(OpenParentheses))
	{
		TokenTreeNode* open = tempParent;

		if(open->is(OpenParentheses) && !open->children.empty() && open->children.back()->is(CloseParentheses) && open->parent->is(Arguments))
		{
			TokenTreeNode* parent = open->parent;
			open->removeAndDelete(open->children.size() - 1);

			for(const TokenTreeNode* child : open->children)
				parent->addChild(new TokenTreeNode(child));

			parent->removeChild(open->i);
		}

		else if(open->children.size() == 2 || open->children.size() == 1 && !open->children.front()->is(CloseParentheses))
		{
			TokenTreeNode* parent = open->parent;
			auto* front = new TokenTreeNode(open->children.front());

			const size_t i = open->i;

			open->parent->removeAndDelete(open->i);
			parent->addChild(front, i);
		}

		else if(open->children.size() == 1 && open->children.front()->is(CloseParentheses) || open->children.empty())
			tempParent->parent->removeAndDelete(tempParent->i);
	}

	else if(!tempParent->children.empty() && tempParent->children.back()->is(CloseParentheses))
		tempParent->removeAndDelete(static_cast<long long>(tempParent->children.size() - 1));
}

void Parser::removeNoneVariablesArguments()
{
	for(TokenTreeNode* child : root->children)
	{
		if(child->is(FunctionDefinition) && functions.at(child->value).stage && child->children[0]->is(Arguments))
		{
			for(const TokenTreeNode* argument : child->children[0]->children)
				if(!argument->is(VariableDefinition))
					child->children[0]->removeAndDelete(argument->i);

			if(child->children[0]->children.empty())
				child->removeAndDelete(0);
		}
	}
}

void Parser::correctOperands(TokenTreeNode* tempParent)
{
	for(TokenTreeNode* child : tempParent->children)
		correctOperands(child);

	if (tempParent->parent == nullptr)
		return;

	if (!tempParent->parent->is(Assignment) && tempParent->is(LogOP, MathOP, BitOP, Comparison))
	{
		FunctionHeader header = getCurrentFunction(tempParent);
		const std::string name = header.name + "$$temp" + std::to_string(tempVars++);

		auto* assignment = new TokenTreeNode(Token("=", tempParent->line, Assignment));
		auto* temp = new TokenTreeNode(Token(name, tempParent->line, VariableDefinition, Int));
		setVariableType(name.substr(0, name.find("$$")), name, temp->additionalType);

		TokenTreeNode* parent = tempParent->parent;
		const long long i = tempParent->i;

		assignment->addChild(temp);
		assignment->addChild(new TokenTreeNode(tempParent));

		if(parent->is(Term))
		{
			parent->children[0]->addChild(assignment);
			parent->removeAndDelete(tempParent->i);
		}

		else
			parent->setChild(assignment, i);
	}
}

void Parser::correctAssignment(TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(TokenTreeNode* child : tempParent->children)
		correctAssignment(child);

	if (tempParent->is(Assignment) && tempParent->parent->is(TermAssignment) && tempParent->i == tempParent->parent->children.size() - 1)
		tempParent->parent->parent->addChild(new TokenTreeNode(Token(tempParent->children.front()->value, tempParent->line, Variable, tempParent->children.front()->additionalType)));

	else if (tempParent->is(Assignment) && !tempParent->parent->is(OpenBody, Innitializer, Term, TermAssignment, Action, Unknown))
	{
		TokenTreeNode* parent = tempParent->parent;
		size_t before = tempParent->i;

		while (!parent->is(OpenBody, Innitializer, Term, TermAssignment, Action))
		{
			if (parent->parent == nullptr)
				throw std::runtime_error("Could not fix assignment!");

			before = parent->i;
			parent = parent->parent;
		}

		parent->addChild(new TokenTreeNode(tempParent), before);

		Token tn(tempParent->children[0]->value, tempParent->line, Variable, tempParent->additionalType);

		tempParent->parent->addChild(new TokenTreeNode(tn), tempParent->i);
		tempParent->parent->removeAndDelete(tempParent->i);

		std::system("cls");
		root->printTree();
	}
}

void Parser::correctOneChildCondition(TokenTreeNode* tempParent)
{
	if(tempParent == nullptr)
		return;

	for(TokenTreeNode* child : tempParent->children)
		correctOneChildCondition(child);

	if(tempParent->is(Term) && tempParent->children[1]->is(Value, Variable))
	{
		TokenTreeNode* temp = tempParent->children.back();
		tempParent->children.pop_back();

		auto* child = new TokenTreeNode(Token(">", tempParent->line, Comparison));
		child->addChild(temp);
		child->addChild(new TokenTreeNode(Token("0", tempParent->line, Value, temp->additionalType)));
		tempParent->addChild(child);
	}
}

void Parser::correctFunctionCallUsage(TokenTreeNode* tempParent)
{
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		correctFunctionCallUsage(child);

	if (tempParent->is(FunctionCall) && !tempParent->is(Void) && !tempParent->parent->is(OpenBody))
	{
		TokenTreeNode* temp = new TokenTreeNode(Token("=", tempParent->line, Assignment));
		temp->addChild(new TokenTreeNode(Token(getCurrentFunction(tempParent).name + "$$temp" + std::to_string(tempVars++), tempParent->line, VariableDefinition, tempParent->additionalType)));
		temp->addChild(new TokenTreeNode(tempParent));

		Token tn(temp->children[0]->value, tempParent->line, Variable, tempParent->additionalType);
		tempParent->parent->addChild(new TokenTreeNode(tn), tempParent->i);

		TokenTreeNode* parent = tempParent->parent;
		size_t before = tempParent->i;

		while (!parent->is(OpenBody, Innitializer, Term, TermAssignment, Action))
		{
			if (parent->parent == nullptr)
				throw std::runtime_error("Could not fix assignment!");

			before = parent->i;
			parent = parent->parent;
		}

		parent->addChild(temp, before);
		tempParent->parent->removeAndDelete(tempParent->i);
		setVariableType(getCurrentFunction(temp).name, tn.value, tn.additionalType);

	}
}