#include "Parser.h"

#include "ErrorFinderParser.h"
#include "Lexer.h"

size_t Parser::operandsCounter = 0;

void Parser::parse(void)
{
	Globals::tabs = 0;
	Parser::generateAST();

	Parser::finalCorrections();
}

size_t Parser::generateAST(size_t from, size_t to)
{
	if (from == 0)
		ErrorFinderParser::checkParenthesis();

	if (to == -1)
		to = Globals::tokens.size();

	size_t i = from;
	for (i = from; i < Globals::tokens.size() && i < to; i++)
	{
		if (Helper::vectorFind({ Line_End, Close_Parentheses, Close_Body }, Globals::tokens[i].generalType) && Globals::currentParent->parent != nullptr && Globals::currentParent->parent->parent != nullptr && Globals::currentParent->parent->parent->token != Loop)
			Parser::handleTwoChildCommands();

		if (Globals::tokens[i] == Variable && Globals::variables.find(Globals::tokens[i].value) != Globals::variables.end())
			Globals::tokens[i].type = Globals::variables.at(Globals::tokens[i].value).first;

		if (Globals::currentParent->token == Variable && Globals::variables.find(Globals::currentParent->token.value) != Globals::variables.end())
			Globals::currentParent->token.type = Globals::variables.at(Globals::currentParent->token.value).first;

		if (Helper::vectorFind({ Line_End, Close_Body, Close_Parentheses }, Globals::tokens[i].generalType) && Globals::wasKeyword)
		{
			Globals::wasKeyword = false;
			Globals::currentParent = Globals::currentParent->parent;
		}

		if (Globals::currentParent == nullptr)
			break;

		else if (Helper::vectorFind({ Open_Body, Close_Body, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses }, Globals::tokens[i].generalType))
		{
			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
			Globals::currentParent->addChild(child);

			if (Helper::vectorFind({ Open_Body, Open_Bracket, Open_Parentheses }, Globals::tokens[i].generalType))
				Globals::currentParent = child;

			else
			{
				Globals::currentParent = Globals::currentParent->parent;

				if (Helper::vectorFind({ Condition, Loop, LogOP, MathOP, BitOP, Function_Definition }, Globals::currentParent->token.generalType))
					Globals::currentParent = Globals::currentParent->parent;
			}

			if (Globals::tokens[i] == Close_Parentheses && Globals::currentParent->token == Open_Parentheses && Globals::currentParent->parent->token == "for")
				Globals::inFor = false;
		}

		else if (Parser::handleDefinition(i) || Parser::handleCall(i) || Parser::handleOperand(i) || Parser::handleOperator(i))
			continue;

		else if (Globals::tokens[i] == Comparison)
			Parser::handleComparison(i);

		else if (Globals::tokens[i] == Assignment)
			Parser::handleAssignment(i);

		else if (Helper::vectorFind({ "if", "else", "else if" }, Globals::tokens[i].value))
			Parser::handleCondition(i);

		else if (Globals::tokens[i].generalType != Unknown)
		{
			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
			Globals::currentParent->addChild(child);

			if (Helper::vectorFind({ Keyword, Loop }, Globals::tokens[i].generalType))
			{
				Globals::wasKeyword = true;
				Globals::currentParent = child;
			}

			if (Globals::tokens[i] == "for")
			{
				Globals::inFor = true;
				Parser::handleFor(i);
			}
		}
	}

	return i;
}

void Parser::handleTwoChildCommands(void)
{
	std::deque<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	while (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
		Globals::currentParent = Globals::currentParent->parent;
}

bool Parser::handleDefinition(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i] == Type && Globals::tokens[i + 1] == Variable))
		return false;

	Token temp(Globals::tokens[i + 1].value, Globals::line, Variable_Definition, strTypes.at(Globals::tokens[i].value));

	if (Globals::tokens[i + 2] == Open_Parentheses)
		temp.generalType = Function_Definition;

	TokenTreeNode* child = new TokenTreeNode(temp, Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);

	if (temp == Function_Definition)
	{
		FunctionInfo info(1, Globals::line, temp.type, child);
		Globals::functions[Globals::tokens[i + 1].value] = info;
		Globals::currentParent = child;

		for (; i < Globals::tokens.size(); i++)
			if (Globals::tokens[i] == Open_Parentheses)
				break;

		if (i == Globals::tokens.size())
			std::exit(0);

		Parser::handleArguments(i);

		i -= 2;
	}

	else
		Globals::variables[temp.value] = std::make_pair(temp.type, 0);

	i++;
	return true;
}

