#include "Synthesizer.h"

#include <sstream>

int Synthesizer::command = 0;
int Synthesizer::tabs = 0;

TokenTreeNode* Synthesizer::root = Parser::root;
TokenTreeNode* Synthesizer::currentParent = Parser::root;

std::vector<std::string> Synthesizer::bodies;
std::map<std::string, std::pair<TokenType, int>> Synthesizer::variables;


std::string Synthesizer::getBodyName(void)
{
	Synthesizer::bodies.push_back(std::to_string(Synthesizer::bodies.size() + 1));

	return "L" + std::to_string(Synthesizer::bodies.size());
}

std::string Synthesizer::addBodies(TokenTreeNode* ttn, bool inBody, std::string str, int count)
{
	if (Synthesizer::bodies.empty())
		return str;

	if (ttn->token.type == TokenType::Open_Body || inBody)
	{
		count++;

		if (!inBody)
		{
			std::string str1 = Synthesizer::bodies[0];
			Synthesizer::bodies.erase(Synthesizer::bodies.begin());
			str += "L" + str1 + ": ";
			inBody = true;
		}

		else
			str = " " + Synthesizer::generateOpCodes(ttn);

		for (auto& child : ttn->children)
			str += Synthesizer::addBodies(child, true, str, count);

		if (ttn->token.value == "return" && ttn->token.type == TokenType::Keyword)
		{
			if (!ttn->children.empty())
			{
				if (Helper::vectorFind({}, ttn->children.back()->token.type))
					str += std::string(Synthesizer::tabs, '\t') + "mov eax, " + ttn->children.back()->token.value + "\n" + std::string(Synthesizer::tabs, '\t') + "ret\n";

				else if (ttn->children.back()->token.type == TokenType::Variable)
					str += std::string(Synthesizer::tabs, '\t') + "movl " + std::to_string(Synthesizer::variables.at(ttn->children.back()->token.value).second) + "(%esp), %eax\n" + std::string(Synthesizer::tabs, '\t') + "ret\n";
			}

			Synthesizer::tabs--;
		}
	}

	else
		for (auto& child : ttn->children)
			str = Synthesizer::addBodies(child, false, str, count);

	return str;

}

std::string Synthesizer::generateOpCodes(TokenTreeNode* ttn)
{
	std::string name = "";

	switch (ttn->token.type)
	{
		case TokenType::Assignment:
			return "movl";

		case TokenType::Variable_Definition:
			return std::to_string(Synthesizer::variables.at(ttn->token.value.substr(ttn->token.value.find(' ') + 1)).second) + "(%esp)";

		case TokenType::Function_Definition:
			name = ttn->token.value.substr(ttn->token.value.find(' ') + 1);

			name = "_" + name;
			if (name == "_main")
				name = ".global " + name;
			
			Synthesizer::tabs++;
			return name + ":\n";

		case TokenType::Void:
		case TokenType::Int:
		case TokenType::Float:
		case TokenType::Double:
		case TokenType::Char:
		case TokenType::Bool:
		case TokenType::String:
		case TokenType::Short:
		case TokenType::Long:
		case TokenType::LongLong:
		case TokenType::LongDouble:
			return ttn->token.value;

		case TokenType::Equal:
			return "je";

		case TokenType::NotEqual:
			return "jne";

		case TokenType::EqualOrGreaterThan:
			return "jge";

		case TokenType::GreaterThan:
			return "jg";

		case TokenType::EqualOrLessThan:
			return "jle";

		case TokenType::LessThan:
			return "jl";

		case TokenType::Add:
			return "add";

		case TokenType::Sub:
			return "sub";

		case TokenType::Mul:
			return "mul";

		case TokenType::Div:
			return "div";

		case TokenType::Keyword:
			if (ttn->token.value == "return")
				return "";

			break;

		case TokenType::Open_Body:
			if (ttn->parent->token.type != TokenType::Function_Definition)
			{ 
				name = Synthesizer::getBodyName();
				
				return " " + name + "\n" + name + ":\n";
			}
	}
	
	return "";
}



