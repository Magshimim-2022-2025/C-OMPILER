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
TokenTreeNode* Parser::currentParent = Parser::root;


TokenTreeNode* Parser::parse()
{
	Parser::generateAST();

	Parser::finalCorrections();

	return Parser::root;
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
		if (Helper::vectorFind({ Line_End, Close_Parentheses, Close_Body }, Globals::tokens[i].generalType) && Parser::currentParent->parent != nullptr && Parser::currentParent->parent->parent != nullptr && Parser::currentParent->parent->parent->is(Loop))
			Parser::handleTwoChildCommands();

		if (Globals::tokens[i].is(Variable) && Globals::tokens[i + 1].is(Open_Parentheses))
			Globals::tokens[i].value = Parser::currentFunction + "$" + Globals::tokens[i].value;

		if (Globals::tokens[i].is(Variable) && Parser::currentFunctionHasVariable(Globals::tokens[i].value))
			Globals::tokens[i].type = Parser::currentFunctionGetVariableType(Globals::tokens[i].value);

		if (Parser::currentParent->is(Variable) && Parser::currentFunctionHasVariable(Parser::currentParent->value))
			Parser::currentParent->type = Parser::currentFunctionGetVariableType(Parser::currentParent->value);

		if (Globals::tokens[i].is(Line_End, Close_Body, Close_Parentheses) && Parser::wasKeyword)
		{
			Parser::wasKeyword = false;
			Parser::currentParent = Parser::currentParent->parent;
		}

		if (Parser::currentParent == nullptr)
			break;

		else if (Globals::tokens[i].is(Open_Body, Close_Body, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses))
		{
			auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);

			if (Globals::tokens[i].is(Close_Body, Close_Bracket, Close_Parentheses))
			{
				while ((Globals::tokens[i].is(Close_Body) && !Parser::currentParent->is(Open_Body) ||
					Globals::tokens[i].is(Close_Bracket) && !Parser::currentParent->is(Open_Bracket) ||
					Globals::tokens[i].is(Close_Parentheses) && !Parser::currentParent->is(Open_Parentheses)) &&
					!Parser::currentParent->is(Innitializer, Term, Action))
				{
					Parser::currentParent = Parser::currentParent->parent;
				}

				Parser::currentParent->addChild(child);

			}

			else
				Parser::currentParent->addChild(child);

			if (Globals::tokens[i].is(Open_Body, Open_Bracket, Open_Parentheses))
				Parser::currentParent = child;

			else
			{
				Parser::currentParent = Parser::currentParent->parent;

				if (Parser::currentParent->is(Condition, Loop, LogOP, MathOP, BitOP, Function_Definition))
					Parser::currentParent = Parser::currentParent->parent;
			}

			if (Globals::tokens[i].is(Close_Parentheses) && Parser::currentParent->is(Open_Parentheses) && Parser::currentParent->parent->is("for"))
				Parser::inFor = false;
		}

		else if (Parser::handleDefinition(i) || Parser::handleCall(i) || Parser::handleOperand(i) || Parser::handleOperator(i))
			continue;

		else if (Globals::tokens[i].is(Comparison))
			Parser::handleComparison(i);

		else if (Globals::tokens[i].is(Assignment))
			Parser::handleAssignment(i);

		else if (Globals::tokens[i].is("if", "else", "else if"))
			Parser::handleCondition(i);

		else if (!Globals::tokens[i].is(Unknown))
		{
			auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);

			Parser::currentParent->addChild(child);

			if (Globals::tokens[i].is(Keyword, Loop))
			{
				Parser::wasKeyword = true;
				Parser::currentParent = child;
			}

			if (Globals::tokens[i].is("for"))
			{
				Parser::inFor = true;
				Parser::handleFor(i);
			}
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
	return Parser::functionHasVariable(Parser::currentFunction, varName);
}

VariableType Parser::currentFunctionGetVariableType(const std::string& varName)
{
	return Parser::getVariableType(Parser::currentFunction, varName);
}

void Parser::setVariableType(const std::string& funcName, const std::string& varName, VariableType type, bool isArg)
{
	if (!Globals::functions.contains(funcName))
		return;

	bool existed = Globals::functions.at(funcName).variables.contains(varName);

	Globals::functions[funcName].variables[varName] = VariableInfo(Globals::functions.at(funcName).currentOffset, type, isArg);

	if (!existed)
		Globals::functions.at(funcName).currentOffset += typeByteSize.at(type);
}

