#include "Synthesizer.h"

std::string Synthesizer::getBodyName(void)
{
	std::string name = "L" + std::to_string(++Globals::bodyCount);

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
		case Assignment:
			return "MOV";

		case Variable:
		case Variable_Definition:
			ret = "[ESP + " + std::to_string(Globals::variables.at(ttn->token.value).second) + "]";
			return ret;

		case Function_Definition:
			ret = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
			Globals::currentBody.push_back(ret);

			Globals::bodies[ret] = "";
			Globals::tabs = 1;

			Synthesizer::addToCurrentBody(Globals::currentBody.back(), "\tPUSH EBP\n\tMOV EBP, ESP\n\n\n");

			
			return ret;

		case Value:
			switch (ttn->token.type)
			{
				case Void:
				case Int:
				case Float:
				case Double:
				case Char:
				case Bool:
				case String:
				case Short:
				case Long:
				case LongLong:
				case LongDouble:
					ret = ttn->token.value;
					return ret;
			}

			break;

		case Comparison:
			ret = ttn->token.value;
			if (ret == "==")
				return "JE";

			else if (ret == "!=")
				return "JNE";

			else if (ret == ">=")
				return "JGE";

			else if (ret == ">")
				return "JG";

			else if (ret == "<=")
				return "JLE";

			else if (ret == "<")
				return "JL";

			return "";

		case MathOp:
			ret = ttn->token.value;

			if (ret == "+")
				return "ADD";

			else if (ret == "-")
				return "SUB";

			else if (ret == "*")
				return "MUL";

			else if (ret == "/")
				return "DIV";

			break;

		case Keyword:
			if (ttn->token == "return")
				return "";

			break;

		case Close_Body:
			Globals::tabs = 0;
			break;

		/*
		case Open_Body:
			if (Helper::vectorFind({ Condition, Loop }, ttn->parent->token.generalType))
			{
				ret = Synthesizer::getBodyName();
				return ret;
			}
		*/
	}
	
	return "";
}

void Synthesizer::generateOutput(TokenTreeNode* ttn, size_t from)
{
	std::string first = "", second = "";
	std::string res = "";
	std::string name = "";

	if (from == 0)
	{
		switch (ttn->token.generalType)
		{
			case Function_Definition:
				Synthesizer::generateOpCodes(ttn);
				break;

			case Assignment:
				res = "";

				first = Synthesizer::generateOpCodes(ttn->children[0]);
				second = Synthesizer::generateOpCodes(ttn->children[1]);
				res = std::string(Globals::tabs, '\t') + "MOV " + first + ", " + second + "\n";

				Synthesizer::addToCurrentBody(Globals::currentBody.back(), res);

				break;

			case Value:
			case Comparison:
				if (ttn->parent->token != Term)
					return;

				if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token == Condition)
				{
					name = Synthesizer::getBodyName();

					if (!ttn->children.empty())
					{
						first = Synthesizer::generateOpCodes(ttn->children[0]);
						second = Synthesizer::generateOpCodes(ttn->children[1]);


						res = std::string(Globals::tabs, '\t') + "MOV EAX, " + second + "\n";
						res += std::string(Globals::tabs, '\t') + "CMP EAX, " + first + "\n";
						res += std::string(Globals::tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + name + "\n\n";
					}

					else
					{
						res = std::string(Globals::tabs, '\t') + "MOV EAX, " + ttn->token.value + "\n";
						res += std::string(Globals::tabs, '\t') + "CMP EAX, 0\n";
						res += std::string(Globals::tabs, '\t') + "JG " + name + "\n\n";
					}

					Synthesizer::addToCurrentBody(Globals::currentBody.back(), res);

					Globals::currentBody.push_back(name);
				}

				break;

			case Close_Body:
				if (Helper::vectorFind({ Condition, Loop }, ttn->parent->parent->token.generalType))
					Globals::currentBody.pop_back();

				break;

			case Keyword:
				if (ttn->token == "return")
				{

					res = "\tMOV EAX, " + Synthesizer::generateOpCodes(ttn->children[0]) + "\n\tJMP END";


					if (!ttn->inBody())
					{
						for (int i = 1; i <= Globals::currentBody.size(); i++)
						{
							name = Globals::bodies.at(Globals::currentBody.at(Globals::currentBody.size() - i));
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

			case Open_Parentheses:
				if (ttn->parent != nullptr && ttn->parent->token == Term)
				{
					if (ttn->parent->parent != nullptr && ttn->parent->parent->token == Condition)
					{
						int counter = 1, j = 0;
						for (j = 0; j < ttn->children.size(); j++)
						{
							if (ttn->children[j]->token == Open_Parentheses)
								counter++;

							if (ttn->children[j]->token == Close_Parentheses)
								counter--;

							if (counter == 0)
								break;
						}
					}
				}
		}
	}

	for (int j = from; j < ttn->children.size(); j++)
	{
		if (ttn->children[j]->token == "else if")
			std::cout;

		Synthesizer::generateOutput(ttn->children[j]);
	}
}

std::string Synthesizer::synthesize()
{
	Globals::bodies["END"] = "\tADD ESP, " + std::to_string(Globals::offset) + "\n\tPOP EBP\n\tRET\n";
	Synthesizer::generateOutput(Globals::root);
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

	for (std::pair<std::string, std::string> var : Globals::bodies)
		output += var.first + ":\n" + var.second + "\n";

	return output;
}
