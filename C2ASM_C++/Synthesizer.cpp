#include "Synthesizer.h"

#include <sstream>
#include <algorithm>

static int command = 0;
static int tabs = 0;
static int offset = 0;
static int bodyCount = 0;

static TokenTreeNode* root = nullptr;
static TokenTreeNode* currentParent = nullptr;

static std::vector<std::string> currentBody;
static std::vector<std::string> conditionsList;
static std::unordered_map<std::string, std::string> bodies;

static std::unordered_map<std::string, std::pair<TokenType, int>> variables;

std::string Synthesizer::getBodyName(std::string type)
{
	std::string name = "L" + std::to_string(++bodyCount);

	if (type == "else")
		name = "L" + std::to_string(--bodyCount);
	
	bodies[name] = "";

	return name;
}

void Synthesizer::addToCurrentBody(std::string name, std::string str)
{
	if (bodies.find(name) != bodies.end())
		bodies[name] += str;
}

std::string Synthesizer::generateOpCodes(TokenTreeNode* ttn)
{
	std::string ret = "";

	switch (ttn->token.type)
	{
		case TokenType::Assignment:
			return "movl";

		case TokenType::Variable:
		case TokenType::Variable_Definition:
			ret = std::to_string(variables.at(ttn->token.value.substr(ttn->token.value.find(' ') + 1)).second) + "(%esp)";
			return ret;

		case TokenType::Function_Definition:
			ret = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
			currentBody.push_back(ret);

			bodies[ret] = "";
			tabs = 1;

			if (ret == "_main")
				Synthesizer::addToCurrentBody(currentBody.back(), "\tpushl %ebp\n\tmovl %esp, %ebp\n\tsubl $" + std::to_string(offset) + ", %esp\n\n");

			
			return ret;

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
			ret = "$" + ttn->token.value;
			return ret;

		case TokenType::Comparison:
			ret = ttn->token.value;
			if (ret == "==")
				return "je";

			else if (ret == "!=")
				return "jne";

			else if (ret == ">=")
				return "jge";

			else if (ret == ">")
				return "jg";

			else if (ret == "<=")
				return "jle";

			else if (ret == "<")
				return "jl";

			return "";

		case TokenType::MathOp:
			ret = ttn->token.value;

			if (ret == "+")
				return "addl";

			else if (ret == "-")
				return "subl";

			else if (ret == "*")
				return "mull";

			else if (ret == "/")
				return "divl";

			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
				return "";

			break;

		case TokenType::Close_Body:
			tabs = 0;

			if (ttn->inBody())
				currentBody.pop_back();

			return "}";
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, ttn->parent->token.type))
			{
				ret = Synthesizer::getBodyName(ttn->parent->token.value);
				return ret;
			}
	}
	
	return "";
}

void Synthesizer::generateOutput(TokenTreeNode* ttn, int i)
{
	std::string first = "", second = "";
	std::string res = "";
	std::string name = "";
	switch (ttn->token.type)
	{
		case TokenType::Function_Definition:
			Synthesizer::generateOpCodes(ttn);
			break;

		case TokenType::Assignment:
			res = "";

			if (ttn->token.value == "+=")
			{

			}

			first = Synthesizer::generateOpCodes(ttn->children[0]);
			second = Synthesizer::generateOpCodes(ttn->children[1]);
			res = std::string(tabs, '\t') + "movl " + second + ", " + first + "\n";

			Synthesizer::addToCurrentBody(currentBody.back(), res);

			break;

		case TokenType::Comparison:
			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token.type == TokenType::Condition)
			{
				first = Synthesizer::generateOpCodes(ttn->children[0]);
				second = Synthesizer::generateOpCodes(ttn->children[1]);

				name = Synthesizer::getBodyName(ttn->parent->parent->token.value);
				res = std::string(tabs, '\t') + "movl " + second + ", %eax\n";
				res += std::string(tabs, '\t') + "cmpl " + first + ", %eax\n";
				res += std::string(tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + name + "\n\n";

				conditionsList.push_back(name);

				Synthesizer::addToCurrentBody(currentBody.back(), res);

				currentBody.push_back(name);
			}
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Loop, TokenType::Condition }, ttn->parent->token.type))
			{
				
			}
			break;

		case TokenType::Close_Body:
			break;

		case TokenType::Condition:
			if ((ttn->token.value == "else if" || ttn->token.value == "else") && currentBody.size() > 1)
				currentBody.pop_back();
			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
			{

				res = "\tmovl " + Synthesizer::generateOpCodes(ttn->children[0]) + ", %eax\n\tjmp END";


				if (!ttn->inBody())
				{
					for (int i = 2; i <= currentBody.size(); i++)
					{
						name = bodies[currentBody[currentBody.size() - i]];
						name = name.substr(name.rfind(' ') + 1);

						if (currentBody[currentBody.size() - i] == "END")
							continue;

						if (!name.starts_with("L"))
							break;

						Synthesizer::addToCurrentBody(currentBody[currentBody.size() - i], res);
					}
				}
					
				else
					Synthesizer::addToCurrentBody(currentBody.back(), res);
					
			}

			break;

		case TokenType::Open_Parentheses:
			if (ttn->parent != nullptr && ttn->parent->token.type == TokenType::Term)
			{
				if (ttn->parent->parent != nullptr && ttn->parent->parent->token.type == TokenType::Condition)
				{
					int counter = 1, j = 0;
					for (j = 0; j < ttn->children.size(); j++)
					{
						if (ttn->children[j]->token.type == TokenType::Open_Parentheses)
							counter++;

						if (ttn->children[j]->token.type == TokenType::Close_Parentheses)
							counter--;

						if (counter == 0)
							break;
					} 
				}
			}
	}

	for (int j = 0; j < ttn->children.size(); j++)
		Synthesizer::generateOutput(ttn->children[j], j);

}

std::string Synthesizer::synthesize(std::map<std::string, TokenType> parserVariables, TokenTreeNode* ttn)
{
	root = ttn;
	currentParent = root;

	for (auto& var : parserVariables)
	{

		variables.insert(std::make_pair(var.first, std::make_pair(var.second, offset)));
		offset += bytes.at(var.second);
	}

	bodies["END"] = "\taddl $" + std::to_string(offset) + ", %esp\n\tpopl %ebp\n\tret\n";
	Synthesizer::generateOutput(root, 0);
	std::string output = ".global _main\n";

	output += "\n";

	if (bodies.begin()->first == "END")
	{
		auto first = bodies.begin();

		std::string key = first->first;
		std::string value = first->second;

		bodies.erase(first);
		bodies[key] = value;
	}

	for (auto& var : bodies)
		output += var.first + ":\n" + var.second + "\n";

	return output;
}
