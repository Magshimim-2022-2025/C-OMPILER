#include "Parser.h"

#include "Lexer.h"
#include "Helper.hpp"

static bool isArgs = false;
static bool wasKeyword = false;
static int parentheses = 0;
static int curledParentheses = 0;
static int brakets = 0;
static int line = 0;

static std::vector<Token> tokens;

static TokenTreeNode* root = new TokenTreeNode(TokenType::Unknown, "root", false, 0);
static TokenTreeNode* currentParent = root;

static std::map<std::string, FunctionInfo> functions;
static std::map<std::string, TokenType> variables;
static std::vector<std::string> errors;

void Parser::definitionsHander(int i)
{
	std::string value = tokens[i].value + " " + tokens[i + 1].value;
	TokenType type = tokens[i + 2].type == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;

	if (variables.find(tokens[i + 1].value) != variables.end())
		errors.push_back("Line " + std::to_string(line) + ": Multiple variable or function definition for name: " + tokens[i + 1].value);

	TokenTreeNode* child = new TokenTreeNode(type, value, isArgs, line);
	currentParent->addChild(child);

	if (type == TokenType::Function_Definition)
	{
		FunctionInfo info(1, line, tokens[i].type, child);
		functions.insert(std::make_pair(tokens[i + 1].value, info));
	}

	else
		variables.insert(std::make_pair(tokens[i + 1].value, strTypes.at(tokens[i].value)));

	if (type == TokenType::Function_Definition)
		currentParent = child;
}

void Parser::callingHandler(int i)
{
	TokenTreeNode* child = new TokenTreeNode(TokenType::Function_Call, tokens[i].value, false, line);
	currentParent->addChild(child);
	currentParent = child;

	child = new TokenTreeNode(TokenType::Arguments, "", false, line);
	currentParent->addChild(child);
	currentParent = child;
}

void Parser::operatorsHandler(int i)
{
	TokenTreeNode* temp = currentParent->children.back();
	currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, isArgs, line);
	currentParent->addChild(child);
	currentParent = child;

	currentParent->addChild(temp);

	if (tokens[i].value == "++" || tokens[i].value == "--")
		child = new TokenTreeNode(TokenType::Int, "0", false, line);

	else
		child = new TokenTreeNode(tokens[i + 1].type, tokens[i + 1].value, isArgs, line);

	currentParent->addChild(child);


	wasKeyword = true;

	if (Helper::vectorFind({ TokenType::Term, TokenType::Open_Parentheses }, currentParent->parent->token.type) || Helper::vectorFind({ "++", "--" }, currentParent->token.value))
		currentParent = currentParent->parent;
}

void Parser::bodiesHandler(int i)
{
	if (Helper::vectorFind({ TokenType::Close_Parentheses, TokenType::Close_Body }, tokens[i].type))
	{
		if (tokens[i].type == TokenType::Close_Parentheses)
			isArgs = false;

		if (currentParent->token.type == TokenType::Arguments)
		{
			std::string name = currentParent->parent->token.value;

			if (currentParent->token.type == TokenType::Arguments && currentParent->parent != nullptr && currentParent->parent->token.type == TokenType::Function_Definition)
				for (auto& it : currentParent->children)
					functions.at(name.substr(name.find(' ') + 1)).arguments.push_back(it->token.value);

			currentParent = currentParent->parent;

			if (currentParent->token.type == TokenType::Function_Definition)
			{
				std::string name = currentParent->token.value;
				name = name.substr(name.find(' ') + 1);

				if (functions.find(name) != functions.end())
				{
					if (i + 1 < tokens.size() && tokens[i + 1].type == TokenType::Open_Body || i + 2 < tokens.size() && tokens[i + 2].type == TokenType::Open_Body)
					{
						if (functions.at(name).stage == 1)	// Need to handle multiple functions with different arguments
							functions.at(name).stage = 2;

						else
							errors.push_back("Line " + std::to_string(currentParent->line) + ": There is already a body of a function with the name (\"" + name + "\")");
					}

					else if (i + 1 < tokens.size() && tokens[i + 1].type == TokenType::Line_End)
					{
						/*
						* need to find a way to handly multiple same function definitions
						if (functions[name].stage == 1)	// Need to handle multiple functions with different arguments
							errors.push_back("Line " + std::to_string(currentParent->line) + ": There is already a defined function with the name (\"" + name + "\")");
						
						*/

						currentParent = currentParent->parent;
					}

				}

				else
					errors.push_back("Line " + std::to_string(currentParent->line) + ": Could not find a function with the name (\"" + name + "\")");
			}

			else if (currentParent->token.type == TokenType::Function_Call)
			{
				currentParent = currentParent->parent;
			}

			return;

		}

		while (!Helper::vectorFind({ TokenType::Open_Body, TokenType::Term, TokenType::Function_Definition, TokenType::Loop, TokenType::Condition, TokenType::Arguments }, currentParent->token.type))
			currentParent = currentParent->parent;

		currentParent = currentParent->parent;

		if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, currentParent->token.type) && tokens[i].type == TokenType::Close_Body)
			currentParent = currentParent->parent;

		return;
	}

	if (currentParent->children.empty())
		return;
	
	TokenTreeNode* child = currentParent->children.back();

	if (Helper::vectorFind({ TokenType::Open_Parentheses, TokenType::Open_Body, TokenType::Term }, tokens[i].type) || Helper::vectorFind(keywords, tokens[i].value))
	{
		currentParent = child;

		if (Helper::vectorFind(keywords, tokens[i].value))
			wasKeyword = true;

		if (child->parent->token.type == TokenType::Function_Definition && child->parent->children[0] == child && child->token.type == TokenType::Open_Parentheses)
		{
			child->token = Token("", TokenType::Arguments);
			isArgs = true;
		}
	}
}

