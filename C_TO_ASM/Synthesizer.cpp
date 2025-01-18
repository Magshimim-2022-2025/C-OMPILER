#include "Synthesizer.h"
#include  "Lexer.h"

std::map<std::string, std::string> floatops = { {"+", "fadd"},{"-", "fsub"}, {"*", "fmul"}, {"/", "fdiv" } };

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

std::string Synthesizer::getTokenAsm(TokenTreeNode* ttn)
{


	bool isFloatOp = false;
	if (!ttn->children.empty())
	{
		isFloatOp = ttn->children[0]->token.type == VariableType::Float;
	}
	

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
			if(isFloatOp)
			{
				return floatops[ttn->token.value];
			}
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
		Synthesizer::handleMath(ttn);

	else if (ttn->children[1]->token == Comparison)
		Synthesizer::handleComparison(ttn);

	else if (Helper::vectorFind({ Variable, Value }, ttn->children[1]->token.generalType))
	{
		str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]) + "\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);

	}
}

void Synthesizer::handleAddSub(TokenTreeNode* ttn)
{
	std::string command = ttn->children[1]->token.value == "+" ? "ADD" : "SUB";
	Synthesizer::addToCurrentBody("\t" + command + " EAX, EBX\n");
}

void Synthesizer::handleMulDiv(TokenTreeNode* ttn)
{
	std::string command = ttn->children[1]->token.value == "*" ? "IMUL" : "IDIV";

	std::string str = "\tCDQ\n";
	str += "\t" + command + " EAX, EBX\n";
	Synthesizer::addToCurrentBody(str);
}

void Synthesizer::handleModulo(TokenTreeNode* ttn)
{
	std::string str = "\tCDQ\n";
	str += "\tIDIV EBX\n";
	str += "\tMOV EAX, EDX\n";
	Synthesizer::addToCurrentBody(str);
}

void Synthesizer::handleBitwise(TokenTreeNode* ttn)
{
	std::string command = "";

	if (ttn->token.value == "&")
		command = "AND";
	else if (ttn->token.value == "|")
		command = "OR";
	else if (ttn->token.value == "^")
		command = "XOR";
	else if (ttn->token.value == "~")
		command = "NOT";
	else if (ttn->token.value == "<<")
		command = "SHL";
	else if (ttn->token.value == ">>")
		command = "SHR";

	Synthesizer::addToCurrentBody("\t" + command + " EAX, EBX\n");
}

std::string handleMathOpFloat(TokenTreeNode* ttn)
{
	if(ttn->token.value == "*")
	{
		return "fmul ";
	}
	else if(ttn->token.value == "-")
	{
		return "fsub ";
	}
	else if(ttn->token.value == "/")
	{
		return "fdiv ";
	}
	else if(ttn->token.value == "+")
	{
		return "fadd ";
	}
}

void Synthesizer::handleFloatOp(TokenTreeNode* ttn)
{
	std::string str = "\tfld dword ptr " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\t" + handleMathOpFloat(ttn->children[1]) + "dword ptr " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tfstp dword ptr " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n\n";
	Synthesizer::addToCurrentBody(str);
}


void Synthesizer::handleMath(TokenTreeNode* ttn)
{
	if (ttn->children[1]->children[0]->token.type == VariableType::Float) 
	{
		handleFloatOp(ttn);
		return;
	}

	std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) += "\n";
	str += "\tMOV EBX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) += "\n";
	Synthesizer::addToCurrentBody(str);

	if (Helper::vectorFind({ "+", "-" }, ttn->children[1]->token.value))
		Synthesizer::handleAddSub(ttn);

	else if (Helper::vectorFind({ "*", "/" }, ttn->children[1]->token.value))
		Synthesizer::handleMulDiv(ttn);

	else if (Helper::vectorFind(bitwiseOperators, ttn->children[1]->token.value))
		Synthesizer::handleBitwise(ttn);

	str = "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) += ", EAX\n\n";
	Synthesizer::addToCurrentBody(str);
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

	if(ttn->children[1]->children[0]->token.type != ttn->children[1]->children[1]->token.type)
	{
		VariableType t1 = ttn->children[1]->children[0]->token.type;
		VariableType t2 = ttn->children[1]->children[1]->token.type;

		std::string err = "can't compare unmatching types ";
		err += std::to_string(t1);
		err += " and ";
		err += std::to_string(t2);

		std::cerr << err << std::endl;

		throw std::exception(err.c_str());
	}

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
		if (!Helper::vectorFind({ "true", "false" }, ttn->children[0]->token.value))
		{
			std::string name = Synthesizer::getBodyName();

			std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
			str += "\tCMP EAX, 0\n";
			str += "\tJG " + name + "\n\n";
			Synthesizer::addToCurrentBody(str);
			Globals::currentBody.push_back(name);
		}

		else if (ttn->children[0]->token == "true")
		{
			std::string name = Synthesizer::getBodyName();

			Synthesizer::addToCurrentBody("\tJMP " + name + "\n");
			Globals::currentBody.push_back(name);
		}
	}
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
			break;

		case Comparison:
			if (ttn->parent->token != Term)
				return;

			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->token == Condition)
			{
				name = Synthesizer::getBodyName();

				first = Synthesizer::getTokenAsm(ttn->children[0]);
				second = Synthesizer::getTokenAsm(ttn->children[1]);

				res = std::string(Globals::tabs, '\t') + "MOV EAX, " + second + "\n";
				res += std::string(Globals::tabs, '\t') + "CMP EAX, " + first + "\n";
				res += std::string(Globals::tabs, '\t') + Synthesizer::getTokenAsm(ttn) + " " + name + "\n\n";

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
				if (Globals::bodies.find(Globals::currentBody.back()) != Globals::bodies.end())
				{
					std::deque<std::string> words = Helper::wordsInString(Globals::bodies.at(Globals::currentBody.back()));
					if (words.size() >= 2 && words[words.size() - 2] != "JMP")
					{
						res = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n\tJMP END";
						Synthesizer::addToCurrentBody(res);
					}
				}

				else
				{
					res = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n\tJMP END";
					Synthesizer::addToCurrentBody(res);
				}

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