#include "Parser2.h"

 #include "ErrorFinderParser.h"

void Parser2::handleIfParentheses(TokenTreeNode* currentParent)
{
	if (currentParent != nullptr)
	{
		std::deque<TokenTreeNode*>& children = currentParent->children;

		if (!children.empty() && children.back()->token == Close_Parentheses && !Helper::vectorFind({Open_Parentheses, Unknown}, currentParent->token.generalType))
		{
			delete children.back();
			currentParent->children.pop_back();
		}

		for (size_t i = 0; i < children.size(); i++)
		{
			Parser2::handleIfParentheses(children[i]);

			if (children[i]->token == Open_Parentheses)
			{
				std::deque<TokenTreeNode*>& parChildren = children[i]->children;

				if (parChildren.size() == 2 && parChildren.back()->token == Close_Parentheses)
				{
					TokenTreeNode* temp = children[i];
					children[i] = new TokenTreeNode(parChildren[0]);
					children[i]->parent = currentParent;
					delete temp;
				}
			}	

			if (children[i]->token == Open_Parentheses)
			{
				if (children[i]->children.size() == 1 && children[i]->children.back()->token != Close_Parentheses)
				{
					TokenTreeNode* temp1 = children[i]->children[0];
					TokenTreeNode* temp2 = children[i];

					children[i] = new TokenTreeNode(temp1);
					children[i]->parent = currentParent;
					delete temp2;
				}
			}
		}
	}
}

bool Parser2::handleIfDefinition(size_t& i)
{
	if (!(i + 1 < Globals::tokens.size() && Globals::tokens[i] == Type && Globals::tokens[i + 1] == Variable))
		return false;

	std::string value = Globals::tokens[i + 1].value;
	TokenType generalType = Globals::tokens[i + 2] == Open_Parentheses ? Function_Definition : Variable_Definition;
	TokenType type = strTypes.at(Globals::tokens[i].value);

	if (Globals::variables.find(Globals::tokens[i + 1].value) != Globals::variables.end())
		Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": Multiple variable or function definition for name: " + Globals::tokens[i + 1].value);

	TokenTreeNode* child = new TokenTreeNode(Token(value, Globals::line, generalType), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);

	if (generalType == Function_Definition)
	{
		FunctionInfo info(1, Globals::line, Globals::tokens[i].generalType, child);
		Globals::functions[Globals::tokens[i + 1].value] = info;
		Globals::currentParent = child;
	}

	else
	{
		Globals::variables[value] = std::make_pair(type, Globals::offset);
		Globals::offset += typeByteSize.at(type);
	}		

	i++;
	return true;
}

bool Parser2::handleIfCall(size_t& i)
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

bool Parser2::handleIfOperator(size_t& i)
{
	if (!Helper::vectorFind({ Assignment, Comparison, MathOP, BitOP }, Globals::tokens[i].generalType))
		return false;

	TokenTreeNode* parent = Globals::currentParent;

	TokenTreeNode* temp = Globals::currentParent->children.back();
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	Globals::currentParent->addChild(temp);

	if (Globals::tokens[i] == "++" || Globals::tokens[i] == "--")
		child = new TokenTreeNode(Token("1", Int), Globals::isArgs, Globals::inFor);

	else
		child = new TokenTreeNode(Globals::tokens[i + 1], Globals::isArgs, Globals::inFor);

	Globals::currentParent->addChild(child);


	Globals::wasKeyword = true;

	Globals::currentParent = parent;

	i++;
	return true;
}