void Parser::operandsHandler(int& i)
{
	if (tokens[i].value == "&&")
	{
		currentParent = currentParent->parent;

		TokenTreeNode* newTerm = new TokenTreeNode(TokenType::Open_Body, "{", false, currentParent->line);
		currentParent->addChild(newTerm);
		currentParent = newTerm;

		newTerm = new TokenTreeNode(TokenType::Condition, "if", false, currentParent->line);
		currentParent->addChild(newTerm);
		currentParent = newTerm;

		newTerm = new TokenTreeNode(TokenType::Term, "(", false, currentParent->line);
		currentParent->addChild(newTerm);
		currentParent = newTerm;

		for (int j = i; j < tokens.size(); j++)
		{
			if (tokens[j].type == TokenType::Close_Body)
			{
				tokens.insert(tokens.begin() + j, Token("}", TokenType::Close_Body));
				break;
			}
		}
	}

	else if (tokens[i].value == "||")
	{
		TokenTreeNode* temp = currentParent;

		currentParent = currentParent->parent->parent;
		
		TokenTreeNode* newTerm = new TokenTreeNode(TokenType::Condition, "else if", false, currentParent->line);
		currentParent->addChild(newTerm);
		currentParent = newTerm;

		newTerm = new TokenTreeNode(TokenType::Term, "(", false, currentParent->line);
		currentParent->addChild(newTerm);
		currentParent = newTerm;

		int to = -1;

		for (int j = i; j < tokens.size(); j++)
		{
			if (tokens[j].value == "}")
			{
				to = j + 1;
				break;
			}
		}

		Parser::parse(tokens, i + 1, to);

		for (i += 1; i < tokens.size(); i++)
		{
			if (tokens[i].type == TokenType::Close_Parentheses || tokens[i].type == TokenType::LogOP)
			{
				if (tokens[i].type == TokenType::Close_Parentheses)
					i--;
				break;
			}
		}

		currentParent = temp;
	}
}

void Parser::findErrors(TokenTreeNode* tempParent)
{
	for (auto* child : tempParent->children)
	{
		Parser::findErrors(child);

		if (Helper::vectorFind(arithmeticOperators, child->token.value) || Helper::vectorFind(assignmentOperators, child->token.value) || Helper::vectorFind(comparisonOperators, child->token.value))
		{
			TokenType type = Parser::findOprtatorType(child);

			if (type != TokenType::Unknown)
				Parser::findAssignmentErrors(child, type);
		}
			
	}
}

