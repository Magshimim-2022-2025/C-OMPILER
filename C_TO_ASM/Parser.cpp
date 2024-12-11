#include "Parser.h"

void Parser::findErrors(TokenTreeNode* tempParent)
{
	for (auto* child : tempParent->children)
	{
		Parser::findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->token.value) || Helper::vectorFind(assignmentOperators, child->token.value) || Helper::vectorFind(comparisonOperators, child->token.value))
		{
			TokenType generalType = Parser::findOprtatorType(child);

			if (generalType != TokenType::Unknown)
				Parser::findAssignmentErrors(child, generalType);
		}

	}
}

TokenType Parser::findOprtatorType(TokenTreeNode* tempParent)
{
	if (tempParent->children[0]->token.generalType == TokenType::Variable_Definition)
		return tempParent->children[0]->token.type;

	if (tempParent->children[0]->token.generalType == TokenType::Variable)
	{
		if (Globals::variables.find(tempParent->children[0]->token.value) == Globals::variables.end())
		{
			if (!Helper::vectorFind(Globals::errors, "Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value))
				Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value);

			return TokenType::Unknown;
		}

		return Globals::variables.at(tempParent->children[0]->token.value).first;
	}

	if (!Helper::vectorFind({ TokenType::Bool, TokenType::Char, TokenType::Int, TokenType::Double, TokenType::Float, TokenType::Void, TokenType::Struct, TokenType::String }, tempParent->children[0]->token.generalType))
	{
		Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
		return TokenType::Unknown;
	}

	return tempParent->children[0]->token.generalType;
}

void Parser::findAssignmentErrors(TokenTreeNode* tempParent, TokenType generalType)
{
	if (tempParent == nullptr)
		return;

	TokenTreeNode* first = tempParent->children[0];
	TokenTreeNode* second = tempParent->children[1];

	TokenType firstTp = first->token.generalType, secondTp = second->token.generalType;

	if (firstTp == TokenType::Variable && Globals::variables.find(first->token.value) == Globals::variables.end())
	{
		Globals::errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + first->token.value + "\" is not defined");
		return;
	}

	if (secondTp == TokenType::Variable && Globals::variables.find(second->token.value) == Globals::variables.end())
	{
		Globals::errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + second->token.value + "\" is not defined");
		return;
	}

	if (secondTp == TokenType::Variable_Definition)
	{
		Globals::errors.push_back("Line " + std::to_string(first->line) + ": Variable cannot be defined inside assignment");
		return;
	}

	if (firstTp == TokenType::Variable_Definition)
		firstTp = strTypes.at(first->token.value.substr(0, first->token.value.find(' ')));

	if (firstTp == TokenType::Variable)
		firstTp = Globals::variables.at(first->token.value).first;

	if (secondTp == TokenType::Variable)
		secondTp = Globals::variables.at(second->token.value).first;

	if (Helper::vectorFind(arithmeticOperators, second->token.value) || Helper::vectorFind(assignmentOperators, second->token.value) || Helper::vectorFind(comparisonOperators, second->token.value))
		Parser::findAssignmentErrors(second, generalType);

	if (firstTp != generalType)
		Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + stringTypes.at(generalType) + ", " + stringTypes.at(firstTp));

	if (secondTp != generalType)
		Globals::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + stringTypes.at(generalType) + ", " + stringTypes.at(secondTp));

}

void Parser::definitionsHander(size_t i)
{
	std::string value = Globals::tokens[i + 1].value;
	TokenType generalType = Globals::tokens[i + 2].generalType == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;
	TokenType type = strTypes.at(Globals::tokens[i].value);

	if (Globals::variables.find(Globals::tokens[i + 1].value) != Globals::variables.end())
		Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": Multiple variable or function definition for name: " + Globals::tokens[i + 1].value);

	TokenTreeNode* child = new TokenTreeNode(Token(value, generalType), Globals::isArgs, Globals::line);
	Globals::currentParent->addChild(child);

	if (generalType == TokenType::Function_Definition)
	{
		FunctionInfo info(1, Globals::line, Globals::tokens[i].generalType, child);
		Globals::functions.insert(std::make_pair(Globals::tokens[i + 1].value, info));
	}

	else
		Globals::variables[value] = std::make_pair(type, TokenType::Unknown);

	if (generalType == TokenType::Function_Definition)
		Globals::currentParent = child;
}

