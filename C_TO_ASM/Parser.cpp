#include "Parser.h"

#include "ErrorFinderParser.h"
#include "Lexer.h"

bool Parser::isArgs = false;
bool Parser::wasKeyword = false;
bool Parser::inFor = false;
size_t Parser::parentheses = 0;
size_t Parser::curledParentheses = 0;
size_t Parser::brakets = 0;
size_t Parser::tempVars = 0;
size_t Parser::operandsCounter = 0;

std::string Parser::currentFunction;

TokenTreeNode* Parser::root = new TokenTreeNode(Token("root", 0), false, false);
TokenTreeNode* Parser::currentParent = root;


TokenTreeNode* Parser::parse()
{
	generateAST();

	finalCorrections();

	return root;
}

size_t Parser::generateAST(const size_t from, size_t to)
{
	if (from == 0)
		ErrorFinderParser::checkParenthesis();

	if (to == -1)
		to = Globals::tokens.size();

	size_t i;
	for (i = from; i < Globals::tokens.size() && i < to; i++)
	{
		std::system("cls");
		root->printTree();

		if (currentParent == nullptr)
			return i;

		if (Helper::vectorFind({ Line_End, Close_Parentheses, Close_Body }, Globals::tokens[i].generalType) && currentParent->parent != nullptr && currentParent->parent->parent != nullptr && currentParent->parent->parent->is(Loop))
			handleTwoChildCommands();

		if (Globals::tokens[i].is(Variable) && Globals::tokens[i + 1].is(Open_Parentheses))
			Globals::tokens[i].value = currentFunction + "$" + Globals::tokens[i].value;

		if (Globals::tokens[i].is(Variable) && currentFunctionHasVariable(Globals::tokens[i].value))
			Globals::tokens[i].type = currentFunctionGetVariableType(Globals::tokens[i].value);

		if (currentParent->is(Variable) && currentFunctionHasVariable(currentParent->value))
			currentParent->type = currentFunctionGetVariableType(currentParent->value);

		if (Globals::tokens[i].is(Line_End, Close_Body, Close_Parentheses) && wasKeyword)
		{
			wasKeyword = false;

			if (!currentParent->is(Do_While))
				currentParent = currentParent->parent;
		}


		if (currentParent == nullptr)
			break;

		else if (Globals::tokens[i].is(Open_Body, Close_Body, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses))
		{
			auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);

			if (Globals::tokens[i].is(Close_Body, Close_Bracket, Close_Parentheses))
			{
				while ((Globals::tokens[i].is(Close_Body) && !currentParent->is(Open_Body) ||
					Globals::tokens[i].is(Close_Bracket) && !currentParent->is(Open_Bracket) ||
					Globals::tokens[i].is(Close_Parentheses) && !currentParent->is(Open_Parentheses)) &&
					!currentParent->is(Innitializer, Term, Action))
				{
					currentParent = currentParent->parent;
				}

				currentParent->addChild(child);

			}

			else
				currentParent->addChild(child);

			if (Globals::tokens[i].is(Open_Body, Open_Bracket, Open_Parentheses))
				currentParent = child;

			else
			{
				currentParent = currentParent->parent;

				if (currentParent->is(Condition, Loop, LogOP, MathOP, BitOP))
					currentParent = currentParent->parent;
			}

			if (Globals::tokens[i].is(Close_Parentheses) && currentParent->is(Open_Parentheses) && currentParent->parent->is("for"))
				inFor = false;
		}

		else if (Globals::tokens[i].is(Ternary_Condition))
			handleTernary(i);

		else if (handleDefinition(i) || handleCall(i) || handleOperand(i) || handleOperator(i))
			continue;

		else if (Globals::tokens[i].is(Comparison))
			handleComparison(i);

		else if (Globals::tokens[i].is(Assignment))
			handleAssignment(i);

		else if (Globals::tokens[i].is("if", "else", "else if"))
			handleCondition(i);

		else if (!Globals::tokens[i].is(Unknown))
		{
			if (Globals::tokens[i].is("do"))
			{
				handleDoWhile(i);
				continue;
			}

			auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);

			currentParent->addChild(child);

			if (Globals::tokens[i].is(Keyword, Loop))
			{
				wasKeyword = true;
				currentParent = child;
			}

			if (Globals::tokens[i].is("for"))
			{
				inFor = true;
				handleFor(i);
			}

			else if (Globals::tokens[i].is("while") && !Globals::tokens[i].is(Do_While))
				handleWhile(i);
		}
	}

	return i;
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
	return functionHasVariable(currentFunction, varName);
}