void Parser::currentFunctionSetVariableType(const std::string& varName, VariableType type, bool isArg)
{
	if (!Globals::functions.contains(Parser::currentFunction))
		return;

	Parser::setVariableType(Parser::currentFunction, varName, type, isArg);
}

void Parser::removeVariable(const std::string& funcName, const std::string& varName)
{
	if (!Parser::functionHasVariable(funcName, varName))
		return;

	Globals::functions[funcName].variables.erase(varName);
}

void Parser::currentFunctionRemoveVariable(const std::string& varName)
{
	if (!Parser::currentFunctionHasVariable(varName))
		return;

	Parser::removeVariable(Parser::currentFunction, varName);
}

void Parser::handleTwoChildCommands()
{
	std::deque<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	while (Helper::vectorFind(twoChildren, Parser::currentParent->value) && Parser::currentParent->children.size() == 2)
		Parser::currentParent = Parser::currentParent->parent;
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
		temp.value = Parser::currentFunction + "$" + temp.value;
		Parser::currentFunctionSetVariableType(temp.value, temp.type, Parser::isArgs);
	}

	auto* child = new TokenTreeNode(temp, Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);

	if (temp.is(Function_Definition))
	{
		const FunctionInfo info(true, Globals::tokens[i].line, temp.type, child);
		Globals::functions[Globals::tokens[i + 1].value] = info;
		Parser::currentParent = child;
		Parser::currentFunction = Globals::tokens[i + 1].value;

		if (temp.type != Void)
			Parser::setVariableType("", Globals::tokens[i + 1].value + "$return", temp.type, true);

		for (; i < Globals::tokens.size(); i++)
			if (Globals::tokens[i].is(Open_Parentheses))
				break;

		if (i == Globals::tokens.size())
			std::exit(0);

		Parser::handleArguments(i);

		i -= 2;
	}

	i++;
	return true;
}

void Parser::handleArguments(size_t& i)
{
	Parser::isArgs = true;

	auto* arguments = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(arguments);
	Parser::currentParent = arguments;

	Parser::handleParentheses(i);

	Parser::currentParent = arguments->parent;

	if (arguments->children.empty())
	{
		delete arguments;

		Parser::currentParent->children.pop_back();
	}

	Parser::isArgs = false;
}

void Parser::handleAssignment(size_t& i)
{
	if (Parser::currentParent->children.empty())
		return;

	TokenTreeNode* temp = Parser::currentParent->children.back();
	Parser::currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);
	child->addChild(temp);

	Parser::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, LogOP ,Value, Variable, Open_Parentheses, Close_Parentheses , Function_Call }, Globals::tokens[j].generalType))
		j++;

	if (Globals::tokens[j].is(Open_Body))
		j--;

	i = Parser::generateAST(i + 1, j + 1) - 1;

	if (Globals::tokens[i + 1].is(Line_End))
		i++;

	Parser::currentParent = child;

	if (Helper::vectorFind(assignmentOperators, Parser::currentParent->value, 1))
	{
		Token tn(Parser::currentParent->value, Parser::currentParent->line, Parser::currentParent->generalType, Parser::currentParent->type);
		tn.value.pop_back();
		tn.generalType = Lexer::getTokenType(tn.value);
		Parser::currentParent->setToken(Token("=", Parser::currentParent->line, Assignment));

		temp = new TokenTreeNode(tn, Parser::isArgs, Parser::inFor);
		temp->addChild(new TokenTreeNode(Parser::currentParent->children.front()));
		temp->addChild(Parser::currentParent->children.back());
		Parser::currentParent->setChild(temp, 1);
	}

	Parser::currentParent = child->parent;

}

void Parser::handleComparison(size_t& i)
{
	TokenTreeNode* parent = Parser::currentParent;
	auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	Parser::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, Variable, Value, Variable }, Globals::tokens[j].generalType))
		j++;

	i += 1;
	i = Parser::generateAST(i, j) - 1;

	Parser::currentParent = parent;
}

