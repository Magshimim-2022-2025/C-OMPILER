#include "Parser.h"

#include "ErrorFinderParser.h"
#include "Lexer.h"

#include <ranges>

size_t Parser::tempVars = 0;

std::deque<Token> Parser::tokens;

TokenTreeNode* Parser::root = new TokenTreeNode(Token("root", 0));
TokenTreeNode* Parser::currentParent = root;
TokenTreeNode* Parser::currentAction = nullptr;


TokenTreeNode* Parser::parse(const std::deque<Token>& tokens)
{
	Parser::tokens = tokens;
	generateAST();

	finalCorrections();

	return root;
}

size_t Parser::generateAST(const size_t from, size_t to)
{
	if (from == 0)
		ErrorFinderParser::checkParenthesis();

	if (to == -1)
		to = tokens.size();

	size_t i;
	int inReturn = 0;

	for (i = from; i < tokens.size() && i < to; i++)
	{
		if (currentParent == nullptr)
			break;

		if (tokens[i].is(Variable) && !tokens[i + 1].is(Open_Parentheses))
			tokens[i].value = getCurrentFunction() + "$" + tokens[i].value;

		if (tokens[i].is(Variable) && currentFunctionHasVariable(tokens[i].value))
			tokens[i].type = currentFunctionGetVariableType(tokens[i].value);

		if (currentParent->is(Variable) && currentFunctionHasVariable(currentParent->value))
			currentParent->type = currentFunctionGetVariableType(currentParent->value);

		if (tokens[i].is("return"))
			handleReturn(i);

		else if (tokens[i].is(Open_Body, Close_Body, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses))
		{
			auto* child = new TokenTreeNode(tokens[i]);

			if (tokens[i].is(Close_Body, Close_Bracket, Close_Parentheses))
			{
				while (!currentParent->is(Ternary) && (tokens[i].is(Close_Body) && !currentParent->is(Open_Body) ||
					tokens[i].is(Close_Bracket) && !currentParent->is(Open_Bracket) ||
					tokens[i].is(Close_Parentheses) && !currentParent->is(Open_Parentheses)) &&
					!currentParent->is(Innitializer, Term, Action))
				{
					currentParent = currentParent->parent;

					if (currentParent == nullptr)
						throw std::runtime_error("This is nullptr!");
				}

				currentParent->addChild(child);

			}

			else
				currentParent->addChild(child);

			if (tokens[i].is(Open_Body, Open_Bracket, Open_Parentheses))
				currentParent = child;

			else
			{
				currentParent = currentParent->parent;

				if (currentParent->is(Condition, Loop, LogOP, MathOP, BitOP))
					currentParent = currentParent->parent;
			}

			if (tokens[i].is(Close_Body) && currentParent->is(Function_Definition))
				currentParent = currentParent->parent;
		}

		else if (tokens[i].is(Ternary_Condition))
			handleTernary(i);

		else if (handleDefinition(i) || handleCall(i) || handleOperand(i) || handleOperator(i))
			continue;

		else if (tokens[i].is(Comparison))
			handleComparison(i);

		else if (tokens[i].is(Assignment))
			handleAssignment(i);

		else if (tokens[i].is("if", "else", "else if"))
			handleCondition(i);

		else if (!tokens[i].is(Unknown))
		{
			if (tokens[i].is("do"))
			{
				handleDoWhile(i);
				continue;
			}

			auto* child = new TokenTreeNode(tokens[i]);

			currentParent->addChild(child);

			if (tokens[i].is(Keyword, Loop))
				currentParent = child;

			if (tokens[i].is("for"))
				handleFor(i);

			else if (tokens[i].is("while") && !tokens[i].is(Do_While))
				handleWhile(i);
		}
	}

	return i;
}

std::string Parser::getCurrentFunction(TokenTreeNode* tempParent)
{
	while (tempParent != nullptr && !tempParent->is(Function_Definition))
		tempParent = tempParent->parent;

	if (tempParent == nullptr)
		return "";

	return tempParent->value;
}

bool Parser::functionHasVariable(const std::string& funcName, const std::string& varName)
{
	if (!Globals::functions.contains(funcName))
		return false;

	return Globals::functions.at(funcName).hasVariable(varName);
}