VariableType Parser::currentFunctionGetVariableType(const std::string& varName)
{
	return getVariableType(currentFunction, varName);
}

void Parser::setVariableType(const std::string& funcName, const std::string& varName, VariableType type, bool isArg)
{
	if (!Globals::functions.contains(funcName))
		return;

	const bool existed = Globals::functions.at(funcName).variables.contains(varName);

	Globals::functions[funcName].variables[varName] = VariableInfo(Globals::functions.at(funcName).currentOffset, type, isArg);

	if (!existed)
		Globals::functions.at(funcName).currentOffset += typeByteSize.at(type);
}

void Parser::currentFunctionSetVariableType(const std::string& varName, VariableType type, bool isArg)
{
	if (!Globals::functions.contains(currentFunction))
		return;

	setVariableType(currentFunction, varName, type, isArg);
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

	removeVariable(currentFunction, varName);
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
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i].is(Type) && Globals::tokens[i + 1].is(Variable)))
		return false;

	Token temp(Globals::tokens[i + 1].value, Globals::tokens[i].line, Variable_Definition, strTypes.at(Globals::tokens[i].value));

	if (Globals::tokens[i + 2].is(Open_Parentheses))
		temp.generalType = Function_Definition;

	if (temp.is(Variable_Definition))
	{
		temp.value = currentFunction + "$" + temp.value;
		currentFunctionSetVariableType(temp.value, temp.type, isArgs);
	}

	auto* child = new TokenTreeNode(temp, isArgs, inFor);
	currentParent->addChild(child);

	if (temp.is(Function_Definition))
	{
		const FunctionInfo info(true, Globals::tokens[i].line, temp.type, child);
		Globals::functions[Globals::tokens[i + 1].value] = info;
		currentParent = child;
		currentFunction = Globals::tokens[i + 1].value;

		if (temp.type != Void)
			setVariableType("", Globals::tokens[i + 1].value + "$return", temp.type, true);

		for (; i < Globals::tokens.size(); i++)
			if (Globals::tokens[i].is(Open_Parentheses))
				break;

		if (i == Globals::tokens.size())
			std::exit(0);

		handleArguments(i);

		i -= 2;
	}

	i++;
	return true;
}

void Parser::handleArguments(size_t& i)
{
	isArgs = true;

	auto* arguments = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), isArgs, inFor);
	currentParent->addChild(arguments);
	currentParent = arguments;

	handleParentheses(i);

	currentParent = arguments->parent;

	if (arguments->children.empty())
	{
		delete arguments;

		currentParent->children.pop_back();
	}

	isArgs = false;
}

void Parser::handleAssignment(size_t& i)
{
	if (!Globals::tokens[i].is(Assignment))
		throw std::runtime_error("Must be an assignment!");

	if (currentParent->children.empty())
		throw std::runtime_error("Assignment must be to a Variable!");

	if (!currentParent->children.back()->is(Variable, Variable_Definition))
	{
		root->printTree();
		throw std::runtime_error("Assignment must be to a Value, Variable or a Function Call return!");
	}

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);
	currentParent->addChild(child);
	child->addChild(temp);

	currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, LogOP ,Value, Variable, Open_Parentheses, Close_Parentheses , Function_Call }, Globals::tokens[j].generalType))
		j++;

	if (Globals::tokens[j].is(Open_Body))
		j--;

	i = generateAST(i + 1, j + 1) - 1;

	if (Globals::tokens[i + 1].is(Line_End))
		i++;

	currentParent = child;

	if (Helper::vectorFind(assignmentOperators, currentParent->value, 1))
	{
		Token tn(currentParent->value, currentParent->line, currentParent->generalType, currentParent->type);
		tn.value.pop_back();
		tn.generalType = Lexer::getTokenType(tn.value);
		currentParent->setToken(Token("=", currentParent->line, Assignment));

		temp = new TokenTreeNode(tn, isArgs, inFor);
		temp->addChild(new TokenTreeNode(currentParent->children.front()));
		temp->addChild(currentParent->children.back());
		currentParent->setChild(temp, 1);
	}

	currentParent = child->parent;

}