void Parser::handleArguments(size_t& i)
{
	int parenthesis = 1;

	Globals::isArgs = true;

	TokenTreeNode* arguments = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(arguments);
	Globals::currentParent = arguments;

	Parser::handleParentheses(i);

	Globals::currentParent = arguments->parent;

	if (arguments->children.empty())
	{
		delete arguments;
		Globals::currentParent->children.pop_back();
	}

	Globals::isArgs = false;
}

void Parser::handleAssignment(size_t& i)
{
	if (Globals::currentParent->children.empty())
		return;

	TokenTreeNode* temp = Globals::currentParent->children.back();
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	child->addChild(temp);

	Globals::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, LogOP ,Value, Variable, Open_Parentheses, Close_Parentheses }, Globals::tokens[j].generalType))
		j++;

	i = Parser::generateAST(i + 1, j + 1) - 1;

	if (Globals::tokens[i + 1] == Line_End)
		i++;

	Globals::currentParent = child;

	if (Helper::vectorFind(assignmentOperators, Globals::currentParent->token.value, 1))
	{
		Token tn = Globals::currentParent->token;
		tn.value.pop_back();
		tn.generalType = Lexer::getTokenType(tn.value);
		Globals::currentParent->token = Token("=", Globals::currentParent->token.line, Assignment);

		temp = new TokenTreeNode(tn, Globals::isArgs, Globals::inFor);
		temp->addChild(new TokenTreeNode(Globals::currentParent->children.front()));
		temp->addChild(Globals::currentParent->children.back());
		Globals::currentParent->setChild(temp, 1);
	}

	Globals::currentParent = child->parent;

}

void Parser::handleComparison(size_t& i)
{
	TokenTreeNode* parent = Globals::currentParent;
	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	Globals::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOP, BitOP, Variable, Value, Variable }, Globals::tokens[j].generalType))
		j++;

	i += 1;
	i = Parser::generateAST(i, j) - 1;

	Globals::currentParent = parent;
}

void Parser::handleCondition(size_t& i)
{
	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, Term), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	i += 1;

	Parser::handleParentheses(i);
	Globals::currentParent = child->parent;
	i--;
}

bool Parser::handleParentheses(size_t& i)
{
	if (Globals::tokens[i] != Open_Parentheses)
		return false;

	int counter = 1;

	size_t j = 0;
	for (j = i + 1; j < Globals::tokens.size() && counter != 0; j++)
	{
		if (Globals::tokens[j] == Open_Parentheses)
			counter++;

		else if (Globals::tokens[j] == Close_Parentheses)
			counter--;
	}

	if (counter != 0)
		return false;

	i = Parser::generateAST(i, j);

	return true;
}

bool Parser::handleCall(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i] == Variable && Globals::tokens[i + 1] == Open_Parentheses))
		return false;

	if (i + 1 < Globals::tokens.size() && Globals::tokens[i] == Variable && Globals::tokens[i + 1] == Open_Parentheses)
		if (i - 1 > 0 && Globals::tokens[i - 1].generalType != Type)
			return false;

	TokenTreeNode* child = new TokenTreeNode(Token(Globals::tokens[i].value, Globals::line, Function_Call), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::line, Arguments), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	i++;
	return true;
}

void Parser::handleDecInc(size_t& i)
{
	if (Helper::vectorFind({ Variable_Definition, Variable }, Globals::tokens[i - 1].generalType))
	{ }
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

	TokenTreeNode* temp = Globals::currentParent->children.back();
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	child->addChild(temp);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	return true;
}

bool Parser::handleOperand(size_t& i)
{
	
	if (!Helper::vectorFind({ "||", "&&" }, Globals::tokens[i].value))
		return false;

	Parser::operandsCounter++;

	while (!Helper::vectorFind({ Term, Open_Parentheses, Open_Body }, Globals::currentParent->token.generalType))
		Globals::currentParent = Globals::currentParent->parent;

	TokenTreeNode* temp = Globals::currentParent->children[0];
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);

	child->addChild(temp);

	Globals::currentParent = child;
	
	return true;
}