VariableType Parser::getVariableType(const std::string& funcName, const std::string& varName)
{
	if (!Globals::functions.contains(funcName))
		return UnknownType;

	if (!Globals::functions.at(funcName).variables.contains(varName))
		return UnknownType;

	return Globals::functions.at(funcName).variables.at(varName).type;
}

bool Parser::currentFunctionHasVariable(const std::string& varName)
{
	return functionHasVariable(getCurrentFunction(), varName);
}

VariableType Parser::currentFunctionGetVariableType(const std::string& varName)
{
	return getVariableType(getCurrentFunction(), varName);
}

void Parser::setVariableType(const std::string& funcName, const std::string& varName, VariableType type)
{
	if (!Globals::functions.contains(funcName))
		return;

	const bool existed = Globals::functions.at(funcName).variables.contains(varName);

	Globals::functions[funcName].variables[varName] = VariableInfo(Globals::functions.at(funcName).currentOffset, type);

	if (!existed)
		Globals::functions.at(funcName).currentOffset += typeByteSize.at(type);
}

void Parser::currentFunctionSetVariableType(const std::string& varName, VariableType type)
{
	std::string currentFunction = getCurrentFunction();

	if (!Globals::functions.contains(currentFunction))
		return;

	setVariableType(currentFunction, varName, type);
}

void Parser::removeVariable(const std::string& funcName, const std::string& varName)
{
	if (!functionHasVariable(funcName, varName))
		return;

	Globals::functions[funcName].variables.erase(varName);
}

void Parser::currentFunctionRemoveVariable(const std::string& varName)
{
	if (!currentFunctionHasVariable(varName))
		return;

	removeVariable(getCurrentFunction(), varName);
}

void Parser::handleTwoChildCommands()
{
	std::deque<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	while (Helper::vectorFind(twoChildren, currentParent->value) && currentParent->children.size() == 2)
		currentParent = currentParent->parent;
}

bool Parser::handleDefinition(size_t& i)
{
	if (!(i + 1 < tokens.size() && tokens[i].is(Type) && tokens[i + 1].is(Variable)))
		return false;

	Token temp(tokens[i + 1].value, tokens[i].line, Variable_Definition, strTypes.at(tokens[i].value));

	if (tokens[i + 2].is(Open_Parentheses))
		temp.generalType = Function_Definition;

	if (temp.is(Variable_Definition))
	{
		temp.value = getCurrentFunction() + "$" + temp.value;
		currentFunctionSetVariableType(temp.value, temp.type);
	}

	auto* child = new TokenTreeNode(temp);
	currentParent->addChild(child);

	if (temp.is(Function_Definition))
	{
		const FunctionInfo info(true, tokens[i].line, temp.type, child);
		Globals::functions[tokens[i + 1].value] = info;
		currentParent = child;

		if (temp.type != Void)
			setVariableType("", tokens[i + 1].value + "$return", temp.type);

		for (; i < tokens.size(); i++)
			if (tokens[i].is(Open_Parentheses))
				break;

		if (i == tokens.size())
			std::exit(0);

		handleArguments(i);

		i -= 2;
	}

	i++;
	return true;
}

void Parser::handleArguments(size_t& i)
{
	auto* arguments = new TokenTreeNode(Token("", tokens[i].line, Arguments));
	currentParent->addChild(arguments);
	currentParent = arguments;

	handleParentheses(i);

	currentParent = arguments->parent;

	if (arguments->children.empty())
		arguments->parent->removeAndDelete(arguments->i);
}

