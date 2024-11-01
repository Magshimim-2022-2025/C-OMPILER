#include "Synthesizer.h"

#include <sstream>
#include <algorithm>

int Synthesizer::command = 0;
int Synthesizer::tabs = 0;
int Synthesizer::offset = 0;
int Synthesizer::bodyCount = 0;

TokenTreeNode* Synthesizer::root = Parser::root;
TokenTreeNode* Synthesizer::currentParent = Parser::root;

std::vector<std::string> Synthesizer::currentBody;
std::vector<std::string> Synthesizer::bodies;
std::unordered_map<std::string, std::pair<TokenType, int>> Synthesizer::variables;

std::string Synthesizer::getBodyName(void)
{
	Synthesizer::bodies.push_back("L" + std::to_string(Synthesizer::bodies.size() + 1) + ":\n");

	return "L" + std::to_string(Synthesizer::bodies.size());
}

void Synthesizer::addToCurrentBody(std::string name, std::string str)
{
	for (int i = 0; i < Synthesizer::bodies.size(); i++)
		if (Synthesizer::bodies[i].starts_with(name))
			Synthesizer::bodies[i] += str;
}

std::string Synthesizer::generateOpCodes(TokenTreeNode* ttn)
{
	std::string ret = "";

	switch (ttn->token.type)
	{
		case TokenType::Assignment:
			return "mov";

		case TokenType::Variable:
		case TokenType::Variable_Definition:
			switch (Synthesizer::variables.at(ttn->token.value.substr(ttn->token.value.find(' ') + 1)).first)
			{
				case TokenType::Char:
				case TokenType::Bool:
					ret = "BYTE PTR";
					break;

				case TokenType::Short:
					ret = "WORD PTR";
					break;

				case TokenType::Int:
				case TokenType::Float:
				case TokenType::Long:
					ret = "DWORD PTR";
					break;

				case TokenType::Double:
				case TokenType::LongLong:
				case TokenType::LongDouble:
					ret = "QWORD PTR";
					break;

				default:
					ret = "";
					break;
			}

			ret += " [ebp - " + std::to_string(Synthesizer::variables.at(ttn->token.value.substr(ttn->token.value.find(' ') + 1)).second) + "]";
			return ret;

		case TokenType::Function_Definition:
			ret = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
			Synthesizer::currentBody.push_back(ret);

			Synthesizer::bodies.push_back(ret);
			Synthesizer::tabs = 1;

			if (ret == "_main")
				Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), ":\n\tpush ebp\n\tmov ebp, esp\n\n");

			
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
			ret = ttn->token.value;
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
				return "add";

			else if (ret == "-")
				return "sub";

			else if (ret == "*")
				return "mul";

			else if (ret == "/")
				return "div";

			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
				return "";

			break;

		case TokenType::Close_Body:
			Synthesizer::tabs = 0;

			return "}";
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, ttn->parent->token.type))
			{
				ret = Synthesizer::getBodyName();
				return ret;
			}
	}
	
	return "";
}

void Synthesizer::generateOutput(TokenTreeNode* ttn)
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
			res = std::string(Synthesizer::tabs, '\t') + "mov " + first + ", " + second + "\n";
			if (ttn->inBody())
				Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), res);

			else
				Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), res);

			break;

		case TokenType::Comparison:
			first = Synthesizer::generateOpCodes(ttn->children[0]);
			second = Synthesizer::generateOpCodes(ttn->children[1]);

			name = Synthesizer::getBodyName();
			res = std::string(Synthesizer::tabs, '\t') + "mov eax, " + first + "\n";
			res += std::string(Synthesizer::tabs, '\t') + "cmp eax, " + second + "\n";
			res += std::string(Synthesizer::tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + name + "\n";
			
			if (ttn->inBody())
				Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), res);

			else
				Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), res);

			Synthesizer::currentBody.push_back(name);
			Synthesizer::currentBody.push_back(Synthesizer::currentBody[Synthesizer::currentBody.size() - 2]);
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Loop, TokenType::Condition }, ttn->parent->token.type))
			{
				
			}
			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
			{

				res = std::string(Synthesizer::tabs, '\t') + "mov eax, " + Synthesizer::generateOpCodes(ttn->children[0]) + "\n";

				if (!ttn->inBody())
					Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), res);

				else
				{
					Synthesizer::addToCurrentBody(Synthesizer::currentBody.back(), "\n\tmov eax, " + Synthesizer::generateOpCodes(ttn->children[0]) + "\n\tjmp END\n");
					Synthesizer::currentBody.pop_back();

					bool flag = false;

					for (auto& it : Synthesizer::bodies)
						if (it.starts_with("END"))
							flag = true;

					if (!flag)
					{
						Synthesizer::addToCurrentBody("END", ":\n\tpop ebp\n\tret\n");
						Synthesizer::bodies.insert(Synthesizer::bodies.begin(), "END:\n\tpop ebp\n\tret\n");
					}
				}
			}

			break;
	}


	for (auto& child : ttn->children)
		Synthesizer::generateOutput(child);

}

std::string Synthesizer::synthesize(void)
{

	for (auto& var : Parser::variables)
	{
		if (!var.second.second)
		{
			Synthesizer::offset += bytes.at(var.second.first);
			Synthesizer::variables.insert(std::make_pair(var.first, std::make_pair(var.second.first, Synthesizer::offset)));
		}
	}
	Synthesizer::generateOutput(Synthesizer::root);
	std::string output = ".global _main\n";

	output += "\n";

	if (Synthesizer::bodies[0].starts_with("END"))
		std::rotate(Synthesizer::bodies.begin(), Synthesizer::bodies.begin() + 1, Synthesizer::bodies.end());

	for (auto& var : Synthesizer::bodies)
		output += var + "\n";

	return output;
}