void Parser::handleComparison(size_t& i)
{
	TokenTreeNode* parent = currentParent;
	auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, Variable, Value, Variable }, Globals::tokens[j].generalType))
		j++;

	i += 1;
	i = generateAST(i, j) - 1;

	currentParent = parent;
}

void Parser::handleCondition(size_t& i)
{
	auto* condition = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);
	currentParent->addChild(condition);
	currentParent = condition;

	if (Globals::tokens[i].is("else"))
		return;

	auto* term = new TokenTreeNode(Token("", Globals::tokens[i].line, Term), isArgs, inFor);
	condition->addChild(term);
	currentParent = term;

	i += 1;

	handleParentheses(i);
	currentParent = condition;
	i--;
}

void Parser::handleArgumentTernary(size_t i)
{

}

void Parser::handleNormalTernary(size_t i)
{
	size_t dividors = 0;
	size_t j = 0;
	for (j = i + 1; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j].is(Ternary_Condition))
			dividors--;

		if (Globals::tokens[j].is(Ternary_Dividor))
			dividors++;

		if (dividors == 1)
			break;
	}

	if (j >= Globals::tokens.size())
		throw std::runtime_error("Couldn't find ternary dividor which matches your code!");

	size_t lineEnd = 0;
	for (lineEnd = j; lineEnd < Globals::tokens.size(); lineEnd++)
		if (Globals::tokens[lineEnd].is(Line_End))
			break;

	lineEnd++;

	auto* lastParent = currentParent;
	lastParent->parent->removeChild(lastParent->i);

	while (currentParent->is(Assignment, Comparison, Condition, Loop, MathOP, LogOP, BitOP, Keyword))
		currentParent = currentParent->parent;

	auto* condition = new TokenTreeNode(Token("if", Globals::tokens[i].line, Condition), isArgs, inFor);
	currentParent->addChild(condition, lastParent->i);
	currentParent = condition;

	auto* term = new TokenTreeNode(Token("", Globals::tokens[i].line, Term), isArgs, inFor);
	condition->addChild(term);

	auto* comparison = lastParent->children[0];
	comparison->parent->removeChild(comparison->i);
	term->addChild(comparison);

	auto* otherBody = new TokenTreeNode(lastParent);

	auto* body = new TokenTreeNode(Token("{", Globals::tokens[i].line, Open_Body), isArgs, inFor);
	condition->addChild(body);
	body->addChild(lastParent);
	currentParent = lastParent;

	i = generateAST(i + 1, j);
	body->addChild(new TokenTreeNode(Token("}", Globals::tokens[i].line, Close_Body), isArgs, inFor));
	
	currentParent = condition->parent;
	condition = new TokenTreeNode(Token("else", condition->line, Condition), isArgs, inFor);
	currentParent->addChild(condition);

	body = new TokenTreeNode(Token("{", body->line, Open_Body), isArgs, inFor);
	condition->addChild(body);
	body->addChild(otherBody);
	currentParent = otherBody;

	i = generateAST(j + 1, lineEnd) - 1;
	body->addChild(new TokenTreeNode(Token("}", Globals::tokens[i].line, Close_Body), isArgs, inFor));
}

void Parser::handleTernary(size_t& i)
{
	if (!Globals::tokens[i].is(Ternary_Condition))
		throw std::runtime_error("The current Token isn't a ternary condition symbol!");

	if (currentParent->is(Function_Call))
		handleArgumentTernary(i);

	else
		handleNormalTernary(i);

}

bool Parser::handleParentheses(size_t& i)
{
	if (!Globals::tokens[i].is(Open_Parentheses))
		throw std::runtime_error("The current Token isn't a parentheses!");

	size_t counter = 1;

	size_t j = 0;
	for (j = i + 1; j < Globals::tokens.size() && counter != 0; j++)
	{
		if (Globals::tokens[j].is(Open_Parentheses))
			counter++;

		else if (Globals::tokens[j].is(Close_Parentheses))
			counter--;
	}

	if (counter != 0)
		return false;

	i = generateAST(i, j);

	return true;
}

