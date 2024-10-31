#include "Synthesizer.h"

#include <sstream>

int Synthesizer::command = 0;
int Synthesizer::tabs = 0;
bool Synthesizer::isBody = false;

TokenTreeNode* Synthesizer::root = Parser::root;
TokenTreeNode* Synthesizer::currentParent = Parser::root;

std::vector<std::string> Synthesizer::bodies;
std::map<std::string, std::pair<TokenType, int>> Synthesizer::variables;


std::string Synthesizer::getBodyName(void)
{
	Synthesizer::bodies.push_back("L" + std::to_string(Synthesizer::bodies.size() + 1) + ":\n");

	return "L" + std::to_string(Synthesizer::bodies.size());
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
			ret = std::to_string(Synthesizer::variables.at(ttn->token.value.substr(ttn->token.value.find(' ') + 1)).second) + "(%esp)";
			return ret;

		case TokenType::Function_Definition:
			ret = ttn->token.value.substr(ttn->token.value.find(' ') + 1);

			ret = "_" + ret + ":";
			if (ret == "_main:")
				ret = ".global " + ret;
			
			Synthesizer::tabs = 1;
			return ret + ":\n";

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
				return "jne";

			else if (ret == "!=")
				return "je";

			else if (ret == ">=")
				return "jl";

			else if (ret == ">")
				return "jle";

			else if (ret == "<=")
				return "jg";

			else if (ret == "<")
				return "jge";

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
			Synthesizer::isBody = false;
			Synthesizer::tabs = 0;

			return "}";
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, ttn->parent->token.type))
			{
				Synthesizer::isBody = true;
				ret = Synthesizer::getBodyName();
				return ret;
			}
	}
	
	return "";
}

std::string Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string str = "";

	std::string first = "", second = "";
	std::string res = "";

	switch (ttn->token.type)
	{
		case TokenType::Function_Definition:
			if (Synthesizer::isBody)
				Synthesizer::bodies.back() += Synthesizer::generateOpCodes(ttn);

			else
				str += Synthesizer::generateOpCodes(ttn);
			break;

		case TokenType::Assignment:
			first = Synthesizer::generateOpCodes(ttn->children[0]);
			second = Synthesizer::generateOpCodes(ttn->children[1]);
			res = std::string(Synthesizer::tabs, '\t') + "movl " + second + ", " + first + "\n";
			if (Synthesizer::isBody)
				Synthesizer::bodies.back() = res;

			else
				str = res;

			break;

		case TokenType::Comparison:
			first = Synthesizer::generateOpCodes(ttn->children[0]);
			second = Synthesizer::generateOpCodes(ttn->children[1]);

			res = std::string(Synthesizer::tabs, '\t') + "movl " + second + ", %eax\n";
			res += std::string(Synthesizer::tabs, '\t') + "cmpl " + first + ", " + "%eax\n";
			res += std::string(Synthesizer::tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + Synthesizer::getBodyName() + "\n";
			
			if (Synthesizer::isBody)
				Synthesizer::bodies.back() += res;

			else
				str += res;

			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Loop, TokenType::Condition }, ttn->parent->token.type))
			{
				
			}
			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
	}


	for (auto& child : ttn->children)
		str += Synthesizer::generateOutput(child) + " ";
	

	return str;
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

	output += "\n";

	for (auto& var : Synthesizer::bodies)
		output += var + "\n";

	return output;
}