void Parser::handleFor(size_t& i)
{
	size_t sem1 = 0, sem2 = 0, sem3 = 0;

	for (sem1 = i; sem1 < Globals::tokens.size(); sem1++)
		if (Globals::tokens[sem1] == Line_End)
			break;

	for (sem2 = sem1 + 1; sem2 < Globals::tokens.size(); sem2++)
		if (Globals::tokens[sem2] == Line_End)
			break;

	for (sem3 = sem2 + 1; sem3 < Globals::tokens.size(); sem3++)
		if (Globals::tokens[sem3] == Close_Parentheses && sem3 + 1 < Globals::tokens.size() && Globals::tokens[sem3 + 1] == Open_Body)
			break;

	sem3++;

	TokenTreeNode* loop = Globals::currentParent;

	TokenTreeNode* innitializer = new TokenTreeNode(Token("", Globals::currentParent->token.line, Innitializer), Globals::isArgs, Globals::inFor);
	loop->addChild(innitializer);
	Globals::currentParent = innitializer;
	
	Parser::generateAST(i + 1, sem1);

	TokenTreeNode* term = new TokenTreeNode(Token("", Globals::currentParent->token.line, Term), Globals::isArgs, Globals::inFor);
	loop->addChild(term);
	Globals::currentParent = term;

	Parser::generateAST(sem1, sem2);

	TokenTreeNode* action = new TokenTreeNode(Token("", Globals::currentParent->token.line, Action), Globals::isArgs, Globals::inFor);
	loop->addChild(action);
	Globals::currentParent = action;

	Parser::generateAST(sem2, sem3);

	Globals::currentParent = loop;

	i = --sem3;
}

void Parser::finalCorrections(void)
{
	Parser::removeNoneVariablesArguments(Globals::root);
	Parser::correctParentheses(Globals::root);
	Parser::correctOneChildCondition(Globals::root);
	Parser::correctOperands(Globals::root);
	Parser::correctAssignment(Globals::root);
	Parser::adjustVariablesNameToFunction(Globals::root);
}

void Parser::adjustVariablesNameToFunction(TokenTreeNode* currentParent, std::string function)
{
	if (currentParent == nullptr)
		return;

	if (currentParent->token == Function_Definition)
		function = currentParent->token.value;

	else if (currentParent->token == Variable_Definition)
	{
		std::string previous = currentParent->token.value;
		currentParent->token.value = function + "$" + currentParent->token.value;
		Globals::variables[currentParent->token.value] = Globals::variables[previous];
		Globals::variables.erase(Globals::variables.find(previous));
	}

	else if (currentParent->token == Variable && function != "")
		currentParent->token.value = function + "$" + currentParent->token.value;

	for (TokenTreeNode* child : currentParent->children)
		Parser::adjustVariablesNameToFunction(child, function);
}