bool Parser::handleCall(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i].is(Variable) && Globals::tokens[i + 1].is(Open_Parentheses)))
		return false;

	auto* child = new TokenTreeNode(Token(Globals::tokens[i].value, Globals::tokens[i].line, Function_Call), isArgs, inFor);
	currentParent->addChild(child);
	currentParent = child;

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), isArgs, inFor);
	currentParent->addChild(child);
	currentParent = child;

	i++;

	handleParentheses(i);

	currentParent = child->parent->parent;

	if (child->children.empty())
	{
		child->parent->removeChild(child->i);

		delete child;
	}

	return true;
}

void Parser::handleDecInc(size_t& i)
{
	//if (Helper::vectorFind({ Variable_Definition, Variable }, Globals::tokens[i - 1].generalType))
}

bool Parser::handleOperator(size_t& i)
{
	if (!Helper::vectorFind(bitwiseOperators, Globals::tokens[i].value) && !Helper::vectorFind(arithmeticOperators, Globals::tokens[i].value))
		return false;

	if (Helper::vectorFind({ "++", "--" }, Globals::tokens[i].value))
	{
		handleDecInc(i);
		return true;
	}

	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);
	child->addChild(temp);
	currentParent->addChild(child);
	currentParent = child;

	return true;
}

bool Parser::handleOperand(const size_t& i)
{

	if (!Helper::vectorFind({ "||", "&&" }, Globals::tokens[i].value))
		return false;

	operandsCounter++;

	while (!Helper::vectorFind({ Term, Open_Parentheses, Open_Body }, currentParent->generalType))
		currentParent = currentParent->parent;

	TokenTreeNode* temp = currentParent->children[0];
	currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], isArgs, inFor);
	currentParent->addChild(child);

	child->addChild(temp);

	currentParent = child;

	return true;
}

void Parser::handleFor(size_t& i)
{
	size_t sem1 = 0, sem2 = 0, sem3 = 0;

	for (sem1 = i; sem1 < Globals::tokens.size(); sem1++)
		if (Globals::tokens[sem1].is(Line_End))
			break;

	for (sem2 = sem1 + 1; sem2 < Globals::tokens.size(); sem2++)
		if (Globals::tokens[sem2].is(Line_End))
			break;

	for (sem3 = sem2 + 1; sem3 < Globals::tokens.size(); sem3++)
		if (Globals::tokens[sem3].is(Close_Parentheses) && sem3 + 1 < Globals::tokens.size() && Globals::tokens[sem3 + 1].is(Open_Body))
			break;

	TokenTreeNode* loop = currentParent;

	auto* innitializer = new TokenTreeNode(Token("", currentParent->line, Innitializer), isArgs, inFor);
	loop->addChild(innitializer);
	currentParent = innitializer;

	generateAST(i + 1, sem1 + 1);

	auto* term = new TokenTreeNode(Token("", currentParent->line, Term), isArgs, inFor);
	loop->addChild(term);
	currentParent = term;

	generateAST(sem1 + 1, sem2 + 1);

	auto* action = new TokenTreeNode(Token("", currentParent->line, Action), isArgs, inFor);
	loop->addChild(action);
	currentParent = action;

	generateAST(sem2 + 1, sem3);
	currentParent = loop;

	i = sem3;
}

void Parser::handleWhile(size_t& i)
{
	size_t end = 0;

	for (end = i; end < Globals::tokens.size(); end++)
		if (Globals::tokens[end].is(Close_Parentheses) && Globals::tokens[end + 1].is(Open_Body))
			break;

	TokenTreeNode* loop = currentParent;

	auto* term = new TokenTreeNode(Token("", currentParent->line, Term), isArgs, inFor);
	loop->addChild(term);
	currentParent = term;

	i = generateAST(i + 1, end);
	currentParent = loop;
}