TokenType Parser::findOprtatorType(TokenTreeNode* tempParent)
{
	if (tempParent->children[0]->token.type == TokenType::Variable_Definition)
		return strTypes.at(tempParent->children[0]->token.value.substr(0, tempParent->children[0]->token.value.find(' ')));

	if (tempParent->children[0]->token.type == TokenType::Variable)
	{
		if (variables.find(tempParent->children[0]->token.value) == variables.end())
		{
			if (!Helper::vectorFind(errors, "Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value))
				errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value);

			return TokenType::Unknown;
		}

		return variables.at(tempParent->children[0]->token.value);
	}

	if (!Helper::vectorFind({ TokenType::Bool, TokenType::Char, TokenType::Int, TokenType::Double, TokenType::Float, TokenType::Void, TokenType::Struct, TokenType::String }, tempParent->children[0]->token.type))
	{
		errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
		return TokenType::Unknown;
	}

	return tempParent->children[0]->token.type;
}

void Parser::findAssignmentErrors(TokenTreeNode* tempParent, TokenType type)
{
	if (tempParent == nullptr)
		return;

	TokenTreeNode* first = tempParent->children[0];
	TokenTreeNode* second = tempParent->children[1];

	TokenType firstTp = first->token.type, secondTp = second->token.type;

	if (firstTp == TokenType::Variable && variables.find(first->token.value) == variables.end())
	{
		errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + first->token.value + "\" is not defined");
		return;
	}
		
	if (secondTp == TokenType::Variable && variables.find(second->token.value) == variables.end())
	{
		errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + second->token.value + "\" is not defined");
		return;
	}

	if (secondTp == TokenType::Variable_Definition)
	{
		errors.push_back("Line " + std::to_string(first->line) + ": Variable cannot be defined inside assignment");
		return;
	}

	if (firstTp == TokenType::Variable_Definition)
		 firstTp = strTypes.at(first->token.value.substr(0, first->token.value.find(' ')));
		
	if (firstTp == TokenType::Variable)
		firstTp = variables.at(first->token.value);

	if (secondTp == TokenType::Variable)
		secondTp = variables.at(second->token.value);

	if (Helper::vectorFind(arithmeticOperators, second->token.value) || Helper::vectorFind(assignmentOperators, second->token.value) || Helper::vectorFind(comparisonOperators, second->token.value))
		Parser::findAssignmentErrors(second, type);

	if (firstTp != type)
		errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(firstTp));

	if (secondTp != type)
		errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(secondTp));

}