void Parser::removeNoneVariablesArguments(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (TokenTreeNode* child : currentParent->children)
		Parser::removeNoneVariablesArguments(child);

	if (currentParent->parent != nullptr && currentParent->parent->token == Arguments && currentParent->token != Variable_Definition && currentParent->token != Unknown)
	{
		size_t i = currentParent->i;
		currentParent->parent->removeChild(i);
		delete currentParent;
	}

	else if (currentParent->token == Arguments && currentParent->children.empty())
	{
		size_t i = currentParent->i;
		TokenTreeNode* parent = currentParent->parent;
		delete currentParent;
		parent->removeChild(i);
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

	if (currentParent->token == Open_Parentheses)
	{
		TokenTreeNode* open = currentParent;

		if (open->token == Open_Parentheses && open->children.back()->token == Close_Parentheses && open->parent->token == Arguments)
		{
			TokenTreeNode* parent = open->parent;
			parent->children.pop_back();

			for (TokenTreeNode* child : open->children)
				parent->addChild(new TokenTreeNode(child));

			delete open;
		}

		else if (open->children.size() == 2 || open->children.size() == 1 && open->children.front()->token != Close_Parentheses)
		{
			TokenTreeNode* parent = currentParent->parent;
			TokenTreeNode* front = new TokenTreeNode(open->children.front());

			size_t i = currentParent->i;

			delete open;
			parent->setChild(front, i);
		}

		else if (open->children.size() == 1 && open->children.front()->token == Close_Parentheses || open->children.empty())
		{
			size_t i = currentParent->i;
			TokenTreeNode* parent = currentParent->parent;
			delete currentParent;
			parent->removeChild(i);
		}
	}

	else if (!currentParent->children.empty() && currentParent->children.back()->token == Close_Parentheses)
	{
		delete currentParent->children.back();
		currentParent->children.pop_back();
	}
}

void Parser::correctOperands(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::correctOperands(child);
	
	if (Helper::vectorFind({ LogOP, Comparison }, currentParent->token.generalType) || Helper::vectorFind({ MathOP, BitOP }, currentParent->token.generalType) && currentParent->parent->token != Assignment)
	{
		Globals::tempVars++;

		std::string name = "$temp" + std::to_string(Globals::tempVars);

		TokenTreeNode* assignment = new TokenTreeNode(Token("=", currentParent->token.line, Assignment), Globals::isArgs, Globals::inFor);
		TokenTreeNode* temp = new TokenTreeNode(Token(name, currentParent->token.line, Variable_Definition, Bool), Globals::isArgs, Globals::inFor);
		Globals::variables[name] = std::make_pair(Int, 0);

		TokenTreeNode* parent = currentParent->parent;
		size_t i = currentParent->i;

		assignment->addChild(temp);
		assignment->addChild(currentParent);

		parent->setChild(assignment, i);
	}

	else if (Helper::vectorFind({  }, currentParent->token.generalType))
	{
		Globals::tempVars++;

		std::string name = "$temp" + std::to_string(Globals::tempVars);

		TokenTreeNode* assignment = new TokenTreeNode(Token("=", currentParent->token.line, Assignment), Globals::isArgs, Globals::inFor);
		TokenTreeNode* temp = new TokenTreeNode(Token(name, currentParent->token.line, Variable_Definition, Bool), Globals::isArgs, Globals::inFor);
		Globals::variables[name] = std::make_pair(Int, 0);

		TokenTreeNode* parent = currentParent->parent;
		size_t i = currentParent->i;
	}
}

void Parser::correctAssignment(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::correctAssignment(child);

	if (Helper::vectorFind({ Term, Action, Innitializer }, currentParent->token.generalType) && !currentParent->children.empty() && currentParent->children[0]->token == Assignment)
	{
		TokenTreeNode* parent = currentParent;

		while (Helper::vectorFind({ Assignment, Comparison, LogOP, MathOP, BitOP, Loop, Term, Condition, Innitializer, Action }, parent->token.generalType) && parent->parent->token != Open_Body && parent->parent->parent->token != Function_Definition)
			parent = parent->parent;

		size_t index = parent->i;
		Token tn = currentParent->children[0]->children[0]->token;
		tn.generalType = Variable;
		tn.type = Globals::variables.at(tn.value).first;

		parent = parent->parent;
		
		parent->addChild(currentParent->children[0], index);
		
		currentParent->children.pop_front();

		TokenTreeNode* child = new TokenTreeNode(tn, Globals::isArgs, Globals::inFor);
		currentParent->addChild(child);
	}

	else if (currentParent->token == Assignment && Helper::vectorFind({ LogOP, Comparison, MathOP, BitOP }, currentParent->children[1]->token.generalType))
	{
		TokenTreeNode* temp = currentParent->children[1];
		
		for (size_t i = 0; i < 2; i++)
		{
			if (temp->children[i]->token == Assignment)
			{
				TokenTreeNode* parent = temp;

				while (Helper::vectorFind({ Assignment, Comparison, LogOP, MathOP, BitOP, Loop, Term, Condition, Innitializer, Action }, parent->token.generalType) && parent->parent->token != Open_Body && parent->parent->parent->token != Function_Definition)
					parent = parent->parent;

				size_t index = parent->i;

				parent = parent->parent;

				TokenTreeNode* child = new TokenTreeNode(temp->children[i]);
				parent->addChild(child, index);

				index = temp->children[i]->i;
				parent = temp;

				Token tn = temp->children[i]->children[0]->token;
				tn.generalType = Variable;
				tn.type = Globals::variables.at(tn.value).first;

				child = new TokenTreeNode(tn, Globals::isArgs, Globals::inFor);

				delete parent->children[i];
				parent->setChild(child, i);
			}
		}
	}
}

void Parser::correctOneChildCondition(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::correctOneChildCondition(child);

	if (currentParent->token == LogOP && currentParent->children[1]->token == Value)
	{
		TokenTreeNode* temp = currentParent->children.back();
		currentParent->children.pop_back();

		TokenTreeNode* child = new TokenTreeNode(Token(">", currentParent->token.line, Comparison), Globals::isArgs, Globals::inFor);
		child->addChild(temp);
		child->addChild(new TokenTreeNode(Token("0", currentParent->token.line, Value, temp->token.type), Globals::isArgs, Globals::inFor));
		currentParent->addChild(child);
	}
}

void Parser::changeValuesToBool(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
		Parser::changeValuesToBool(child);

	if (currentParent->token == Value && currentParent->parent != nullptr && Helper::vectorFind({ LogOP, BitOP, MathOP }, currentParent->parent->token.generalType))
		if (Helper::vectorFind({ Int, Double, Float, Short, Long, LongLong, LongDouble }, currentParent->token.type))
			std::stoi(currentParent->token.value) > 0 ? currentParent->token.value = "1" : currentParent->token.value = "0";
}
