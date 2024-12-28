#include "Parser.h"

#include "ErrorFinderParser.h"

size_t Parser::operandsCounter = 0;

void Parser::parse(void)
{
	Parser::generateAST();

	Parser::finalCorrections();
}

void Parser::generateAST(size_t from, size_t to)
{
	if (from == 0)
		ErrorFinderParser::checkParenthesis();

	if (to == -1)
		to = Globals::tokens.size();

	for (size_t i = from; i < Globals::tokens.size() && i < to; i++)
	{
		if (Helper::vectorFind({ Line_End, Close_Body, Close_Parentheses }, Globals::tokens[i].generalType) && Globals::wasKeyword)
		{
			Globals::wasKeyword = false;
			Globals::currentParent = Globals::currentParent->parent;
		}

		if (Globals::currentParent == nullptr)
			break;

		else if (Helper::vectorFind({ Open_Body, Close_Body, Open_Bracket, Close_Bracket, Open_Parentheses, Close_Parentheses }, Globals::tokens[i].generalType))
		{
			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false);
			Globals::currentParent->addChild(child);

			if (Helper::vectorFind({ Open_Body, Open_Bracket, Open_Parentheses }, Globals::tokens[i].generalType))
				Globals::currentParent = child;

			else
			{
				Globals::currentParent = Globals::currentParent->parent;

				if (Helper::vectorFind({ Condition, Loop, LogOP, MathOp, BitOp }, Globals::currentParent->token.generalType))
					Globals::currentParent = Globals::currentParent->parent;
			}
		}

		else if (Parser::handleDefinition(i) || Parser::handleCall(i) || Parser::handleOperand(i))
			continue;

		else if (Globals::tokens[i] == Comparison)
			Parser::handleComparison(i);

		else if (Globals::tokens[i] == Assignment)
			Parser::handleAssignment(i);

		else if (Helper::vectorFind({ "if", "else", "else if"}, Globals::tokens[i].value))
			Parser::handleCondition(i);

		else if (Parser::handleOperator(i))
		{
			if (false && Helper::vectorFind({ "++", "--" }, Globals::currentParent->children.front()->token.value))
				i--;

			continue;
		}

		else if (Globals::tokens[i].generalType != Unknown)
		{
			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false);
			Globals::currentParent->addChild(child);

			if (Globals::tokens[i] == Keyword)
			{
				Globals::wasKeyword = true;
				Globals::currentParent = child;
			}
		}
	}
}

bool Parser::handleDefinition(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i] == Type && Globals::tokens[i + 1] == Variable))
		return false;

	Token temp(Globals::tokens[i + 1].value, Globals::line, Variable_Definition, strTypes.at(Globals::tokens[i].value));

	if (Globals::tokens[i + 2] == Open_Parentheses)
		temp.generalType = Function_Definition;
	if (Globals::variables.find(Globals::tokens[i + 1].value) != Globals::variables.end())
		Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": Multiple variable or function definition for name: " + Globals::tokens[i + 1].value);

	TokenTreeNode* child = new TokenTreeNode(temp, Globals::isArgs);
	Globals::currentParent->addChild(child);

	if (temp == Function_Definition)
	{
		FunctionInfo info(1, Globals::line, Globals::tokens[i].generalType, child);
		Globals::functions[Globals::tokens[i + 1].value] = info;
		Globals::currentParent = child;

		i += 2;
		Parser::handleArguments(i);

		i--;
	}

	else
	{
		Globals::offset += typeByteSize.at(temp.type);
		Globals::variables[temp.value] = std::make_pair(temp.type, Globals::offset);
	}

	i++;
	return true;
}

void Parser::handleArguments(size_t& i)
{
	int parenthesis = 1;
	i++;

	TokenTreeNode* arguments = new TokenTreeNode(Token("", Globals::tokens[i].line, Arguments), true);
	Globals::currentParent->addChild(arguments);
	Globals::currentParent = arguments;

	Parser::handleParentheses(i);

	Globals::currentParent = arguments->parent;

	if (arguments->children.empty())
	{
		delete arguments;
		Globals::currentParent->children.pop_back();
	}
}