void Parser::callingHandler(size_t i)
{
	TokenTreeNode* child = new TokenTreeNode(Token(Globals::tokens[i].value, TokenType::Function_Call), false, Globals::line);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	child = new TokenTreeNode(Token("", TokenType::Arguments), false, Globals::line);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;
}

void Parser::operatorsHandler(size_t i)
{
	TokenTreeNode* temp = Globals::currentParent->children.back();
	Globals::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], Globals::isArgs, Globals::line);
	Globals::currentParent->addChild(child);
	Globals::currentParent = child;

	Globals::currentParent->addChild(temp);

	if (Globals::tokens[i].value == "++" || Globals::tokens[i].value == "--")
		child = new TokenTreeNode(Token("1", TokenType::Int), false, Globals::line);

	else
		child = new TokenTreeNode(Globals::tokens[i + 1], Globals::isArgs, Globals::line);

	Globals::currentParent->addChild(child);


	Globals::wasKeyword = true;

	if (Helper::vectorFind({ TokenType::Term, TokenType::Open_Parentheses }, Globals::currentParent->parent->token.generalType) || Helper::vectorFind({ "++", "--" }, Globals::currentParent->token.value))
		Globals::currentParent = Globals::currentParent->parent;
}

void Parser::bodiesHandler(size_t i)
{
	if (Helper::vectorFind({ TokenType::Close_Parentheses, TokenType::Close_Body }, Globals::tokens[i].generalType))
	{
		if (Globals::tokens[i].generalType == TokenType::Close_Parentheses)
			Globals::isArgs = false;

		if (Globals::currentParent->token.generalType == TokenType::Arguments)
		{
			std::string name = Globals::currentParent->parent->token.value;

			if (Globals::currentParent->token.generalType == TokenType::Arguments && Globals::currentParent->parent != nullptr && Globals::currentParent->parent->token.generalType == TokenType::Function_Definition)
				for (auto& it : Globals::currentParent->children)
					Globals::functions.at(name.substr(name.find(' ') + 1)).arguments.push_back(it->token.value);

			Globals::currentParent = Globals::currentParent->parent;

			if (Globals::currentParent->token.generalType == TokenType::Function_Definition)
			{
				std::string name = Globals::currentParent->token.value;
				name = name.substr(name.find(' ') + 1);

				if (Globals::functions.find(name) != Globals::functions.end())
				{
					if (i + 1 < Globals::tokens.size() && Globals::tokens[i + 1].generalType == TokenType::Open_Body || i + 2 < Globals::tokens.size() && Globals::tokens[i + 2].generalType == TokenType::Open_Body)
					{
						if (Globals::functions.at(name).stage == 1)	// Need to handle multiple functions with different arguments
							Globals::functions.at(name).stage = 2;

						else
							Globals::errors.push_back("Line " + std::to_string(Globals::currentParent->line) + ": There is already a body of a function with the name (\"" + name + "\")");
					}

					else if (i + 1 < Globals::tokens.size() && Globals::tokens[i + 1].generalType == TokenType::Line_End)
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
					Globals::errors.push_back("Line " + std::to_string(Globals::currentParent->line) + ": Could not find a function with the name (\"" + name + "\")");
			}

			else if (Globals::currentParent->token.generalType == TokenType::Function_Call)
			{
				Globals::currentParent = Globals::currentParent->parent;
			}

			return;

		}

		while (!Helper::vectorFind({ TokenType::Open_Body, TokenType::Term, TokenType::Function_Definition, TokenType::Loop, TokenType::Condition, TokenType::Arguments }, Globals::currentParent->token.generalType))
			Globals::currentParent = Globals::currentParent->parent;

		Globals::currentParent = Globals::currentParent->parent;

		if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, Globals::currentParent->token.generalType) && Globals::tokens[i].generalType == TokenType::Close_Body)
			Globals::currentParent = Globals::currentParent->parent;

		return;
	}

	if (Globals::currentParent->children.empty())
		return;
	
	TokenTreeNode* child = Globals::currentParent->children.back();

	if (Helper::vectorFind({ TokenType::Open_Parentheses, TokenType::Open_Body, TokenType::Term }, Globals::tokens[i].generalType) || Helper::vectorFind(keywords, Globals::tokens[i].value))
	{
		Globals::currentParent = child;

		if (Helper::vectorFind(keywords, Globals::tokens[i].value))
			Globals::wasKeyword = true;

		if (child->parent->token.generalType == TokenType::Function_Definition && child->parent->children[0] == child && child->token.generalType == TokenType::Open_Parentheses)
		{
			child->token = Token("", TokenType::Arguments);
			Globals::isArgs = true;
		}
	}
}