std::string Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string str = "";
	
	if (!Helper::vectorFind(comparisonOperators, ttn->token.value))
		str = Synthesizer::generateOpCodes(ttn);

	if (Helper::vectorFind(commands, str))
	{
		Synthesizer::command++;;
		str = std::string(Synthesizer::tabs, '\t') + str;
	}

	for (auto& child : ttn->children)
	{
		if (!Helper::vectorFind(comparisonOperators, ttn->token.value))
		{
			if (Synthesizer::command == 1 && str != "")
			{
				str += " " + Synthesizer::generateOutput(child) + ", ";
				Synthesizer::command++;
			}

			else if (Synthesizer::command == 2 && str != "")
			{
				str += Synthesizer::generateOutput(child) + "\n";
				Synthesizer::command = 0;
			}

			else
				str += Synthesizer::generateOutput(child);
		}
	}

	if (Helper::vectorFind(comparisonOperators, ttn->token.value) || (Helper::vectorFind(assignmentOperators, ttn->token.value) && ttn->token.value != "="))
	{
		str += Synthesizer::handleMovl(ttn) + " ";
		str += std::string(Synthesizer::tabs, '\t') + Synthesizer::generateOpCodes(ttn);
	}

	if (ttn->token.value == "return" && ttn->token.type == TokenType::Keyword)
	{
		if (!ttn->children.empty())
		{
			if (Helper::vectorFind({}, ttn->children.back()->token.type))
				str += std::string(Synthesizer::tabs, '\t') + "mov eax, " + ttn->children.back()->token.value + "\n" + std::string(Synthesizer::tabs, '\t') + "ret\n";

			else if (ttn->children.back()->token.type == TokenType::Variable)
				str += std::string(Synthesizer::tabs, '\t') + "movl " + std::to_string(Synthesizer::variables.at(ttn->children.back()->token.value).second) + "(%esp), %eax\n" + std::string(Synthesizer::tabs, '\t') + "ret\n";
		}

		Synthesizer::tabs--;
	}

	return str;
}

std::string Synthesizer::handleMovl(TokenTreeNode* ttn)
{
	TokenTreeNode* left = ttn->children[0];
	TokenTreeNode* right = ttn->children[1];
	int leftOffset = 0, rightOffset = 0;

	if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, left->token.type))
	{
		leftOffset = Synthesizer::variables.at(left->token.value).second;

		if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, right->token.type))
		{
			rightOffset = Synthesizer::variables.at(right->token.value).second;

			return std::string(Synthesizer::tabs, '\t') + "movl " + std::to_string(rightOffset) + "(%esp), %eax\n" + std::string(Synthesizer::tabs, '\t') +"cmpl " + std::to_string(leftOffset) + "(% esp), % eax\n";
		}

		else
			return std::string(Synthesizer::tabs, '\t') + "movl " + right->token.value + "(%esp), %eax\n" + std::string(Synthesizer::tabs, '\t') + "cmpl " + std::to_string(leftOffset) + "(%esp), %eax\n";
	}

	else if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, right->token.type))
	{
		rightOffset = Synthesizer::variables.at(right->token.value).second;

		return std::string(Synthesizer::tabs, '\t') + "movl " + std::to_string(rightOffset) + "(%esp), %eax\n" + std::string(Synthesizer::tabs, '\t') + "cmpl " + left->token.value + "(%esp), %eax\n";
	}

	else
		return std::string(Synthesizer::tabs, '\t') + "cmpl " + left->token.value + ", " + right->token.value;

}

std::string Synthesizer::synthesize(void)
{
	int offset = 0;

	for (auto& var : Parser::variables)
	{
		if (!var.second.second)
		{
			offset += bytes.at(var.second.first);
			Synthesizer::variables.insert(std::make_pair(var.first, std::make_pair(var.second.first, offset)));
		}
	}

	std::string output = Synthesizer::generateOutput(Synthesizer::root);

	return output;
}