void Parser::handleAssignment(size_t& i)
{
	if (!tokens[i].is(Assignment))
		throw std::runtime_error("Must be an assignment!");

	if (currentParent->children.empty())
		throw std::runtime_error("Assignment must be to a Variable!");

	if (!currentParent->children.back()->is(Variable, Variable_Definition))
		throw std::runtime_error("Assignment must be to a Value, Variable or a Function Call return!");

	TokenTreeNode* lastParent = currentParent;

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);
	child->addChild(temp);

	currentParent = child;

	size_t j = i + 1;
	while (j < tokens.size() && Helper::vectorFind({ MathOP, BitOP, LogOP ,Value, Variable, Open_Parentheses, Close_Parentheses , Function_Call, Ternary_Condition, Ternary_Dividor,Comparison}, tokens[j].generalType))
		j++;

	if (tokens[j].is(Open_Body))
		j--;

	const size_t before = i + 1;
	i = generateAST(i + 1, j + 1) - 1;

	if (tokens[i + 1].is(Line_End))
		i++;

	for (size_t k = before; k < j + 1; k++)
	{
		if (tokens[k].is(Ternary_Condition))
		{
			currentParent = lastParent;
			return;
		}
	}

	currentParent = child;

	if (Helper::vectorFind(assignmentOperators, currentParent->value, 1))
	{
		Token tn(currentParent->value, currentParent->line, currentParent->generalType, currentParent->type);
		tn.value.pop_back();
		tn.generalType = Lexer::getTokenType(tn.value);
		currentParent->setToken(Token("=", currentParent->line, Assignment));

		temp = new TokenTreeNode(tn);
		temp->addChild(new TokenTreeNode(currentParent->children.front()));
		temp->addChild(currentParent->children.back());
		currentParent->setChild(temp, 1);
	}

	currentParent = child->parent;
	i--;
}

void Parser::handleComparison(size_t& i)
{
	TokenTreeNode* parent = currentParent;
	auto* child = new TokenTreeNode(tokens[i]);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	currentParent = child;

	size_t j = i + 1;
	while (j < tokens.size() && Helper::vectorFind({ MathOP, BitOP, Variable, Value, Variable }, tokens[j].generalType))
		j++;

	i += 1;
	i = generateAST(i, j) - 1;

	currentParent = parent;
}

void Parser::handleCondition(size_t& i)
{
	auto* condition = new TokenTreeNode(tokens[i]);
	currentParent->addChild(condition);
	currentParent = condition;

	if (tokens[i].is("else"))
		return;

	auto* term = new TokenTreeNode(Token("", tokens[i].line, Term));
	condition->addChild(term);
	currentParent = term;

	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	i += 1;

	handleParentheses(i);
	currentParent = condition;
	i--;
}

void Parser::handleCallTernary(size_t& i, size_t j, size_t lineEnd)
{
 	TokenTreeNode* lastParent = currentParent->parent;
	while (lastParent->parent != nullptr && !lastParent->parent->is(Open_Body, Open_Parentheses, Innitializer, Term, TermAssignment, Action))
		lastParent = lastParent->parent;

	TokenTreeNode* comparison = new TokenTreeNode(currentParent->children.back());
	std::string name = getCurrentFunction() + "$$temp" + std::to_string(tempVars++);

	lastParent->parent->removeChild(lastParent->i);

	TokenTreeNode* arguments = lastParent->children.back();

	while (!arguments->is(Arguments))
		arguments = arguments->children.back();

	arguments->removeAndDelete(-1);

	TokenTreeNode* temp = new TokenTreeNode(Token("root", 0));
	currentParent = temp;

	generateAST(i + 1, j);

	TokenTreeNode* value1 = new TokenTreeNode(currentParent->children.back());

	while (!value1->children.empty())
		value1 = value1->children.back();

	VariableType type = value1->type;
	currentFunctionSetVariableType(name, type);
	delete value1;

	currentParent = lastParent->parent;

	while (!currentParent->is(Open_Body, Open_Parentheses, Term, TermAssignment, Action, Innitializer))
		currentParent = currentParent->parent;

	TokenTreeNode* tempAssignment = new TokenTreeNode(Token("=", tokens[i].line, Assignment));
	tempAssignment->addChild(new TokenTreeNode(TokenTreeNode(Token(name, tokens[i].line, Variable_Definition, type))));
	tempAssignment->addChild(comparison);
	currentParent->addChild(tempAssignment, lastParent->i);

	currentParent = tempAssignment;

	i = generateAST(i, lineEnd - 1);

	while (!currentParent->is(Open_Body, Open_Parentheses, Term, TermAssignment, Action, Innitializer))
		currentParent = currentParent->parent;

	currentParent->addChild(lastParent);

	arguments->addChild(new TokenTreeNode(Token(name, tokens[i].line, Variable, type)));
	currentParent = arguments;
}

