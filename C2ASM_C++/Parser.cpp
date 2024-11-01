#include "Parser.h"

#include "Lexer.h"
#include "Helper.hpp"

bool Parser::isArgs = false;
bool Parser::wasKeyword = false;
int Parser::parentheses = 0;
int Parser::curledParentheses = 0;
int Parser::brakets = 0;
int Parser::line = 0;

std::vector<Token> Parser::tokens;

TokenTreeNode* Parser::root = new TokenTreeNode(TokenType::Unknown, "root", false, 0);
TokenTreeNode* Parser::currentParent = Parser::root;
std::map<std::string, std::pair<enum TokenType, bool>> Parser::variables;
std::vector<std::string> Parser::errors;

void Parser::definitionsHander(int i)
{
	std::string value = Parser::tokens[i].value + " " + Parser::tokens[i + 1].value;
	TokenType type = Parser::tokens[i + 2].type == TokenType::Open_Parentheses ? TokenType::Function_Definition : TokenType::Variable_Definition;

	if (Parser::variables.find(Parser::tokens[i + 1].value) != Parser::variables.end())
		Parser::errors.push_back("Line " + std::to_string(line) + ": Multiple variable or function definition for name: " + Parser::tokens[i + 1].value);

	TokenTreeNode* child = new TokenTreeNode(type, value, Parser::isArgs, Parser::line);
	Parser::currentParent->addChild(child);

	Parser::variables.insert(std::make_pair(Parser::tokens[i + 1].value, std::make_pair(strTypes.at(Parser::tokens[i].value), type == TokenType::Function_Definition)));

	if (type == TokenType::Function_Definition)
		Parser::currentParent = child;
}

void Parser::operatorsHandler(int i)
{
	TokenTreeNode* temp = Parser::currentParent->children.back();
	Parser::currentParent->children.pop_back();

	TokenTreeNode* child = new TokenTreeNode(Parser::tokens[i].type, Parser::tokens[i].value, Parser::isArgs, Parser::line);
	Parser::currentParent->addChild(child);
	Parser::currentParent = child;

	Parser::currentParent->addChild(temp);

	if (Parser::tokens[i].value == "++" || Parser::tokens[i].value == "--")
		child = new TokenTreeNode(TokenType::Int, "0", false, Parser::line);

	else
		child = new TokenTreeNode(Parser::tokens[i + 1].type, Parser::tokens[i + 1].value, Parser::isArgs, Parser::line);

	Parser::currentParent->addChild(child);


	Parser::wasKeyword = true;

	if (Parser::currentParent->parent->token.type == TokenType::Open_Parentheses || Helper::vectorFind( { "++", "--" }, Parser::currentParent->token.value))
		Parser::currentParent = Parser::currentParent->parent;
}

void Parser::bodiesHandler(int i)
{
	if (Helper::vectorFind({ TokenType::Close_Parentheses, TokenType::Close_Body }, Parser::tokens[i].type))
	{
		if (Parser::tokens[i].type == TokenType::Close_Parentheses)
			Parser::isArgs = false;

		if (Parser::currentParent->token.type == TokenType::Arguments)
		{
			Parser::currentParent = Parser::currentParent->parent;

			if (Parser::currentParent->children.back()->children.empty())
			{
				delete Parser::currentParent->children.back();
				Parser::currentParent->children.pop_back();
			}

			return;
		}

		while (!Helper::vectorFind({ TokenType::Open_Body, TokenType::Open_Parentheses, TokenType::Function_Definition, TokenType::Loop, TokenType::Condition, TokenType::Arguments }, Parser::currentParent->token.type))
			Parser::currentParent = Parser::currentParent->parent;

		Parser::currentParent = Parser::currentParent->parent;

		if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, Parser::currentParent->token.type) && Parser::tokens[i].type == TokenType::Close_Body)
			Parser::currentParent = Parser::currentParent->parent;

		return;
	}

	if (Parser::currentParent->children.empty())
		return;
	
	TokenTreeNode* child = Parser::currentParent->children.back();

	if (Helper::vectorFind({ TokenType::Open_Parentheses, TokenType::Open_Body }, Parser::tokens[i].type) || Helper::vectorFind(keywords, Parser::tokens[i].value))
	{
		Parser::currentParent = child;

		if (Helper::vectorFind(keywords, Parser::tokens[i].value))
			Parser::wasKeyword = true;

		if (child->parent->token.type == TokenType::Function_Definition && child->parent->children[0] == child && child->token.type == TokenType::Open_Parentheses)
		{
			child->token = Token("", TokenType::Arguments);
			Parser::isArgs = true;
		}
	}
}

