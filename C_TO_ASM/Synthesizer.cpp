#include "Synthesizer.h"

std::string Synthesizer::getBodyName(std::string value)
{
	std::string name = "L" + std::to_string(++Globals::bodyCount);

	if (value == "else")
		name = "L" + std::to_string(--Globals::bodyCount);
	
	Globals::bodies[name] = "";

	return name;
}

void Synthesizer::addToCurrentBody(std::string name, std::string str)
{
	if (Globals::bodies.find(name) != Globals::bodies.end())
		Globals::bodies[name] += str;
}

std::string Synthesizer::generateOpCodes(TokenTreeNode* ttn)
{
	std::string ret = "";

	switch (ttn->token.generalType)
	{
		case TokenType::Assignment:
			return "mov";

		case TokenType::Variable:
		case TokenType::Variable_Definition:
			ret = "[esp + " + std::to_string(Globals::variables.at(ttn->token.value).second) + "]";
			return ret;

		case TokenType::Function_Definition:
			ret = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
			Globals::currentBody.push_back(ret);

			Globals::bodies[ret] = "";
			Globals::tabs = 1;

			if (ret == "_main")
				Synthesizer::addToCurrentBody(Globals::currentBody.back(), "\tpush ebp\n\tmov ebp, esp\n\tsub esp, " + std::to_string(Globals::offset) + "\n\n");

			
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
			Globals::tabs = 0;

			if (ttn->inBody())
				Globals::currentBody.pop_back();

			return "}";
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Condition, TokenType::Loop }, ttn->parent->token.generalType))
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
	switch (ttn->token.generalType)
	{
		case TokenType::Function_Definition:
			Synthesizer::generateOpCodes(ttn);
			break;

		case TokenType::Assignment:
			res = "";

			first = Synthesizer::generateOpCodes(ttn->children[0]);
			second = Synthesizer::generateOpCodes(ttn->children[1]);
			res = std::string(Globals::tabs, '\t') + "mov " + first + ", " + second  + "\n";

			Synthesizer::addToCurrentBody(Globals::currentBody.back(), res);

			break;

		case TokenType::Comparison:
			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token.generalType == TokenType::Condition)
			{
				first = Synthesizer::generateOpCodes(ttn->children[0]);
				second = Synthesizer::generateOpCodes(ttn->children[1]);

				name = Synthesizer::getBodyName(ttn->parent->parent->token.value);
				res = std::string(Globals::tabs, '\t') + "mov eax, " + second + "\n";
				res += std::string(Globals::tabs, '\t') + "cmp eax, " + first + "\n";
				res += std::string(Globals::tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + name + "\n\n";

				Globals::conditionsList.push_back(name);

				Synthesizer::addToCurrentBody(Globals::currentBody.back(), res);

				Globals::currentBody.push_back(name);
			}
			break;

		case TokenType::Open_Body:
			if (Helper::vectorFind({ TokenType::Loop, TokenType::Condition }, ttn->parent->token.generalType))
			{
				
			}
			break;

		case TokenType::Close_Body:
			break;

		case TokenType::Condition:
			if ((ttn->token.value == "else if" || ttn->token.value == "else") && Globals::currentBody.size() > 1)
				Globals::currentBody.pop_back();
			break;

		case TokenType::Keyword:
			if (ttn->token.value == "return")
			{

				res = "\tmovl eax, " + Synthesizer::generateOpCodes(ttn->children[0]) + "\n\tjmp END";


				if (!ttn->inBody())
				{
					for (int i = 2; i <= Globals::currentBody.size(); i++)
					{
						name = Globals::bodies[Globals::currentBody[Globals::currentBody.size() - i]];
						name = name.substr(name.rfind(' ') + 1);

						if (Globals::currentBody[Globals::currentBody.size() - i] == "END")
							continue;

						if (!name.starts_with("L"))
							break;

						Synthesizer::addToCurrentBody(Globals::currentBody[Globals::currentBody.size() - i], res);
					}
				}
					
				else
					Synthesizer::addToCurrentBody(Globals::currentBody.back(), res);
					
			}

			break;

		case TokenType::Open_Parentheses:
			if (ttn->parent != nullptr && ttn->parent->token.generalType == TokenType::Term)
			{
				if (ttn->parent->parent != nullptr && ttn->parent->parent->token.generalType == TokenType::Condition)
				{
					int counter = 1, j = 0;
					for (j = 0; j < ttn->children.size(); j++)
					{
						if (ttn->children[j]->token.generalType == TokenType::Open_Parentheses)
							counter++;

						if (ttn->children[j]->token.generalType == TokenType::Close_Parentheses)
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

std::string Synthesizer::synthesize()
{
	Globals::bodies["END"] = "\tadd esp, " + std::to_string(Globals::offset) + "\n\tpop ebp\n\tret\n";
	Synthesizer::generateOutput(Globals::root, 0);
	std::string output = ".global _main\n";

	output += "\n";

	if (Globals::bodies.begin()->first == "END")
	{
		auto first = Globals::bodies.begin();

		std::string key = first->first;
		std::string value = first->second;

		Globals::bodies.erase(first);
		Globals::bodies[key] = value;
	}

	for (auto& var : Globals::bodies)
		output += var.first + ":\n" + var.second + "\n";

	return output;
}