void Parser::handleCondition(size_t& i)
{
	auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, TempAssignments), Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, Term), Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	i += 1;

	Parser::handleParentheses(i);
	Parser::currentParent = child->parent;
	i--;

	if (Globals::tokens[i].is("else"))
		child->addChild(new TokenTreeNode(Token("1", Globals::tokens[i].line, Value), Parser::isArgs, Parser::inFor));
}

bool Parser::handleParentheses(size_t& i)
{
	if (Globals::tokens[i].is(Open_Parentheses))
		return false;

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

	i = Parser::generateAST(i, j);

	return true;
}

bool Parser::handleCall(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i].is(Variable) && Globals::tokens[i + 1].is(Open_Parentheses)))
		return false;

	auto* child = new TokenTreeNode(Token(Globals::tokens[i].value, Globals::tokens[i].line, Function_Call), Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	i++;

	Parser::handleParentheses(i);

	Parser::currentParent = child->parent->parent;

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
		Parser::handleDecInc(i);
		return true;
	}

	TokenTreeNode* temp = Parser::currentParent->children.back();
	Parser::currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);
	child->addChild(temp);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	return true;
}

bool Parser::handleOperand(const size_t& i)
{
	
	if (!Helper::vectorFind({ "||", "&&" }, Globals::tokens[i].value))
		return false;

	Parser::operandsCounter++;

	while (!Helper::vectorFind({ Term, Open_Parentheses, Open_Body }, Parser::currentParent->generalType))
		Parser::currentParent = Parser::currentParent->parent;

	TokenTreeNode* temp = Parser::currentParent->children[0];
	Parser::currentParent->children.pop_back();

	auto* child = new TokenTreeNode(Globals::tokens[i], Parser::isArgs, Parser::inFor);
	Parser::currentParent->addChild(child);

	child->addChild(temp);

	Parser::currentParent = child;
	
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

	//sem3++;

	TokenTreeNode* loop = Parser::currentParent;

	auto tempAssignments = new TokenTreeNode(Token("", Parser::currentParent->line, TempAssignments), Parser::isArgs, Parser::inFor);
	loop->addChild(tempAssignments);

	auto* innitializer = new TokenTreeNode(Token("", Parser::currentParent->line, Innitializer), Parser::isArgs, Parser::inFor);
	loop->addChild(innitializer);
	Parser::currentParent = innitializer;
	
	Parser::generateAST(i + 1, sem1);

	auto* term = new TokenTreeNode(Token("", Parser::currentParent->line, Term), Parser::isArgs, Parser::inFor);
	loop->addChild(term);
	Parser::currentParent = term;

	Parser::generateAST(sem1, sem2);

	auto* action = new TokenTreeNode(Token("", Parser::currentParent->line, Action), Parser::isArgs, Parser::inFor);
	loop->addChild(action);
	Parser::currentParent = action;

	Parser::generateAST(sem2, sem3);
	Parser::currentParent = loop;

	i = sem3;
}

void Parser::finalCorrections()
{
	Parser::removeNoneVariablesArguments();
	Parser::correctParentheses(Parser::root);
	Parser::correctOneChildCondition(Parser::root);
	Parser::correctOperands(Parser::root);

	for (const auto& [funcName, funcInfo] : Globals::functions)
	{
		for (const auto& [varName, varInfo] : funcInfo.variables)
		{
			if (!varName.ends_with("$return"))
			{
				const size_t pos = varName.rfind("$");
				std::string target = pos != std::string::npos ? varName.substr(pos + 1) : "";
				fixVariablesNames(Parser::root, target, varName);
			}
		}
	}
	Parser::correctAssignment(Parser::root);
}