void Parser::handleAssignment(size_t& i)
{
	if (Globals::currentParent->children.empty())
		return;

	TokenTreeNode* temp = Globals::currentParent->children.back();
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false);
	Globals::currentParent->addChild(child);
	child->addChild(temp);

	Globals::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOp, BitOp, LogOP ,Value, Variable }, Globals::tokens[j].generalType))
		j++;

	Parser::generateAST(i + 1, j + 1);
	i = j;

	Globals::currentParent = child->parent;
}

void Parser::handleComparison(size_t& i)
{
	TokenTreeNode* parent = Globals::currentParent;
	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false);
	TokenTreeNode* before = parent->children.back();

	parent->children.pop_back();
	child->addChild(before);

	parent->addChild(child);

	Globals::currentParent = child;

	size_t j = i + 1;
	while (j < Globals::tokens.size() && Helper::vectorFind({ MathOp, BitOp, Variable, Value, Variable }, Globals::tokens[j].generalType))
		j++;

	i += 1;
	Parser::generateAST(i, j);
	i = j;

	Globals::currentParent = parent;

	i--;
}

void Parser::handleCondition(size_t& i)
{
	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::tokens[i].line, Term), false);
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

	Parser::generateAST(i, j);
	i = j;

	Parser::correctParentheses(Globals::root);

	return true;
}

bool Parser::handleCall(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i] == Variable && Globals::tokens[i + 1] == Open_Parentheses))
		return false;

	if (i + 1 < Globals::tokens.size() && Globals::tokens[i] == Variable && Globals::tokens[i + 1] == Open_Parentheses)
		if (i - 1 > 0 && Globals::tokens[i - 1].generalType != Type)
			return false;

	TokenTreeNode* child = new TokenTreeNode(Token(Globals::tokens[i].value, Globals::line, Function_Call), false);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	child = new TokenTreeNode(Token("", Globals::line, Arguments), false);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	i++;
	return true;
}

bool Parser::handleOperator(size_t& i)
{
	return false;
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

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs);
	Globals::currentParent->addChild(child);

	child->addChild(temp);

	Globals::currentParent = child;
	
	return true;
}

void Parser::finalCorrections(void)
{
	Parser::correctParentheses(Globals::root);

	/*	When there is a complex term the worst case is an OR term because it's splitting the tree into 2
	*	different cases and the code can handle only 1 at a time. Therefore there is a need to redo the proccess
	*	of handling the operands n times to assure that all the tree is being parsed correctly.
	*/

	for (size_t i = 0; i < Parser::operandsCounter; i++)
		Parser::correctOperands(Globals::root);

	Parser::correctOneChildCondition(Globals::root);

	Parser::correctParents(Globals::root);
}

void Parser::correctParentheses(TokenTreeNode* currentParent)
{
	if (currentParent == nullptr)
		return;

	for (int i = 0; i < currentParent->children.size(); i++)
	{
		Parser::correctParentheses(currentParent->children[i]);


		if (currentParent->children[i]->token == Open_Parentheses)
		{
			TokenTreeNode* open = currentParent->children[i];

			if (open->children.size() == 2 || open->children.size() == 1 && open->children.front()->token != Close_Parentheses)
			{
				TokenTreeNode* front = new TokenTreeNode(open->children.front());
				delete open;
				currentParent->children[i] = front;
			}

			else if (open->children.size() == 1 && open->children.front()->token == Close_Parentheses || open->children.empty())
			{
				delete currentParent->children[i];
				currentParent->children.erase(currentParent->children.begin() + i);
			}
		}

		if (currentParent->token != Open_Parentheses && !currentParent->children.empty() && currentParent->children.back()->token == Close_Parentheses)
		{
			delete currentParent->children.back();
			currentParent->children.pop_back();
		}
	}
}