void Parser::handleDoWhile(size_t& i)
{
	size_t bodies = 0;

	size_t j = 0;
	for (j = i + 1; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j].is(Open_Body))
			bodies++;

		else if (Globals::tokens[j].is(Close_Body))
			bodies--;

		if (bodies == 0)
			break;
	}

	if (bodies != 0)
		throw std::runtime_error("Error: No end of body found");

	const size_t endBody = j;

	j = 0;
	for (j = endBody + 1; j < Globals::tokens.size(); j++)
		if (Globals::tokens[j].is(Line_End) && Globals::tokens[j - 1].is(Close_Parentheses))
			break;

	const size_t endWhile = j + 1;

	if (endWhile >= Globals::tokens.size())
		throw std::runtime_error("Error: No match line end was found");

	Globals::tokens[endBody + 1].type = Do_While;
	auto* loop = new TokenTreeNode(Token("while", Globals::tokens[endBody + 1].line, Loop, Do_While), isArgs, inFor);
	currentParent->addChild(loop);
	currentParent = loop;

	loop->addChild(new TokenTreeNode(Token("", Globals::tokens[endBody + 1].line, Term), isArgs, inFor));
	currentParent = loop->children.back();

	const size_t end = generateAST(endBody + 2, endWhile);

	//std::fill(Globals::tokens.begin() + static_cast<long long>(endBody + 1), Globals::tokens.begin() + static_cast<long long>(endWhile), Token());

	currentParent = loop;
	const size_t from = i + 1;
	i = generateAST(from, endBody + 1);

	if (from < endBody)
		//std::fill(Globals::tokens.begin() + static_cast<long long>(from), Globals::tokens.begin() + static_cast<long long>(endBody + 1), Token());

	i = end - 1;
	currentParent = loop->parent;
	loop->type = Do_While;

}

