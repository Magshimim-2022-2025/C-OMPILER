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

std::string Synthesizer::generateOpCodes(TokenTreeNode* ttn, std::deque<std::string> currentBody)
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
			currentBody.push_back(ret);

			Globals::bodies[ret] = "";
			Globals::tabs = 1;

			Synthesizer::addToCurrentBody(currentBody.back(), "\tPUSH EBP\n\tMOV EBP, ESP\n\n\n");

			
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

			return "}";
			break;

		case Open_Body:
			if (Helper::vectorFind({ Condition, Loop }, ttn->parent->token.generalType))
			{
				ret = Synthesizer::getBodyName(ttn->parent->token.value);
				return ret;
			}
	}
	
	return "";
}

void Synthesizer::generateOutput(TokenTreeNode* ttn, std::deque<std::string> currentBody)
{
	std::string first = "", second = "";
	std::string res = "";
	std::string name = "";

	if (ttn->token == Close_Body)
	{
		std::system("cls");
		ttn->printTree();
	}

	if (ttn->token == Condition)
	{
		std::system("cls");
		ttn->printTree();
	}

	switch (ttn->token.generalType)
	{
		case Function_Definition:
			Synthesizer::generateOpCodes(ttn, currentBody);
			break;

		case Assignment:
			res = "";

			first = Synthesizer::generateOpCodes(ttn->children[0], currentBody);
			second = Synthesizer::generateOpCodes(ttn->children[1], currentBody);
			res = std::string(Globals::tabs, '\t') + "MOV " + first + ", " + second  + "\n";

			Synthesizer::addToCurrentBody(currentBody.back(), res);

			break;

		case Comparison:
			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token == Condition)
			{
				first = Synthesizer::generateOpCodes(ttn->children[0], currentBody);
				second = Synthesizer::generateOpCodes(ttn->children[1], currentBody);

				name = Synthesizer::getBodyName(ttn->parent->parent->token.value);
				res = std::string(Globals::tabs, '\t') + "MOV EAX, " + second + "\n";
				res += std::string(Globals::tabs, '\t') + "CMP EAX, " + first + "\n";
				res += std::string(Globals::tabs, '\t') + Synthesizer::generateOpCodes(ttn, currentBody) + " " + name + "\n\n";

				Synthesizer::addToCurrentBody(currentBody.back(), res);

				currentBody.push_back(name);
			}

			break;

		case Open_Body:
			if (Helper::vectorFind({ Loop, Condition }, ttn->parent->token.generalType))
			{
				
			}
			break;

		case Close_Body:
			if (ttn->i == ttn->parent->children.size() - 1)
				currentBody.pop_back();
			break;

		case Condition:
			//if ((ttn->token == "else if" || ttn->token == "else") && Globals::currentBody.size() > 1)
				//Globals::currentBody.pop_back();
			break;

		case Keyword:
			if (ttn->token == "return")
			{

				res = "\tMOV EAX, " + Synthesizer::generateOpCodes(ttn->children[0], currentBody) + "\n\tJMP END";


				if (!ttn->inBody())
				{
					for (int i = 2; i <= currentBody.size(); i++)
					{
						name = Globals::bodies[currentBody[currentBody.size() - i]];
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

	for (int j = 0; j < ttn->children.size(); j++)
	{
		if (ttn->children[j]->token == "else if")
			std::cout;

		Synthesizer::generateOutput(ttn->children[j], currentBody);
	}
}

std::string Synthesizer::synthesize()
{
	Globals::bodies["END"] = "\tADD ESP, " + std::to_string(Globals::offset) + "\n\tPOP EBP\n\tRET\n";
	Synthesizer::generateOutput(Globals::root, {});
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
