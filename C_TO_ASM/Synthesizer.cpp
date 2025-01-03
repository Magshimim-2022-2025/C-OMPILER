#include "Synthesizer.h"
#include  "Lexer.h"

std::string Synthesizer::synthesize()
{
	Synthesizer::generateOutput(Globals::root);
	Globals::bodies["END"] = "\tSUB ESP, " + std::to_string(Globals::offset) + "\n\tPOP EBP\n\tRET\n";
	std::string output = ".global _main\n";

	output += "\n";

	for (std::pair<std::string, std::string> var : Globals::bodies)
		output += var.first + ":\n" + var.second + "\n";

	return output;
}

void Synthesizer::addToBody(std::string name, std::string str)
{
	Globals::bodies[name] += str;
}

void Synthesizer::addToCurrentBody(std::string str)
{
	Synthesizer::addToBody(Globals::currentBody.back(), str);
}

std::string Synthesizer::getBodyName(void)
{
	std::string name = "L" + std::to_string(++Globals::bodyCount);
	return name;
}

std::string Synthesizer::getTokenAsm(TokenTreeNode* ttn)
{
	switch (ttn->token.generalType)
	{
		case Variable_Definition:
		case Variable:
			return "[ESP - " + std::to_string(Globals::variables.at(ttn->token.value).second) + "]";

		case Function_Definition:
			return "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);

		case Assignment:
			Synthesizer::handleAssignment(ttn);
			break;

		case Value:
			return ttn->token.value;

		case MathOP:
			if (ttn->token == "+")
				return "ADD";

			else if (ttn->token == "-")
				return "SUB";

			else if (ttn->token == "*")
				return "MUL";

			else if (ttn->token == "/")
				return "DIV";
			break;

		case BitOP:
			break;

		case LogOP:
			if (ttn->token == "&&")
				return "AND";

			else if (ttn->token == "||")
				return "OR";

			else if (ttn->token == "!")
				return "NOT";
			
			break;

		case Comparison:
			if (ttn->token == "==")
				return "JE";

			else if (ttn->token == "!=")
				return "JNE";

			else if (ttn->token == ">=")
				return "JGE";

			else if (ttn->token == ">")
				return "JG";

			else if (ttn->token == "<=")
				return "JLE";

			else if (ttn->token == "<")
				return "JL";

			break;
	}
	return "";
}

std::string Synthesizer::getOpposite(TokenTreeNode* ttn)
{
	if (ttn->token == Comparison)
	{
		if (ttn->token == "==")
			return "JNE";

		else if (ttn->token == "!=")
			return "JE";

		else if (ttn->token == ">=")
			return "JL";

		else if (ttn->token == ">")
			return "JLE";

		else if (ttn->token == "<=")
			return "JG";

		else if (ttn->token == "<")
			return "JGE";
	}

	return "";
}

void Synthesizer::handleFunctionDefinition(TokenTreeNode* ttn)
{
	std::string name = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
	Globals::currentBody.push_back(name);

	Globals::bodies[name] = "";
	Globals::tabs = 1;

	Synthesizer::addToBody(Globals::currentBody.back(), "\tPUSH EBP\n\tMOV EBP, ESP\n\n\n");
}

void Synthesizer::handleAssignment(TokenTreeNode* ttn)
{
	std::string str = "";
	if (ttn->children[1]->token == LogOP)
	{
		if (ttn->children[1]->token == "&&")
			Synthesizer::handleAnd(ttn);

		else if (ttn->children[1]->token == "||")
			Synthesizer::handleOr(ttn);
	}

	else if (Helper::vectorFind({MathOP, BitOP }, ttn->children[1]->token.generalType))
	{
		for (size_t i = 0; i < 2; i++)
		{
			std::string name = Synthesizer::getBodyName();


			str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[i]) + "\n";
			str += "\tCMP EAX, 0\n";
			str += "\tJLE .false" + name + "\n";
			str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 1\n";
			str += "\tJMP " + name + "\n";
			Synthesizer::addToBody(Globals::currentBody.back(), str);
			str = "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 0\n";
			str += "\tJMP " + name + "\n";
			Synthesizer::addToBody(".false" + name, str);

			Synthesizer::addToBody(name, "");
			Globals::currentBody.push_back(name);
		}

		str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
		str += "\t" + Synthesizer::getTokenAsm(ttn->children[1]) + " EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n";
		Synthesizer::addToCurrentBody(str);
	}

	else if (ttn->children[1]->token == Comparison)
	{
		Synthesizer::handleComparison(ttn);
	} 

	else if (Helper::vectorFind({ Variable, Value }, ttn->children[1]->token.generalType))
	{
		str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]) + "\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);

	}
}