void Parser::handleTernary(size_t& i)
{
	size_t dividors = 0;

	size_t j = 0;
	for (j = i + 1; j < tokens.size(); j++)
	{
		if (tokens[j].is(Ternary_Condition))
			dividors--;

		if (tokens[j].is(Ternary_Dividor))
			dividors++;

		if (dividors == 1)
			break;
	}

	if (j >= tokens.size())
		throw std::runtime_error("Couldn't find ternary dividor which matches your code!");

	size_t lineEnd = 0, parentheses = 0;
	for (lineEnd = j + 1; lineEnd < tokens.size(); lineEnd++)
	{
		if (tokens[lineEnd].is(Open_Parentheses))
			parentheses--;

		if (tokens[lineEnd].is(Close_Parentheses))
			parentheses++;

		if (tokens[lineEnd].is(Line_End) || tokens[lineEnd].is(",") || parentheses == 1)
			break;
	}

	if (tokens[lineEnd].is(",") || parentheses == 1)
		lineEnd--;

	lineEnd++;

	if (currentParent->is(Arguments) && currentParent->parent->is(Function_Call))
	{
		handleCallTernary(i, j, lineEnd);
		return;
	}

	auto* lastParent = currentParent;
	if (!currentParent->parent->is(Ternary))
		lastParent = currentParent->parent;

	if (lastParent->is(Arguments) && lastParent->parent->is(Function_Call))
		lastParent = currentParent->parent->parent;

	if (currentParent->is(Keyword, Assignment) || currentParent->is(Open_Parentheses) && currentParent->parent->is(Arguments))
		currentAction = new TokenTreeNode(currentParent, currentParent->is(Assignment));

	if (currentAction->is(Assignment))
	{
		for (size_t i = 1; i < currentAction->children.size(); i++)
			currentAction->removeAndDelete(i);
	}
	auto* comparison = new TokenTreeNode(currentParent->children.back());
	currentParent->removeAndDelete(currentParent->children.back()->i);

	if (lastParent != currentParent)
		currentParent->parent->removeAndDelete(currentParent->i);

	currentParent = lastParent;
	TokenTreeNode* condition = new TokenTreeNode(Token("if", tokens[i].line, Condition, Ternary));

	currentParent->addChild(condition);
	currentParent = condition;

	auto* term = new TokenTreeNode(Token("", tokens[i].line, Term));
	currentParent->addChild(term);
	term->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));
	term->addChild(comparison);

	auto* body = new TokenTreeNode(Token("{", tokens[i].line, Open_Body));
	condition->addChild(body);
	currentParent = body;

	generateAST(i + 1, j);
	auto* value1 = body->children.back();

	if (value1->is(Value, Variable, Variable_Definition, Open_Parentheses, LogOP, BitOP, MathOP, Comparison, Assignment))
	{
		body->removeChild(-1);

		body->addChild(new TokenTreeNode(currentAction));
		body->children.back()->addChild(value1);
	}

	body->addChild(new TokenTreeNode(Token("}", tokens[i].line, Close_Body)));

	currentParent = body->parent->parent;
	
	condition = new TokenTreeNode(Token("else", tokens[i].line, Condition, Ternary));
	currentParent->addChild(condition);
	currentParent = condition;

	body = new TokenTreeNode(Token("{", tokens[i].line, Open_Body));
	condition->addChild(body);
	currentParent = body;

	generateAST(j + 1, lineEnd);

	auto* value2 = body->children.back();

	if (value2->is(Value, Variable, Variable_Definition, Open_Parentheses, LogOP, BitOP, MathOP, Comparison, Assignment))
	{
		body->removeChild(-1);

		body->addChild(new TokenTreeNode(currentAction));
		body->children.back()->addChild(value2);
	}

	body->addChild(new TokenTreeNode(Token("}", tokens[i].line, Close_Body)));

	currentParent = lastParent;
	i = lineEnd - 1;
}

bool Parser::handleParentheses(size_t& i, bool hasOpen)
{
	if (!tokens[i].is(Open_Parentheses) && hasOpen)
		throw std::runtime_error("The current Token isn't a parentheses!");

	size_t counter = 1;

	size_t j = 0;
	for (j = i + 1; j < tokens.size() && counter != 0; j++)
	{
		if (tokens[j].is(Open_Parentheses))
			counter++;

		else if (tokens[j].is(Close_Parentheses))
			counter--;
	}

	if (counter != 0)
		return false;

	if (!hasOpen)
		j--;

	i = generateAST(i, j);
	return true;
}