void Parser::handleAndOperand(size_t i)
{
	Globals::currentParent = Globals::currentParent->parent;

	TokenTreeNode* newTerm = new TokenTreeNode(Token("{", TokenType::Open_Body), false, Globals::currentParent->line);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("if", TokenType::Condition), false, Globals::currentParent->line);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("(", TokenType::Term), false, Globals::currentParent->line);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	for (size_t j = i; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j].generalType == TokenType::Close_Body)
		{
			Globals::tokens.insert(Globals::tokens.begin() + j, Token("}", TokenType::Close_Body));
			break;
		}
	}
}

void Parser::handleOrOperand(size_t& i)
{
	TokenTreeNode* temp = Globals::currentParent;

	Globals::currentParent = Globals::currentParent->parent->parent;

	TokenTreeNode* newTerm = new TokenTreeNode(Token("else if", TokenType::Condition), false, Globals::currentParent->line);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	newTerm = new TokenTreeNode(Token("(", TokenType::Term), false, Globals::currentParent->line);
	Globals::currentParent->addChild(newTerm);
	Globals::currentParent = newTerm;

	size_t to = -1;

	for (size_t j = i; j < Globals::tokens.size(); j++)
	{
		if (Globals::tokens[j].value == "}")
		{
			to = j + 1;
			break;
		}
	}

	Parser::parse(i + 1, to);

	for (i += 1; i < Globals::tokens.size(); i++)
	{
		if (Globals::tokens[i].generalType == TokenType::Close_Parentheses || Globals::tokens[i].generalType == TokenType::LogOP)
		{
			if (Globals::tokens[i].generalType == TokenType::Close_Parentheses)
				i--;
			break;
		}
	}

	Globals::currentParent = temp;
}

void Parser::operandsHandler(size_t& i)
{
	if (Globals::tokens[i].value == "&&")
		Parser::handleAndOperand(i);

	else if (Globals::tokens[i].value == "||")
		Parser::handleOrOperand(i);
}

void Parser::hasAllParentheses(void)
{
	for (auto& token : Globals::tokens)
	{
		switch (token.generalType)
		{
		case TokenType::Open_Body:
			Globals::curledParentheses++;
			break;

		case TokenType::Close_Body:
			Globals::curledParentheses--;
			break;

		case TokenType::Open_Parentheses:
			Globals::parentheses++;
			break;

		case TokenType::Close_Parentheses:
			Globals::parentheses--;
			break;

		case TokenType::Open_Bracket:
			Globals::brakets++;
			break;

		case TokenType::Close_Bracket:
			Globals::brakets--;
			break;

		default:
			break;
		}
	}

	if (Globals::parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? ")" : "(") + " in your code!");

	if (Globals::curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? "}" : "{") + " in your code!");

	if (Globals::brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((Globals::parentheses > 0) ? "]" : "[") + " in your code!");
}