void Synthesizer::handleAnd(TokenTreeNode* ttn)
{
	std::string name = Synthesizer::getBodyName();
	std::string str = "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 0\n";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJLE " + name + "\n\n";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJLE " + name + "\n\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 1\n";
	str += "\tJMP " + name + "\n\n";
	Synthesizer::addToCurrentBody(str);
	Globals::currentBody.push_back(name);
}

void Synthesizer::handleOr(TokenTreeNode* ttn)
{
	std::string name = Synthesizer::getBodyName();
	std::string str = "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 1\n";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJG " + name + "\n\n";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJG " + name + "\n\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 0\n";
	str += "\tJMP " + name + "\n\n";
	Synthesizer::addToCurrentBody(str);
	Globals::currentBody.push_back(name);
}

void Synthesizer::handleComparison(TokenTreeNode* ttn)
{
	std::string name = Synthesizer::getBodyName();
	std::string str = "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 1\n";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\t" + Synthesizer::getTokenAsm(ttn->children[1]) + " " + name + "\n\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", 0\n";
	str += "\tJMP " + name + "\n";
	Synthesizer::addToCurrentBody(str);
	Globals::currentBody.push_back(name);
}

void Synthesizer::handleTerms(TokenTreeNode* ttn)
{
	if (ttn->token == Term)
	{
		std::string name = Synthesizer::getBodyName();

		std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
		str += "\tCMP EAX, 0\n";
		str += "\tJG " + name + "\n\n";
		Synthesizer::addToCurrentBody(str);
		Globals::currentBody.push_back(name);

	}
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
		ret = "[ESP - " + std::to_string(Globals::variables.at(ttn->token.value).second) + "]";
		return ret;

	case Function_Definition:
		ret = "_" + ttn->token.value.substr(ttn->token.value.find(' ') + 1);
		Globals::currentBody.push_back(ret);

		Globals::bodies[ret] = "";
		Globals::tabs = 1;

		Synthesizer::addToBody(Globals::currentBody.back(), "\tPUSH EBP\n\tMOV EBP, ESP\n\n\n");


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

	case MathOP:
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

void Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string first = "", second = "";
	std::string res = "";
	std::string name = "";

	switch (ttn->token.generalType)
	{
		case Function_Definition:
			Synthesizer::handleFunctionDefinition(ttn);
			break;

		case Assignment:
			Synthesizer::handleAssignment(ttn);

			break;

		case Term:
			Synthesizer::handleTerms(ttn);
			break;

		case Value:
		case Comparison:
			if (ttn->parent->token != Term)
				return;

			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token == Condition)
			{
				name = Synthesizer::getBodyName();

				first = Synthesizer::generateOpCodes(ttn->children[0]);
				second = Synthesizer::generateOpCodes(ttn->children[1]);


				res = std::string(Globals::tabs, '\t') + "MOV EAX, " + second + "\n";
				res += std::string(Globals::tabs, '\t') + "CMP EAX, " + first + "\n";
				res += std::string(Globals::tabs, '\t') + Synthesizer::generateOpCodes(ttn) + " " + name + "\n\n";

				Synthesizer::addToCurrentBody(res);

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
				Synthesizer::addToCurrentBody(res);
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
		Synthesizer::generateOutput(ttn->children[j]);
}