bool Parser::handleCall(size_t& i)
{
	if (!(i + 1 < tokens.size() && tokens[i].is(Variable) && tokens[i + 1].is(Open_Parentheses)))
		return false;

	auto* child = new TokenTreeNode(Token(tokens[i].value, tokens[i].line, Function_Call));
	currentParent->addChild(child);
	currentParent = child;

	child = new TokenTreeNode(Token("", tokens[i].line, Arguments));
	currentParent->addChild(child);
	currentParent = child;

	i += 2;

	handleParentheses(i, false);

	currentParent = child->parent->parent;

	if (child->children.empty())
		child->parent->removeAndDelete(child->i);

	return true;
}

void Parser::handleDecInc(size_t& i)
{
}

bool Parser::handleOperator(size_t& i)
{
	if (!Helper::vectorFind(bitwiseOperators, tokens[i].value) && !Helper::vectorFind(arithmeticOperators, tokens[i].value))
		return false;

	if (Helper::vectorFind({ "++", "--" }, tokens[i].value))
	{
		handleDecInc(i);
		return true;
	}

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(tokens[i]);
	child->addChild(temp);
	currentParent->addChild(child);
	currentParent = child;

	return true;
}

bool Parser::handleOperand(const size_t& i)
{

	if (!Helper::vectorFind({ "||", "&&" }, tokens[i].value))
		return false;

	while (!Helper::vectorFind({ Term, Open_Parentheses, Open_Body }, currentParent->generalType))
		currentParent = currentParent->parent;

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(tokens[i]);
	currentParent->addChild(child);

	child->addChild(temp);

	currentParent = child;

	return true;
}

void Parser::handleFor(size_t& i)
{
	size_t sem1 = 0, sem2 = 0, sem3 = 0;

	for (sem1 = i; sem1 < tokens.size(); sem1++)
		if (tokens[sem1].is(Line_End))
			break;

	for (sem2 = sem1 + 1; sem2 < tokens.size(); sem2++)
		if (tokens[sem2].is(Line_End))
			break;

	for (sem3 = sem2 + 1; sem3 < tokens.size(); sem3++)
		if (tokens[sem3].is(Close_Parentheses) && sem3 + 1 < tokens.size() && tokens[sem3 + 1].is(Open_Body))
			break;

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

	for (end = i; end < tokens.size(); end++)
		if (tokens[end].is(Close_Parentheses) && tokens[end + 1].is(Open_Body))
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
	size_t bodies = 0;

	size_t j = 0;
	for (j = i + 1; j < tokens.size(); j++)
	{
		if (tokens[j].is(Open_Body))
			bodies++;

		else if (tokens[j].is(Close_Body))
			bodies--;

		if (bodies == 0)
			break;
	}

	if (bodies != 0)
		throw std::runtime_error("Error: No end of body found");

	const size_t endBody = j;

	for (j = endBody + 1; j < tokens.size(); j++)
		if (tokens[j].is(Line_End) && tokens[j - 1].is(Close_Parentheses))
			break;

	const size_t endWhile = j + 1;

	if (endWhile >= tokens.size())
		throw std::runtime_error("Error: No match line end was found");

	tokens[endBody + 1].type = Do_While;
	auto* loop = new TokenTreeNode(Token("while", tokens[endBody + 1].line, Loop, Do_While));
	currentParent->addChild(loop);
	currentParent = loop;

	loop->addChild(new TokenTreeNode(Token("", tokens[endBody + 1].line, Term)));
	currentParent = loop->children.back();
	currentParent->addChild(new TokenTreeNode(Token("", tokens[i].line, TermAssignment)));

	const size_t end = generateAST(endBody + 2, endWhile);

	currentParent = loop;
	const size_t from = i + 1;
	generateAST(from, endBody + 1);

	i = end - 1;
	currentParent = loop->parent;
	loop->type = Do_While;
}