void Parser::finalCorrections()
{
	root->printTree();

	removeNoneVariablesArguments();
	correctParentheses(root);
	correctOneChildCondition(root);
	correctOperands(root);

	for (const auto& [funcName, funcInfo] : Globals::functions)
	{
		for (const auto& [varName, varInfo] : funcInfo.variables)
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

void Parser::correctMathPriorities(TokenTreeNode* currentParent)
{
}

void Parser::correctParentheses(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (TokenTreeNode* child : currentParent->children)
		correctParentheses(child);

	if (currentParent->is(Open_Parentheses))
	{
		const TokenTreeNode* open = currentParent;

		if (open->is(Open_Parentheses) && !open->children.empty() && open->children.back()->is(Close_Parentheses) && open->parent->is(Arguments))
		{
			TokenTreeNode* parent = open->parent;
			parent->children.pop_back();

			for (const TokenTreeNode* child : open->children)
				parent->addChild(new TokenTreeNode(child));

			delete open;
		}

		else if (open->children.size() == 2 || open->children.size() == 1 && !open->children.front()->is(Close_Parentheses))
		{
			TokenTreeNode* parent = open->parent;
			auto* front = new TokenTreeNode(open->children.front());

			const size_t i = open->i;

			delete open;
			parent->setChild(front, i);
		}

		else if (open->children.size() == 1 && open->children.front()->is(Close_Parentheses) || open->children.empty())
		{
			const size_t i = currentParent->i;
			TokenTreeNode* parent = currentParent->parent;

			delete currentParent;

			parent->removeChild(i);
		}
	}

	else if (!currentParent->children.empty() && currentParent->children.back()->is(Close_Parentheses))
	{
		delete currentParent->children.back();
		currentParent->children.pop_back();
	}
}

void Parser::fixVariablesNames(TokenTreeNode* currentParent, const std::string& target, const std::string& replace)
{
	for (TokenTreeNode* child : currentParent->children)
		fixVariablesNames(child, target, replace);

	if (currentParent->is(Variable) && currentParent->value == target)
		currentParent->value = replace;

}

void Parser::correctOperands(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		correctOperands(child);

	if (Helper::vectorFind({ LogOP, Comparison }, currentParent->generalType) || Helper::vectorFind({ MathOP, BitOP }, currentParent->generalType) && !currentParent->parent->is(Assignment))
	{
		tempVars++;

		const std::string name = currentFunction + "$$temp" + std::to_string(tempVars);

		auto* assignment = new TokenTreeNode(Token("=", currentParent->line, Assignment), isArgs, inFor);
		auto* temp = new TokenTreeNode(Token(name, currentParent->line, Variable_Definition, Int), isArgs, inFor);
		currentFunctionSetVariableType(name, temp->type, temp->isArgument);

		TokenTreeNode* parent = currentParent->parent;
		const size_t i = currentParent->i;

		assignment->addChild(temp);
		assignment->addChild(currentParent);

		parent->setChild(assignment, i);
	}
}

void Parser::correctAssignment(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (TokenTreeNode* child : currentParent->children)
		correctAssignment(child);

	if (currentParent->is(Term))
		std::cout << "";

	if (currentParent->is(Innitializer, Term, Action) && !currentParent->children.empty() && currentParent->children[0]->is(Assignment))
	{
		Token tn(currentParent->children[0]->children[0]->value, currentParent->children[0]->children[0]->line, currentParent->children[0]->children[0]->generalType, currentParent->children[0]->children[0]->type);
		tn.type = currentFunctionGetVariableType(tn.value);

		TokenTreeNode* parent = currentParent;
		size_t i = 0;
		if (parent->is(Term))
		{
			parent->addChild(new TokenTreeNode(Token("", parent->line, TermAssignment), isArgs, inFor), true);
			parent = parent->children[0];
			i = 1;
		}

		auto* child = new TokenTreeNode(tn, isArgs, inFor);

		parent->addChild(new TokenTreeNode(currentParent->children[i]), true);
		currentParent->removeAndDelete(i);

		currentParent->addChild(child);
	}

	else if (currentParent->is(Assignment) && currentParent->children[1]->is(LogOP, MathOP, BitOP, Comparison))
	{
		TokenTreeNode* temp = currentParent->children[1];

		for (size_t i = 0; i < 2; i++)
		{
			if (temp->children[i]->is(Assignment))
			{
				TokenTreeNode* parent = temp;

				while (Helper::vectorFind({ Assignment, Comparison, LogOP, MathOP, BitOP }, parent->generalType) && !parent->parent->is(Open_Body) && !parent->parent->parent->is(Function_Definition))
					parent = parent->parent;

				if (parent->is(Term))
					parent = parent->children[0];

				const size_t index = parent->i;

				parent = parent->children[0];

				auto* child = new TokenTreeNode(temp->children[i]);
				parent->addChild(child, index);

				parent = temp;

				Token tn(temp->children[i]->children[0]->value, temp->children[i]->children[0]->line, temp->children[i]->children[0]->generalType, temp->children[i]->children[0]->type);
				tn.generalType = Variable;
				tn.type = currentFunctionGetVariableType(tn.value);

				child = new TokenTreeNode(tn, isArgs, inFor);

				delete parent->children[i];

				parent->setChild(child, i);
			}
		}
	}

	if (currentParent->is(Assignment) && currentParent->parent->is(Keyword))
	{
		TokenTreeNode* assignment = currentParent;
		TokenTreeNode* parent = currentParent->parent;

		parent->removeChild(currentParent->i);
		parent->addChild(new TokenTreeNode(assignment->children[0]));
		parent->parent->addChild(assignment, parent->i);
	}
}

void Parser::correctOneChildCondition(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (TokenTreeNode* child : currentParent->children)
		correctOneChildCondition(child);

	if (currentParent->is(LogOP) && currentParent->children[1]->is(Value))
	{
		TokenTreeNode* temp = currentParent->children.back();
		currentParent->children.pop_back();

		auto* child = new TokenTreeNode(Token(">", currentParent->line, Comparison), isArgs, inFor);
		child->addChild(temp);
		child->addChild(new TokenTreeNode(Token("0", currentParent->line, Value, temp->type), isArgs, inFor));
		currentParent->addChild(child);
	}
}

void Parser::changeValuesToBool(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		changeValuesToBool(child);

	if (currentParent->is(Value) && currentParent->parent != nullptr && Helper::vectorFind({ LogOP, BitOP, MathOP }, currentParent->parent->generalType))
		if (Helper::vectorFind({ Int, Double, Float, Short, Long, LongLong, LongDouble }, currentParent->type))
			std::stoi(currentParent->value) > 0 ? currentParent->value = "1" : currentParent->value = "0";
}