bool Parser2::handleIfBody(size_t& i)
{
	if (Helper::vectorFind({ Close_Parentheses, Close_Body }, Globals::tokens[i].generalType))
	{
		if (Globals::tokens[i] == Close_Parentheses)
			Globals::isArgs = false;

		if (Globals::currentParent->token == Arguments)
		{
			std::string name = Globals::currentParent->parent->token.value;

			if (Globals::currentParent->token == Arguments && Globals::currentParent->parent != nullptr && Globals::currentParent->parent->token == Function_Definition)
				for (TokenTreeNode* it : Globals::currentParent->children)
					Globals::functions.at(name.substr(name.find(' ') + 1)).arguments.push_back(it->token.value);

			Globals::currentParent = Globals::currentParent->parent;

			if (Globals::currentParent->token == Function_Definition)
			{
				std::string name = Globals::currentParent->token.value;
				name = name.substr(name.find(' ') + 1);

				if (Globals::functions.find(name) != Globals::functions.end())
				{
					if (i + 1 < Globals::tokens.size() && Globals::tokens[i + 1] == Open_Body || i + 2 < Globals::tokens.size() && Globals::tokens[i + 2] == Open_Body)
					{
						if (Globals::functions.at(name).stage == 1)	// Need to handle multiple functions with different arguments
							Globals::functions.at(name).stage = 2;

						else
							Globals::errors.push_back("Line " + std::to_string(Globals::currentParent->token.line) + ": There is already a body of a function with the name (\"" + name + "\")");
					}

					else if (i + 1 < Globals::tokens.size() && Globals::tokens[i + 1] == Line_End)
					{
						/*
						* need to find a way to handly multiple same function definitions
						if (functions[name].stage == 1)	// Need to handle multiple functions with different arguments
							errors.push_back("Line " + std::to_string(currentParent->line) + ": There is already a defined function with the name (\"" + name + "\")");
						
						*/

						Globals::currentParent = Globals::currentParent->parent;
					}

				}

				else
					Globals::errors.push_back("Line " + std::to_string(Globals::currentParent->token.line) + ": Could not find a function with the name (\"" + name + "\")");
			}

			else if (Globals::currentParent->token == Function_Call)
			{
				Globals::currentParent = Globals::currentParent->parent;
			}

			return true;

		}

		if (Globals::tokens[i] == Close_Body)
			while (Globals::currentParent->token.generalType != Open_Body)
				Globals::currentParent = Globals::currentParent->parent;
				
		else if (Globals::tokens[i] == Close_Parentheses)
		{
			/*
			while (!Helper::vectorFind({ Open_Body, Term, Function_Definition, Loop, Condition, Arguments }, Globals::currentParent->token.generalType))
				Globals::currentParent = Globals::currentParent->parent;
			*/
			Globals::currentParent = Globals::currentParent->parent;
		}



		//if (Helper::vectorFind({ Condition, Loop, Function_Definition }, Globals::currentParent->token.generalType) && Globals::tokens[i] == Close_Body)
			//Globals::currentParent = Globals::currentParent->parent;

		return true;
	}

	if (Globals::currentParent->children.empty())
		return true;
	
	TokenTreeNode* child = Globals::currentParent->children.back();

	if (Helper::vectorFind({ Open_Parentheses, Open_Body, Term }, Globals::tokens[i].generalType) || Helper::vectorFind(keywords, Globals::tokens[i].value))
	{
		Globals::currentParent = child;

		if (Helper::vectorFind(keywords, Globals::tokens[i].value))
			Globals::wasKeyword = true;

		if (child->parent->token == Function_Definition && child->parent->children[0] == child && child->token == Open_Parentheses)
		{
			child->token = Token("", Arguments);
			Globals::isArgs = true;
		}
	}

	return true;
}

bool Parser2::handleIfAndOperand(size_t& i)
{
	Globals::currentParent = Globals::currentParent->parent;
	
	TokenTreeNode* newTerm = new TokenTreeNode(Token("{", Globals::currentParent->token.line, Open_Body), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("if", Globals::currentParent->token.line, Condition), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("(", Globals::currentParent->token.line, Term), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	for (size_t j = i; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j] == Close_Body)
		{
			Globals::tokens.insert(Globals::tokens.begin() + j, Token("}", Close_Body));
			break;
		}
	}

	return true;
}

bool Parser2::handleIfOrOperand(size_t& i)
{
	TokenTreeNode* temp = Globals::currentParent;

	Globals::currentParent = Globals::currentParent->parent->parent;

	TokenTreeNode* newTerm = new TokenTreeNode(Token("else if", Globals::currentParent->token.line, Condition), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("(", Globals::currentParent->token.line, Term), Globals::isArgs, Globals::inFor);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	size_t to = -1;

	for (size_t j = i; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j] == "{")
		{
			to = j - 1;
			break;
		}
	}

	Parser2::parse(i + 1, to);

	size_t newTo = -1;
	for (size_t j = i; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j] == "}")
		{
			newTo = j + 1;
			break;
		}
	}

	Globals::currentParent = Globals::currentParent->parent;
	Parser2::parse(to + 1, newTo);

	for (i += 1; i + 1 < Globals::tokens.size(); i++)
	{
		if (Globals::tokens[i + 1] == Open_Body && Globals::tokens[i] == Close_Parentheses)
		{
			break;
		}
	}

	Globals::currentParent = temp->parent;

	return true;
}

bool Parser2::handleIfOperand(size_t& i)
{
	if (!Helper::vectorFind({ "||", "&&" }, Globals::tokens[i].value))
		return false;

	if (Globals::tokens[i] == "&&")
		Parser2::handleIfAndOperand(i);

	else if (Globals::tokens[i] == "||")
		Parser2::handleIfOrOperand(i);

	return true;
}