void Parser::handleReturn(size_t& i)
{
	if (!tokens[i].is("return"))
		throw std::runtime_error("Must be return!");

	bool notRegular = false;

	size_t j = i + 1;
	for (j = i + 1; j < tokens.size(); j++)
		if (tokens[j].is(Line_End))
			break;

	j++;

	for (size_t k = i + 1; k < j; k++)
	{
		if (tokens[k].is(Line_End))
			break;

		if (!tokens[k].is(Value, Variable, Variable_Definition))
			notRegular = true;
	}

	if (notRegular)
	{
		TokenTreeNode* lastParent = currentParent;

		TokenTreeNode* temp = new TokenTreeNode(Token("{", 0, Open_Body));
		currentParent = temp;

		generateAST(i + 1, j);

		TokenTreeNode* value = new TokenTreeNode(currentParent->children.back());

		while (!value->children.empty())
			value = value->children.back();

		const std::string name = getCurrentFunction() + "$$temp" + std::to_string(tempVars++);
		VariableType type = value->type;
		delete value;
		currentFunctionSetVariableType(name, type);

		currentParent = lastParent;

		TokenTreeNode* assignment = new TokenTreeNode(Token("=", tokens[i].line, Assignment));
		assignment->addChild(new TokenTreeNode(Token(name, tokens[i].line, Variable_Definition)));
		currentParent->addChild(assignment);
		currentParent = assignment;

		i = generateAST(i + 1, j) - 2;

		currentParent = lastParent;
		currentParent->addChild(new TokenTreeNode(Token("return", tokens[i].line, Keyword)));
		currentParent->children.back()->addChild(new TokenTreeNode(Token(name, tokens[i].line, Variable, type)));
	}

	else
	{
		currentParent->addChild(new TokenTreeNode(Token("return", tokens[i].line, Keyword)));
		currentParent = currentParent->children.back();
		i = generateAST(i + 1, j) - 1;
	}
}

void Parser::finalCorrections()
{
	correctParentheses(root);
	removeNoneVariablesArguments();
	correctOneChildCondition(root);
	correctOperands(root);

	for (const auto& funcInfo : Globals::functions | std::views::values)
	{
		for (const auto& varName : funcInfo.variables | std::views::keys)
		{
			if (!varName.ends_with("$return"))
			{
				const size_t pos = varName.rfind('$');
				std::string target = pos != std::string::npos ? varName.substr(pos + 1) : "";
				fixVariablesNames(root, target, varName);
			}
		}
	}

	correctAssignment(root);
}

void Parser::correctMathPriorities(TokenTreeNode* tempParent)
{
}

void Parser::correctParentheses(TokenTreeNode* tempParent)
{
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		correctParentheses(child);

	if (tempParent->is(Open_Parentheses))
	{
		TokenTreeNode* open = tempParent;

		if (open->is(Open_Parentheses) && !open->children.empty() && open->children.back()->is(Close_Parentheses) && open->parent->is(Arguments))
		{
			TokenTreeNode* parent = open->parent;
			open->removeAndDelete(-1);
			
			for (const TokenTreeNode* child : open->children)
				parent->addChild(new TokenTreeNode(child));

			parent->removeChild(open->i);
		}

		else if (open->children.size() == 2 || open->children.size() == 1 && !open->children.front()->is(Close_Parentheses))
		{
			TokenTreeNode* parent = open->parent;
			auto* front = new TokenTreeNode(open->children.front());

			const size_t i = open->i;

			open->parent->removeAndDelete(open->i);
			parent->addChild(front, i);
		}

		else if (open->children.size() == 1 && open->children.front()->is(Close_Parentheses) || open->children.empty())
			tempParent->parent->removeAndDelete(tempParent->i);
	}

	else if (!tempParent->children.empty() && tempParent->children.back()->is(Close_Parentheses))
		tempParent->removeAndDelete(tempParent->children.size() - 1);
}

void Parser::removeNoneVariablesArguments()
{
	for (TokenTreeNode* child : root->children)
	{
		if (child->is(Function_Definition) && Globals::functions.at(child->value).stage && child->children[0]->is(Arguments))
		{
			for (const TokenTreeNode* argument : child->children[0]->children)
				if (!argument->is(Variable_Definition))
					child->children[0]->removeAndDelete(argument->i);

			if (child->children[0]->children.empty())
				child->removeAndDelete(0);
		}
	}
}

void Parser::fixVariablesNames(TokenTreeNode* tempParent, const std::string& target, const std::string& replace)
{
	for (TokenTreeNode* child : tempParent->children)
		fixVariablesNames(child, target, replace);

	if (tempParent->is(Variable) && tempParent->value == target)
		tempParent->value = replace;

}