TokenTreeNode* Parser::parse(std::vector<Token> t, int from, int to)
{
	bool isFor = false;
	int endPart = 0;
	int tempParentheses = 0;

	tokens = t;

	if (to == -1)
	{
		for (auto& token : tokens)
		{
			switch (token.type)
			{
				case TokenType::Open_Body:
					curledParentheses++;
					break;

				case TokenType::Close_Body:
					curledParentheses--;
					break;

				case TokenType::Open_Parentheses:
					parentheses++;
					break;

				case TokenType::Close_Parentheses:
					parentheses--;
					break;

				case TokenType::Open_Bracket:
					brakets++;
					break;

				case TokenType::Close_Bracket:
					brakets--;
					break;

				default:
					break;
			}
		}

		if (parentheses != 0)
			throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? ")" : "(") + " in your code!");

		if (curledParentheses != 0)
			throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? "}" : "{") + " in your code!");

		if (brakets != 0)
			throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? "]" : "[") + " in your code!");

		if (parentheses != 0 || curledParentheses != 0 || brakets != 0)
			return currentParent;
	}

	std::vector<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	if (to == -1)
		to = tokens.size();

	for (int i = from; i < tokens.size() && i < to; i++)
	{
		if (currentParent == nullptr)
			continue;

		if (tokens[i].value == "\\n")
			line++;

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, tokens[i].type))
			while (Helper::vectorFind(twoChildren, currentParent->token.value) && currentParent->children.size() == 2)
				currentParent = currentParent->parent;

		if (i + 1 < tokens.size() && tokens[i].type == TokenType::Type && tokens[i + 1].type == TokenType::Variable)
		{
			Parser::definitionsHander(i);

			i++;
			continue;
		}

		else if (i + 1 < tokens.size() && tokens[i].type == TokenType::Variable && tokens[i + 1].type == TokenType::Open_Parentheses)
		{
			if (i - 1 > 0 && tokens[i - 1].type != TokenType::Type)
			{
				Parser::callingHandler(i);
				i++;
				continue;
			}
		}

		if (i - 2 > 0 && Helper::vectorFind({ TokenType::Variable, TokenType::Function_Call }, tokens[i].type) && tokens[i - 1].type != TokenType::Type)
		{
			if (variables.find(tokens[i].value) == variables.end())
				errors.push_back("Line " + std::to_string(line) + ": Couldn't find variable or function named: " + tokens[i].value);
		}

		if (Helper::vectorFind({ "||", "&&" }, tokens[i].value))
		{
			Parser::operandsHandler(i);
			continue;
		}
		
		if (Helper::vectorFind({ TokenType::Assignment, TokenType::Comparison, TokenType::MathOp, TokenType::BitOp }, tokens[i].type))
		{
			Parser::operatorsHandler(i);

			if (isFor && Helper::vectorFind({ "++", "--"}, currentParent->children.front()->token.value))
				i--;

			i++;


			continue;
		}

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, tokens[i].type))
		{
			if (wasKeyword)
				wasKeyword = false;		
		}

		if (tokens[i].type != TokenType::Unknown)
		{
			if (Helper::vectorFind(twoChildren, currentParent->token.value) && currentParent->children.size() == 2)
			{
				while (Helper::vectorFind(twoChildren, currentParent->token.value) && currentParent->children.size() == 2)
					currentParent = currentParent->parent;

				if (currentParent->token.type == TokenType::Open_Parentheses)
					currentParent = currentParent->parent;
			}

			if (tokens[i].type == TokenType::Open_Parentheses && i - 1 > 0 && tokens[i - 1].type == TokenType::Condition)
				tokens[i].type = TokenType::Term;

			TokenTreeNode* child = new TokenTreeNode(tokens[i].type, tokens[i].value, false, line);
			currentParent->addChild(child);

			if (!isFor)
				Parser::bodiesHandler(i);
		}

		if (tokens[i].value == "for")
		{
			isFor = true;
			endPart = 0;
			tempParentheses = 0;

			TokenTreeNode* child = new TokenTreeNode(TokenType::Counter, "", false, line);
			currentParent->addChild(child);
			currentParent = child;

			i++;
			continue;
		}

		if (isFor)
		{
			if (tokens[i].type == TokenType::Open_Parentheses || tokens[i].type == TokenType::Term)
				tempParentheses++;

			if (tokens[i].type == TokenType::Close_Parentheses)
				tempParentheses--;

			if (tokens[i].type == TokenType::Line_End)
			{
				endPart++;
				TokenTreeNode* child = nullptr;

				switch (endPart)
				{
					case 1:
						while (TokenType::Counter != currentParent->token.type)
							currentParent = currentParent->parent;

						currentParent = currentParent->parent;

						if (currentParent->children.back()->children.empty())
						{
							delete currentParent->children.back();
							currentParent->children.pop_back();
						}

						if (currentParent->token.type != TokenType::Loop)
							currentParent = currentParent->parent;

						child = new TokenTreeNode(TokenType::Term, "", false, line);
						currentParent->addChild(child);
						currentParent = child;
						break;

					case 2:
						while (currentParent->token.type != TokenType::Term)
							currentParent = currentParent->parent;

						currentParent = currentParent->parent;

						if (currentParent->children.back()->children.empty())
						{
							delete currentParent->children.back();
							currentParent->children.pop_back();
						}

						child = new TokenTreeNode(TokenType::Action, "", false, line);
						currentParent->addChild(child);
						currentParent = child;
						break;
				}
			}

			if (tempParentheses < 0 && endPart != 2)
			{
				errors.push_back("Line " + std::to_string(line) + ": There is some missing ';' in the loop.");

				while (currentParent->token.type != TokenType::Action)
					currentParent = currentParent->parent;

				currentParent = currentParent->parent;
				isFor = false;
			}

			if (tempParentheses <= 0 && endPart == 2 && tokens[i].type == TokenType::Close_Parentheses)
			{
				while (!Helper::vectorFind({ TokenType::Action}, currentParent->token.type))
					currentParent = currentParent->parent;

				currentParent = currentParent->parent;

				if (currentParent->children.back()->children.empty())
				{
					delete currentParent->children.back();
					currentParent->children.pop_back();
				}

				isFor = false;
				i--;
				i++;
				continue;
			}
		}
	}

	Parser::findErrors(root);

	for (auto& it : functions)
		if (it.second.stage == 1)
			errors.push_back("Line " + std::to_string(it.second.line) + ": Coudld not find \"" + it.first + "\"'s body");

	return root;
}

std::map<std::string, FunctionInfo> Parser::getFunctions(void)
{
	return functions;
}

std::map<std::string, TokenType> Parser::getVariables(void)
{
	return variables;
}

std::vector<std::string> Parser::getErrors(void)
{
	return errors;
}