void Parser::removeNoneVariablesArguments()
{
	for (TokenTreeNode* child : Parser::root->children)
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
		Parser::correctParentheses(child);

	if (currentParent->is(Open_Parentheses))
	{
		TokenTreeNode* open = currentParent;

		if (open->is(Open_Parentheses) && open->children.back()->is(Close_Parentheses) && open->parent->is(Arguments))
		{
			TokenTreeNode* parent = open->parent;
			parent->children.pop_back();

			for (TokenTreeNode* child : open->children)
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
			size_t i = currentParent->i;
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

void Parser::fixVariablesNames(TokenTreeNode *currentParent, const std::string& target, const std::string& replace)
{
	for (TokenTreeNode* child : currentParent->children)
		fixVariablesNames(child, target, replace);

	if (currentParent->is(Variable) && currentParent->value == target)
		currentParent->value = replace;

}

void Parser::correctOperands(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::correctOperands(child);
	
	if (Helper::vectorFind({ LogOP, Comparison }, currentParent->generalType) || Helper::vectorFind({ MathOP, BitOP }, currentParent->generalType) && !currentParent->parent->is(Assignment))
	{
		Parser::tempVars++;

		const std::string name = Parser::currentFunction + "$$temp" + std::to_string(Parser::tempVars);

		auto* assignment = new TokenTreeNode(Token("=", currentParent->line, Assignment), Parser::isArgs, Parser::inFor);
		auto* temp = new TokenTreeNode(Token(name, currentParent->line, Variable_Definition, Int), Parser::isArgs, Parser::inFor);
		Parser::currentFunctionSetVariableType(name, temp->type, temp->isArgument);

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
		Parser::correctAssignment(child);

	if (Helper::vectorFind({ Innitializer, Term, Action }, currentParent->generalType) && !currentParent->children.empty() && currentParent->children[0]->is(Assignment))
	{
		Token tn(currentParent->children[0]->children[0]->value, currentParent->children[0]->children[0]->line, currentParent->children[0]->children[0]->generalType, currentParent->children[0]->children[0]->type);
		tn.type = Parser::currentFunctionGetVariableType(tn.value);
		
		TokenTreeNode* parent = currentParent->parent->children.front();
		auto* child = new TokenTreeNode(tn, Parser::isArgs, Parser::inFor);

		parent->addChild(new TokenTreeNode(currentParent->children[0]));
		delete currentParent->children[0];
		currentParent->removeChild(0);

		currentParent->addChild(child);
	}

	else if (currentParent->is(Assignment) && Helper::vectorFind({ LogOP, Comparison, MathOP, BitOP }, currentParent->children[1]->generalType))
	{
		TokenTreeNode* temp = currentParent->children[1];
		
		for (size_t i = 0; i < 2; i++)
		{
			if (temp->children[i]->is(Assignment))
			{
				TokenTreeNode* parent = temp;

				while (Helper::vectorFind({ Assignment, Comparison, LogOP, MathOP, BitOP, Loop, Term, Condition, Innitializer, Action }, parent->generalType) && !parent->parent->is(Open_Body) && !parent->parent->parent->is(Function_Definition))
					parent = parent->parent;

				size_t index = parent->i;

				parent = parent->children[0];

				auto* child = new TokenTreeNode(temp->children[i]);
				parent->addChild(child, index);

				parent = temp;

				Token tn(temp->children[i]->children[0]->value, temp->children[i]->children[0]->line, temp->children[i]->children[0]->generalType, temp->children[i]->children[0]->type);
				tn.generalType = Variable;
				tn.type = Parser::currentFunctionGetVariableType(tn.value);

				child = new TokenTreeNode(tn, Parser::isArgs, Parser::inFor);

				delete parent->children[i];

				parent->setChild(child, i);
			}
		}
	}
}

void Parser::correctOneChildCondition(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (TokenTreeNode* child : currentParent->children)
		Parser::correctOneChildCondition(child);

	if (currentParent->is(LogOP) && currentParent->children[1]->is(Value))
	{
		TokenTreeNode* temp = currentParent->children.back();
		currentParent->children.pop_back();

		auto* child = new TokenTreeNode(Token(">", currentParent->line, Comparison), Parser::isArgs, Parser::inFor);
		child->addChild(temp);
		child->addChild(new TokenTreeNode(Token("0", currentParent->line, Value, temp->type), Parser::isArgs, Parser::inFor));
		currentParent->addChild(child);
	}
}

void Parser::changeValuesToBool(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::changeValuesToBool(child);

	if (currentParent->is(Value) && currentParent->parent != nullptr && Helper::vectorFind({ LogOP, BitOP, MathOP }, currentParent->parent->generalType))
		if (Helper::vectorFind({ Int, Double, Float, Short, Long, LongLong, LongDouble }, currentParent->type))
			std::stoi(currentParent->value) > 0 ? currentParent->value = "1" : currentParent->value = "0";
}