void Parser::correctOperands(TokenTreeNode* currentParent)
{
	for (int i = 0; i < currentParent->children.size(); i++)
	{
		if (currentParent->children[i]->token == LogOP)
		{
			if (currentParent->children[i]->token == "&&")
				currentParent = Parser::correctAnd(currentParent, i);

			else if (currentParent->children[i]->token == "||")
				currentParent = Parser::correctOr(currentParent, i);
		}

		Parser::correctOperands(currentParent->children[i]);
	}
}

TokenTreeNode* Parser::correctAnd(TokenTreeNode* currentParent, size_t i)
{
	if (currentParent->children[i]->children.size() < 2)
		return currentParent;


	TokenTreeNode* first = new TokenTreeNode(currentParent->children[i]->children[0]);
	TokenTreeNode* second = new TokenTreeNode(currentParent->children[i]->children[1]);

	delete currentParent->children[i];

	first->parent = currentParent;
	currentParent->children[i] = first;

	if (currentParent->token == Term)
	{
		TokenTreeNode* body = currentParent->parent->children[1];
		currentParent->parent->children.pop_back();

		TokenTreeNode* child = new TokenTreeNode(Token("{", currentParent->token.line, Open_Body), false);
		currentParent->parent->addChild(child);
		currentParent = child;

		TokenTreeNode* startBody = child;

		child = new TokenTreeNode(Token("if", currentParent->token.line, Condition), false);
		currentParent->parent->children[1]->addChild(child, true);
		currentParent = child;

		child = new TokenTreeNode(Token("", currentParent->token.line, Term), false);
		currentParent->addChild(child);
		currentParent = child;

		currentParent->addChild(second);

		currentParent = currentParent->parent;
		currentParent->addChild(body);

		child = new TokenTreeNode(Token("}", currentParent->token.line, Close_Body), false);
		startBody->addChild(child);

		return body;
	}

	return currentParent;
}

TokenTreeNode* Parser::correctOr(TokenTreeNode* currentParent, size_t i)
{
	if (currentParent->children[i]->children.size() < 2)
		return currentParent;

	TokenTreeNode* first = new TokenTreeNode(currentParent->children[i]->children[0]);
	TokenTreeNode* second = new TokenTreeNode(currentParent->children[i]->children[1]);

	delete currentParent->children[i];

	currentParent->children[i] = first;
	first->parent = currentParent;

	if (currentParent->token == Term)
	{
		TokenTreeNode* body = new TokenTreeNode(currentParent->parent->children[1]);
		size_t index = currentParent->parent->i;;

		currentParent = currentParent->parent->parent;

		TokenTreeNode* child = new TokenTreeNode(Token("else if", currentParent->token.line, Condition), false);
		currentParent->parent = currentParent;
		currentParent->children.insert(currentParent->children.begin() + index + 1, child);
		currentParent = child;

		child = new TokenTreeNode(Token("", currentParent->token.line, Term), false);
		currentParent->addChild(child);
		child->addChild(second);

		currentParent->addChild(body);

		TokenTreeNode* startBody = body->parent;

		child = new TokenTreeNode(Token("}", currentParent->token.line, Close_Body), false);
		startBody->addChild(child);

		return body;
	}

	return currentParent;
}

void Parser::correctOneChildCondition(TokenTreeNode* currentParent)
{
	if (currentParent->token == Term && currentParent->children.size() == 1 && currentParent->children[0]->token == Value)
	{
		TokenTreeNode* child = new TokenTreeNode(Token(">", currentParent->token.line, Comparison), false);
		child->addChild(currentParent->children[0]);
		child->addChild(new TokenTreeNode(Token("0", currentParent->token.line, Value, currentParent->children[0]->token.type), false));
		currentParent->children.pop_front();

		currentParent->addChild(child, true);
	}

	for (TokenTreeNode* child : currentParent->children)
		Parser::correctOneChildCondition(child);
}

void Parser::correctParents(TokenTreeNode* currentParent)
{
	for (TokenTreeNode* child : currentParent->children)
	{
		child->parent = currentParent;
		Parser::correctParents(child);
	}
}