void Parser::operandsHandler(int i)
{
	TokenTreeNode* temp = new TokenTreeNode(TokenType::LogOP, Parser::tokens[i].value, false, line);;
	TokenTreeNode* back = nullptr;

	if (Helper::vectorFind(comparisonOperators, Parser::currentParent->token.value))
	{
		back = Parser::currentParent;
		back->parent->children.pop_back();

		back->parent->addChild(temp);
		Parser::currentParent = temp;
		Parser::currentParent->addChild(back);
	}

	else
	{
		back = Parser::currentParent->children.back();
		Parser::currentParent->children.pop_back();

		currentParent->addChild(temp);
		currentParent = temp;
		currentParent->addChild(back);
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
		if (Parser::variables.find(tempParent->children[0]->token.value) == Parser::variables.end())
		{
			if (!Helper::vectorFind(Parser::errors, "Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value))
				Parser::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Couldn't find variable or function named: " + tempParent->children[0]->token.value);

			return TokenType::Unknown;
		}

		return Parser::variables.at(tempParent->children[0]->token.value).first;
	}

	if (!Helper::vectorFind({ TokenType::Bool, TokenType::Char, TokenType::Int, TokenType::Double, TokenType::Float, TokenType::Void, TokenType::Struct, TokenType::String }, tempParent->children[0]->token.type))
	{
		Parser::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Assignment or mathematical functions must start with a value or a variable!");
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

	if (firstTp == TokenType::Variable && Parser::variables.find(first->token.value) == Parser::variables.end())
	{
		Parser::errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + first->token.value + "\" is not defined");
		return;
	}
		
	if (secondTp == TokenType::Variable && Parser::variables.find(second->token.value) == Parser::variables.end())
	{
		Parser::errors.push_back("Line " + std::to_string(first->line) + ": Variable \"" + second->token.value + "\" is not defined");
		return;
	}

	if (secondTp == TokenType::Variable_Definition)
	{
		Parser::errors.push_back("Line " + std::to_string(first->line) + ": Variable cannot be defined inside assignment");
		return;
	}

	if (firstTp == TokenType::Variable_Definition)
		 firstTp = strTypes.at(first->token.value.substr(0, first->token.value.find(' ')));
		
	if (firstTp == TokenType::Variable)
		firstTp = Parser::variables.at(first->token.value).first;

	if (secondTp == TokenType::Variable)
		secondTp = Parser::variables.at(second->token.value).first;

	if (Helper::vectorFind(arithmeticOperators, second->token.value) || Helper::vectorFind(assignmentOperators, second->token.value) || Helper::vectorFind(comparisonOperators, second->token.value))
		Parser::findAssignmentErrors(second, type);

	if (firstTp != type)
		Parser::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(firstTp));

	if (secondTp != type)
		Parser::errors.push_back("Line " + std::to_string(tempParent->children[0]->line) + ": Illegal to operate on different types: " + TokenTypestr.at(type) + ", " + TokenTypestr.at(secondTp));

}

TokenTreeNode* Parser::parse(std::vector<Token> t)
{
	bool isFor = false;
	int endPart = 0;
	int tempParentheses = 0;

	Parser::tokens = t;

	for (auto& token : Parser::tokens)
	{
		switch (token.type)
		{
		case TokenType::Open_Body:
			Parser::curledParentheses++;
			break;

		case TokenType::Close_Body:
			Parser::curledParentheses--;
			break;

		case TokenType::Open_Parentheses:
			Parser::parentheses++;
			break;

		case TokenType::Close_Parentheses:
			Parser::parentheses--;
			break;

		case TokenType::Open_Bracket:
			Parser::brakets++;
			break;

		case TokenType::Close_Bracket:
			Parser::brakets--;
			break;

		default:
			break;
		}
	}

	if (Parser::parentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? ")" : "(") + " in your code!");

	if (Parser::curledParentheses != 0)
		throw std::runtime_error("There is not enough " + std::string((Parser::parentheses > 0) ? "}" : "{") + " in your code!");

	if (Parser::brakets != 0)
		throw std::runtime_error("There is not enough " + std::string((parentheses > 0) ? "]" : "[") + " in your code!");

	std::vector<std::string> twoChildren = operators;
	twoChildren.insert(twoChildren.end(), comparisonOperators.begin(), comparisonOperators.end());
	twoChildren.insert(twoChildren.end(), logicalOperators.begin(), logicalOperators.end());
	twoChildren.insert(twoChildren.end(), assignmentOperators.begin(), assignmentOperators.end());

	for (int i = 0; i < Parser::tokens.size(); i++)
	{
		if (Parser::currentParent == nullptr)
			continue;

		if (Parser::tokens[i].value == "\\n")
			Parser::line++;

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, Parser::tokens[i].type))
			while (Helper::vectorFind(twoChildren, Parser::currentParent->token.value) && Parser::currentParent->children.size() == 2)
				Parser::currentParent = Parser::currentParent->parent;

		if (i + 2 < Parser::tokens.size() && Parser::tokens[i].type == TokenType::Type && Parser::tokens[i + 1].type == TokenType::Variable)
		{
			Parser::definitionsHander(i);

			i++;
			continue;
		}

		if (i - 2 > 0 && Helper::vectorFind({ TokenType::Variable, TokenType::Function_Call }, Parser::tokens[i].type) && Parser::tokens[i - 1].type != TokenType::Type)
		{
			if (Parser::variables.find(Parser::tokens[i].value) == Parser::variables.end())
				Parser::errors.push_back("Line " + std::to_string(line) + ": Couldn't find variable or function named: " + Parser::tokens[i].value);
		}

		if (Helper::vectorFind({ "||", "&&" }, Parser::tokens[i].value))
		{
			Parser::operandsHandler(i);
			continue;
		}
		
		if (Helper::vectorFind({ TokenType::Assignment, TokenType::Comparison, TokenType::MathOp, TokenType::BitOp }, Parser::tokens[i].type))
		{
			Parser::operatorsHandler(i);

			if (isFor && Helper::vectorFind({ "++", "--"}, Parser::currentParent->children.front()->token.value))
				i--;

			i++;


			continue;
		}

		if (Helper::vectorFind({ TokenType::Line_End, TokenType::Close_Parentheses }, Parser::tokens[i].type) && Parser::wasKeyword)
		{
			Parser::wasKeyword = false;



		}

		if (Parser::tokens[i].type != TokenType::Unknown)
		{
			if (Helper::vectorFind(twoChildren, Parser::currentParent->token.value) && Parser::currentParent->children.size() == 2)
			{
				while (Helper::vectorFind(twoChildren, Parser::currentParent->token.value) && Parser::currentParent->children.size() == 2)
					Parser::currentParent = Parser::currentParent->parent;

				if (Parser::currentParent->token.type == TokenType::Open_Parentheses)
					Parser::currentParent = Parser::currentParent->parent;
			}

			TokenTreeNode* child = new TokenTreeNode(Parser::tokens[i].type, Parser::tokens[i].value, false, Parser::line);
			Parser::currentParent->addChild(child);

			if (!isFor)
				Parser::bodiesHandler(i);
		}

		if (Parser::tokens[i].value == "for")
		{
			isFor = true;
			endPart = 0;
			tempParentheses = 0;

			TokenTreeNode* child = new TokenTreeNode(TokenType::Counter, "", false, line);
			Parser::currentParent->addChild(child);
			Parser::currentParent = child;

			i++;
			continue;
		}

		if (isFor)
		{
			if (Parser::tokens[i].type == TokenType::Open_Parentheses)
				tempParentheses++;

			if (Parser::tokens[i].type == TokenType::Close_Parentheses)
				tempParentheses--;

			if (Parser::tokens[i].type == TokenType::Line_End)
			{
				endPart++;
				TokenTreeNode* child = nullptr;

				switch (endPart)
				{
					case 1:
						while (TokenType::Counter != Parser::currentParent->token.type)
							Parser::currentParent = Parser::currentParent->parent;

						Parser::currentParent = Parser::currentParent->parent;

						if (Parser::currentParent->children.back()->children.empty())
						{
							delete Parser::currentParent->children.back();
							Parser::currentParent->children.pop_back();
						}

						if (Parser::currentParent->token.type != TokenType::Loop)
							Parser::currentParent = Parser::currentParent->parent;

						child = new TokenTreeNode(TokenType::Term, "", false, line);
						Parser::currentParent->addChild(child);
						Parser::currentParent = child;
						break;

					case 2:
						while (Parser::currentParent->token.type != TokenType::Term)
							Parser::currentParent = Parser::currentParent->parent;

						Parser::currentParent = Parser::currentParent->parent;

						if (Parser::currentParent->children.back()->children.empty())
						{
							delete Parser::currentParent->children.back();
							Parser::currentParent->children.pop_back();
						}

						child = new TokenTreeNode(TokenType::Action, "", false, line);
						Parser::currentParent->addChild(child);
						Parser::currentParent = child;
						break;
				}
			}

			if (tempParentheses < 0 && endPart != 2)
			{
				Parser::errors.push_back("Line " + std::to_string(line) + ": There is some missing ';' in the loop.");

				while (Parser::currentParent->token.type != TokenType::Action)
					Parser::currentParent = Parser::currentParent->parent;

				Parser::currentParent = Parser::currentParent->parent;
				isFor = false;
			}

			if (tempParentheses <= 0 && endPart == 2 && Parser::tokens[i].type == TokenType::Close_Parentheses)
			{
				while (!Helper::vectorFind({ TokenType::Action}, Parser::currentParent->token.type))
					Parser::currentParent = Parser::currentParent->parent;

				Parser::currentParent = Parser::currentParent->parent;

				if (Parser::currentParent->children.back()->children.empty())
				{
					delete Parser::currentParent->children.back();
					Parser::currentParent->children.pop_back();
				}

				isFor = false;
				i--;
				i++;
				continue;
			}
		}
	}

	Parser::findErrors(Parser::root);
	return Parser::root;
}