void Parser::correctOperands(TokenTreeNode* tempParent)
{
	for (TokenTreeNode* child : tempParent->children)
		correctOperands(child);

	if (Helper::vectorFind({ LogOP, Comparison }, tempParent->generalType) || Helper::vectorFind({ MathOP, BitOP }, tempParent->generalType) && !tempParent->parent->is(Assignment))
	{
		const std::string name = getCurrentFunction(tempParent) + "$$temp" + std::to_string(tempVars++);

		auto* assignment = new TokenTreeNode(Token("=", tempParent->line, Assignment));
		auto* temp = new TokenTreeNode(Token(name, tempParent->line, Variable_Definition, Int));
		currentFunctionSetVariableType(name, temp->type);

		TokenTreeNode* parent = tempParent->parent;
		const size_t i = tempParent->i;

		assignment->addChild(temp);
		assignment->addChild(new TokenTreeNode(tempParent));

		if (parent->is(Term))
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
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		correctAssignment(child);

	if (tempParent == nullptr || !tempParent->is(Assignment) || tempParent->parent == nullptr)
		return;

	if (tempParent->parent->is(TermAssignment) && tempParent->is(Assignment) && tempParent->i == tempParent->parent->children.size() - 1)
		tempParent->parent->parent->addChild(new TokenTreeNode(Token(tempParent->children.front()->value, tempParent->line, Variable, tempParent->children.front()->type)));
	
	if (tempParent->parent->is(Assignment, LogOP, MathOP, BitOP))
	{
		auto* body = tempParent->parent->parent;
		auto* before = tempParent->parent;

		while (body != nullptr && !body->is(Open_Body, Innitializer, Term, TermAssignment, Action))
		{
			before = body;
			body = body->parent;
		}

		if (body == nullptr)
			throw std::runtime_error("Could not fix assignment!");

		Token tn = Token(tempParent->children[0]->value, tempParent->line, Variable, tempParent->type);

		auto* assignment = new TokenTreeNode(tempParent);
		assignment->parent->addChild(new TokenTreeNode(tn));
		tempParent->parent->removeAndDelete(tempParent->i);
		body->addChild(assignment, before->i);
	}

	else if (tempParent->parent->is(Term))
	{
		auto* assignment = tempParent;

		Token tn = Token(assignment->children[0]->value, assignment->line, Variable, assignment->type);

		assignment->parent->addChild(new TokenTreeNode(tn));
		assignment->parent->children[0]->addChild(new TokenTreeNode(assignment));
		assignment->parent->removeAndDelete(assignment->i);
	}

	else if (tempParent->parent->is(Keyword))
	{
		auto* assignment = tempParent;

		Token tn = Token(assignment->children[0]->value, assignment->line, Variable, assignment->type);

		assignment->parent->addChild(new TokenTreeNode(tn));
		assignment->parent->parent->addChild(new TokenTreeNode(assignment), assignment->parent->i);
		assignment->parent->removeAndDelete(assignment->i);
	}
}

void Parser::correctOneChildCondition(TokenTreeNode* tempParent)
{
	if (tempParent == nullptr)
		return;

	for (TokenTreeNode* child : tempParent->children)
		correctOneChildCondition(child);

	if (tempParent->is(LogOP) && tempParent->children[1]->is(Value))
	{
		TokenTreeNode* temp = tempParent->children.back();
		tempParent->children.pop_back();

		auto* child = new TokenTreeNode(Token(">", tempParent->line, Comparison));
		child->addChild(temp);
		child->addChild(new TokenTreeNode(Token("0", tempParent->line, Value, temp->type)));
		tempParent->addChild(child);
	}
}

void Parser::changeValuesToBool(TokenTreeNode* tempParent)
{
	for (TokenTreeNode* child : tempParent->children)
		changeValuesToBool(child);

	if (tempParent->is(Value) && tempParent->parent != nullptr && Helper::vectorFind({ LogOP, BitOP, MathOP }, tempParent->parent->generalType))
		if (Helper::vectorFind({ Int, Double, Float, Short, Long, LongLong, LongDouble }, tempParent->type))
			std::stoi(tempParent->value) > 0 ? tempParent->value = "1" : tempParent->value = "0";
}