void Parser2::parse(size_t from, size_t to)
{
	bool isFor = false;
	int endPart = 0;
	int tempParentheses = 0;

	std::deque<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	if (from == 0)
		ErrorFinderParser::checkParenthesis();

	if (to == -1)
		to = Globals::tokens.size();

	for (size_t i = from; i < Globals::tokens.size() && i < to; i++)
	{
		if (Globals::currentParent == nullptr)
			break;

		if (Globals::tokens[i] == "\\n")
		{
			Globals::line++;
			continue;
		}

		if (Parser2::handleIfDefinition(i) || Parser2::handleIfCall(i) || Parser2::handleIfOperand(i))
			continue;

		if (i - 2 > 0 && Helper::vectorFind({ Variable, Function_Call }, Globals::tokens[i].generalType) && Globals::tokens[i - 1].generalType != Type)
		{
			if (Globals::variables.find(Globals::tokens[i].value) == Globals::variables.end())
				Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": Couldn't find variable or function named: " + Globals::tokens[i].value);
		}
		
		if (Parser2::handleIfOperator(i))
		{
			if (isFor && Helper::vectorFind({ "++", "--"}, Globals::currentParent->children.front()->token.value))
				i--;

			continue;
		}

		if (Helper::vectorFind({ Line_End, Close_Parentheses }, Globals::tokens[i].generalType))
		{
			if (Globals::wasKeyword)
				Globals::wasKeyword = false;
		}

		if (Globals::tokens[i].generalType != Unknown)
		{
			if (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
			{
				while (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
					Globals::currentParent = Globals::currentParent->parent;

				if (Helper::vectorFind({ Open_Parentheses }, Globals::currentParent->token.generalType))
					Globals::currentParent = Globals::currentParent->parent;
			}

			if (Globals::tokens[i] == Open_Parentheses && i - 1 > 0 && Globals::tokens[i - 1] == Condition)
				Globals::tokens[i].generalType = Term;

			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::inFor);
			Globals::currentParent->addChild(child);

			if (!isFor)
				Parser2::handleIfBody(i);
		}

		if (Globals::tokens[i] == Close_Body)
		{
			while (Globals::currentParent->token == Open_Body)
				Globals::currentParent = Globals::currentParent->parent;

			if (Helper::vectorFind({ Condition, Loop, Function_Definition }, Globals::currentParent->token.generalType))
				Globals::currentParent = Globals::currentParent->parent;
		}

		if (Globals::tokens[i] == "for")
		{
			isFor = true;
			endPart = 0;
			tempParentheses = 0;

			TokenTreeNode* child = new TokenTreeNode(Token("", Globals::line, Innitializer), Globals::isArgs, Globals::inFor);
			Globals::currentParent->addChild(child);
			Globals::currentParent = child;

			i++;
			continue;
		}

		if (isFor)
		{
			if (Globals::tokens[i] == Open_Parentheses || Globals::tokens[i] == Term)
				tempParentheses++;

			if (Globals::tokens[i] == Close_Parentheses)
				tempParentheses--;

			if (Globals::tokens[i] == Line_End)
			{
				endPart++;
				TokenTreeNode* child = nullptr;

				switch (endPart)
				{
					case 1:
						while (Innitializer != Globals::currentParent->token.generalType)
							Globals::currentParent = Globals::currentParent->parent;

						Globals::currentParent = Globals::currentParent->parent;
						
						if (Globals::currentParent->children.back()->children.empty())
						{
							delete Globals::currentParent->children.back();
							Globals::currentParent->children.pop_back();
						}

						if (Globals::currentParent->token.generalType != Loop)
							Globals::currentParent = Globals::currentParent->parent;

						child = new TokenTreeNode(Token("", Globals::line, Term), Globals::isArgs, Globals::inFor);
						Globals::currentParent->addChild(child);
						Globals::currentParent = child;
						break;

					case 2:
						while (Globals::currentParent->token.generalType != Term)
							Globals::currentParent = Globals::currentParent->parent;
							
						Globals::currentParent = Globals::currentParent->parent;
						
						if (Globals::currentParent->children.back()->children.empty())
						{
							delete Globals::currentParent->children.back();
							Globals::currentParent->children.pop_back();
						}

						child = new TokenTreeNode(Token("", Globals::line, Action), Globals::isArgs, Globals::inFor);
						Globals::currentParent->addChild(child);
						Globals::currentParent = child;
						break;
				}
			}

			if (tempParentheses < 0 && endPart != 2)
			{
				Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": There is some missing ';' in the loop.");

				while (Globals::currentParent->token.generalType != Action)
					Globals::currentParent = Globals::currentParent->parent;

				Globals::currentParent = Globals::currentParent->parent;
				isFor = false;
			}

			if (tempParentheses <= 0 && endPart == 2 && Globals::tokens[i] == Close_Parentheses)
			{
				while (!Helper::vectorFind({ Action }, Globals::currentParent->token.generalType))
					Globals::currentParent = Globals::currentParent->parent;

				Globals::currentParent = Globals::currentParent->parent;
				
				if (Globals::currentParent->children.back()->children.empty())
				{
					delete Globals::currentParent->children.back();
					Globals::currentParent->children.pop_back();
				}

				isFor = false;
				i--;
				i++;
				continue;
			}
		}
	}

	ErrorFinderParser::findErrors(Globals::root);

	if (from == 0)
		Parser2::handleIfParentheses(Globals::root);

	for (std::pair<std::string, FunctionInfo> it : Globals::functions)
		if (it.second.stage == 1)
			Globals::errors.push_back("Line " + std::to_string(it.second.line) + ": Coudld not find \"" + it.first + "\"'s body");
}