void Parser::parse(size_t from, size_t to)
{
	bool isFor = false;
	int endPart = 0;
	int tempParentheses = 0;

	if (to == -1)
	{
		Parser::hasAllParentheses();
	}

	std::vector<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	if (to == -1)
		to = Globals::tokens.size();

	for (size_t i = from; i < Globals::tokens.size() && i < to; i++)
	{
		if (Globals::currentParent == nullptr)
			continue;

		if (Globals::tokens[i].value == "\\n")
			Globals::line++;

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, Globals::tokens[i].generalType))
			while (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
				Globals::currentParent = Globals::currentParent->parent;

		if (i + 1 < Globals::tokens.size() && Globals::tokens[i].generalType == TokenType::Type && Globals::tokens[i + 1].generalType == TokenType::Variable)
		{
			Parser::definitionsHander(i);

			i++;
			continue;
		}

		else if (i + 1 < Globals::tokens.size() && Globals::tokens[i].generalType == TokenType::Variable && Globals::tokens[i + 1].generalType == TokenType::Open_Parentheses)
		{
			if (i - 1 > 0 && Globals::tokens[i - 1].generalType != TokenType::Type)
			{
				Parser::callingHandler(i);
				i++;
				continue;
			}
		}

		if (i - 2 > 0 && Helper::vectorFind({ TokenType::Variable, TokenType::Function_Call }, Globals::tokens[i].generalType) && Globals::tokens[i - 1].generalType != TokenType::Type)
		{
			if (Globals::variables.find(Globals::tokens[i].value) == Globals::variables.end())
				Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": Couldn't find variable or function named: " + Globals::tokens[i].value);
		}

		if (Helper::vectorFind({ "||", "&&" }, Globals::tokens[i].value))
		{
			Parser::operandsHandler(i);
			continue;
		}
		
		if (Helper::vectorFind({ TokenType::Assignment, TokenType::Comparison, TokenType::MathOp, TokenType::BitOp }, Globals::tokens[i].generalType))
		{
			Parser::operatorsHandler(i);

			if (isFor && Helper::vectorFind({ "++", "--"}, Globals::currentParent->children.front()->token.value))
				i--;

			i++;


			continue;
		}

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, Globals::tokens[i].generalType))
		{
			if (Globals::wasKeyword)
				Globals::wasKeyword = false;
		}

		if (Globals::tokens[i].generalType != TokenType::Unknown)
		{
			if (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
			{
				while (Helper::vectorFind(twoChildren, Globals::currentParent->token.value) && Globals::currentParent->children.size() == 2)
					Globals::currentParent = Globals::currentParent->parent;

				if (Globals::currentParent->token.generalType == TokenType::Open_Parentheses)
					Globals::currentParent = Globals::currentParent->parent;
			}

			if (Globals::tokens[i].generalType == TokenType::Open_Parentheses && i - 1 > 0 && Globals::tokens[i - 1].generalType == TokenType::Condition)
				Globals::tokens[i].generalType = TokenType::Term;

			TokenTreeNode* child = new TokenTreeNode(Globals::tokens[i], false, Globals::line);
			Globals::currentParent->addChild(child);

			if (!isFor)
				Parser::bodiesHandler(i);
		}

		if (Globals::tokens[i].value == "for")
		{
			isFor = true;
			endPart = 0;
			tempParentheses = 0;

			TokenTreeNode* child = new TokenTreeNode(Token("", TokenType::Counter), false, Globals::line);
			Globals::currentParent->addChild(child);
			Globals::currentParent = child;

			i++;
			continue;
		}

		if (isFor)
		{
			if (Globals::tokens[i].generalType == TokenType::Open_Parentheses || Globals::tokens[i].generalType == TokenType::Term)
				tempParentheses++;

			if (Globals::tokens[i].generalType == TokenType::Close_Parentheses)
				tempParentheses--;

			if (Globals::tokens[i].generalType == TokenType::Line_End)
			{
				endPart++;
				TokenTreeNode* child = nullptr;

				switch (endPart)
				{
					case 1:
						while (TokenType::Counter != Globals::currentParent->token.generalType)
							Globals::currentParent = Globals::currentParent->parent;

						Globals::currentParent = Globals::currentParent->parent;

						if (Globals::currentParent->children.back()->children.empty())
						{
							delete Globals::currentParent->children.back();
							Globals::currentParent->children.pop_back();
						}

						if (Globals::currentParent->token.generalType != TokenType::Loop)
							Globals::currentParent = Globals::currentParent->parent;

						child = new TokenTreeNode(Token("", TokenType::Term), false, Globals::line);
						Globals::currentParent->addChild(child);
						Globals::currentParent = child;
						break;

					case 2:
						while (Globals::currentParent->token.generalType != TokenType::Term)
							Globals::currentParent = Globals::currentParent->parent;

						Globals::currentParent = Globals::currentParent->parent;

						if (Globals::currentParent->children.back()->children.empty())
						{
							delete Globals::currentParent->children.back();
							Globals::currentParent->children.pop_back();
						}

						child = new TokenTreeNode(Token("", TokenType::Action), false, Globals::line);
						Globals::currentParent->addChild(child);
						Globals::currentParent = child;
						break;
				}
			}

			if (tempParentheses < 0 && endPart != 2)
			{
				Globals::errors.push_back("Line " + std::to_string(Globals::line) + ": There is some missing ';' in the loop.");

				while (Globals::currentParent->token.generalType != TokenType::Action)
					Globals::currentParent = Globals::currentParent->parent;

				Globals::currentParent = Globals::currentParent->parent;
				isFor = false;
			}

			if (tempParentheses <= 0 && endPart == 2 && Globals::tokens[i].generalType == TokenType::Close_Parentheses)
			{
				while (!Helper::vectorFind({ TokenType::Action}, Globals::currentParent->token.generalType))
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

	Parser::findErrors(Globals::root);

	for (auto& it : Globals::functions)
		if (it.second.stage == 1)
			Globals::errors.push_back("Line " + std::to_string(it.second.line) + ": Coudld not find \"" + it.first + "\"'s body");
}