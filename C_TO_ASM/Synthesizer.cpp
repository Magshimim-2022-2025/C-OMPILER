#include "Synthesizer.h"
#include "Parser.h"

int Synthesizer::offset = 0;
int Synthesizer::bodyCount = 0;

std::deque<std::string> Synthesizer::currentBody;
std::deque<std::string> Synthesizer::currentContinue;
std::unordered_map<std::string, std::string> Synthesizer::bodies;
std::map<std::string, std::pair<VariableType, int>> Synthesizer::variables;

std::string Synthesizer::synthesize(TokenTreeNode* root)
{
	Synthesizer::fixOffsets();

	Synthesizer::generateOutput(root);
	Synthesizer::bodies["END"] = "\tSUB ESP, " + std::to_string(Synthesizer::offset) + "\n\tPOP EBP\n\tRET\n";
	std::string output = ".global _main\n";

	output += "\n";

	for (std::pair<std::string, std::string> var : Synthesizer::bodies)
		output += var.first + ":\n" + var.second + "\n";

	return output;
}

void Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string first = "", second = "";
	std::string res = "";
	std::string name = "";

	switch (ttn->generalType)
	{
		case Function_Definition:
			Synthesizer::handleFunctionDefinition(ttn);
			break;

		case Function_Call:
			Synthesizer::handleCall(ttn);
			break;

		case Assignment:
			Synthesizer::handleAssignment(ttn);

			break;

		case Term:
			ttn = Synthesizer::handleTerms(ttn);
			break;

		case Value:
			break;

		case Comparison:
			if (!ttn->parent->is(Term))
				return;

			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->is(Condition))
			{
				name = Synthesizer::getBodyName();

				first = Synthesizer::getTokenAsm(ttn->children[0]);
				second = Synthesizer::getTokenAsm(ttn->children[1]);

				res = "\tMOV EAX, " + second + "\n";
				res += "\tCMP EAX, " + first + "\n";
				res += "\t" + Synthesizer::getTokenAsm(ttn) + " " + name + "\n\n";

				Synthesizer::addToCurrentBody(res);

				Synthesizer::currentBody.push_back(name);
			}

			break;

		case Close_Body:
			if (ttn->parent->parent->is(Function_Definition) && ttn->parent->children.back() == ttn && ttn->parent->children.size() != 1 && !ttn->parent->children.at(ttn->i - 1)->is("return"))
			{
				Synthesizer::addToCurrentBody("\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n");
				Synthesizer::currentBody.pop_back();
			}

			break;

		case Keyword:
			if (ttn->is("return"))
			{
				if (Synthesizer::bodies.find(Synthesizer::currentBody.back()) != Synthesizer::bodies.end())
				{
					std::deque<std::string> words = Helper::wordsInString(Synthesizer::bodies.at(Synthesizer::currentBody.back()));
					if (words.size() >= 2 && words[words.size() - 2] != "JMP")
					{
						res = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
						res += "\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n";
						Synthesizer::addToCurrentBody(res);
					}
				}

				else
				{
					res = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
					res += "\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n";
					Synthesizer::addToCurrentBody(res);
				}

			}

			break;

		case Open_Parentheses:
			if (ttn->parent != nullptr && ttn->parent->is(Term))
			{
				if (ttn->parent->parent != nullptr && ttn->parent->parent->is(Condition))
				{
					int counter = 1, j = 0;
					for (j = 0; j < ttn->children.size(); j++)
					{
						if (ttn->children[j]->is(Open_Parentheses))
							counter++;

						if (ttn->children[j]->is(Close_Parentheses))
							counter--;

						if (counter == 0)
							break;
					}
				}
			}
	}

	for (int j = 0; ttn != nullptr && j < ttn->children.size(); j++)
		Synthesizer::generateOutput(ttn->children[j]);
}

std::string Synthesizer::getVariableOffset(const std::string& vname)
{
	if (Synthesizer::variables.find(vname) == Synthesizer::variables.end())
		return "";

	return std::to_string(Synthesizer::variables.at(vname).second);
}

void Synthesizer::addToCurrentBody(std::string str)
{
	if (Synthesizer::currentBody.empty())
		Synthesizer::addToBody("$Globals", str);

	else
		Synthesizer::addToBody(Synthesizer::currentBody.back(), str);
}

std::string Synthesizer::getTokenAsm(TokenTreeNode* ttn)
{
	switch (ttn->generalType)
	{
		case Variable_Definition:
		case Variable:
			return "[ESP - " + Synthesizer::getVariableOffset(ttn->value) + "]";

		case Function_Definition:
			return "_" + ttn->value.substr(ttn->value.find(' ') + 1);

		case Assignment:
			Synthesizer::handleAssignment(ttn);
			break;

		case Value:
			return ttn->value;

		case MathOP:
			if (ttn->is("+"))
				return "ADD";

			else if (ttn->is("-"))
				return "SUB";

			else if (ttn->is("*"))
				return "MUL";

			else if (ttn->is("/"))
				return "DIV";
			break;

		case BitOP:
			break;

		case LogOP:
			if (ttn->is("&&"))
				return "AND";

			else if (ttn->is("||"))
				return "OR";

			else if (ttn->is("!"))
				return "NOT";
			
			break;

		case Comparison:
			if (ttn->is("=="))
				return "JE";

			else if (ttn->is("!="))
				return "JNE";

			else if (ttn->is(">="))
				return "JGE";

			else if (ttn->is(">"))
				return "JG";

			else if (ttn->is("<="))
				return "JLE";

			else if (ttn->is("<"))
				return "JL";

			break;
	}
	return "";
}

std::string Synthesizer::getOpposite(TokenTreeNode* ttn)
{
	if (ttn->is(Comparison))
	{
		if (ttn->is("=="))
			return "JNE";

		else if (ttn->is("!="))
			return "JE";

		else if (ttn->is(">="))
			return "JL";

		else if (ttn->is(">"))
			return "JLE";

		else if (ttn->is("<="))
			return "JG";

		else if (ttn->is("<"))
			return "JGE";
	}

	return "";
}

void Synthesizer::fixOffsets(void)
{
	std::map<std::string, VariableType> variables = Parser::getVariables();

	for (auto it = variables.begin(); it != variables.end();)
	{
		if (it->first.find('$') != std::string::npos)
		{
			Synthesizer::variables[it->first] = std::make_pair(it->second, Synthesizer::offset);
			Synthesizer::offset += typeByteSize.at(it->second);
		}

		++it;
	}

	Synthesizer::offset = 0;
	for (std::pair<std::string, std::pair<VariableType, int>> var : Synthesizer::variables)
	{
		Synthesizer::offset += typeByteSize.at(var.second.first);
		Synthesizer::variables[var.first].second = Synthesizer::offset;
	}
}

void Synthesizer::handleFunctionDefinition(TokenTreeNode* ttn)
{
	std::string name = "_" + ttn->value.substr(ttn->value.find(' ') + 1);
	Synthesizer::currentBody.push_back(name);

	Synthesizer::bodies[name] = "";

	Synthesizer::addToBody(Synthesizer::currentBody.back(), "\tPUSH EBP\n\tMOV EBP, ESP\n\n\n");
}

void Synthesizer::handleCall(TokenTreeNode* ttn)
{
	std::deque<TokenTreeNode*> arguments = Parser::functions.at(ttn->value).start->children[0]->children;
	std::deque<std::string> varNames;

	for (TokenTreeNode* argument : arguments)
		if (argument->is(Variable_Definition))
			varNames.push_back(argument->value);

	std::string str = "";

	for (TokenTreeNode* child : ttn->children[0]->children)
	{
		str = "";

		if (child->is(Variable))
		{
			str += "\tMOV EAX, " + Synthesizer::getVariableOffset(child->value) + "\n";
			str += "\tMOV [ESP - " + Synthesizer::getVariableOffset(varNames[child->i]) + "], EAX\n";
		}

		else if (child->is(Value))
			str += "\tMOV [ESP - " + Synthesizer::getVariableOffset(varNames[child->i]) + "], " + child->value + "\n";

		else if (child->is(Function_Call))
		{
			str += "\tMOV EAX, " + Synthesizer::getVariableOffset(child->value + "$return") + "\n";
			str += "\tMOV [ESP - " + Synthesizer::getVariableOffset(varNames[child->i]) + "], EAX\n";
		}

		Synthesizer::addToCurrentBody(str);
	}

	str = "\tCALL _" + ttn->value + "\n\n";
	Synthesizer::addToCurrentBody(str);
}

void Synthesizer::handleAssignment(TokenTreeNode* ttn)
{
	if (ttn->children.size() != 2)
		return;

	std::string str = "";

	if (ttn->children[1]->is(LogOP))
	{
		if (ttn->children[1]->is("&&"))
			Synthesizer::handleAnd(ttn);

		else if (ttn->children[1]->is("||"))
			Synthesizer::handleOr(ttn);
	}

	else if (Helper::vectorFind({MathOP, BitOP }, ttn->children[1]->generalType))
		Synthesizer::handleMath(ttn);

	else if (ttn->children[1]->is(Comparison))
		Synthesizer::handleComparison(ttn);

	else if (ttn->children[1]->is(Variable))
	{
		str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]) + "\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);
	}

	else if (ttn->children[1]->is(Value))
	{
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", " + Synthesizer::getTokenAsm(ttn->children[1]) + "\n\n";
		Synthesizer::addToCurrentBody(str);
	}

	else if (ttn->children[1]->is(Variable))
	{
		str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]) + "\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);
	}

	else if (ttn->children[1]->is(Function_Call))
	{
		Synthesizer::handleCall(ttn->children[1]);
		str = "\tMOV EAX, [ESP - " + Synthesizer::getVariableOffset(ttn->children[1]->value + "$return") + "]\n";
		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);
		ttn->removeChild(1);
	}
}

void Synthesizer::handleAddSub(TokenTreeNode* ttn)
{
	std::string command = ttn->children[1]->value == "+" ? "ADD" : "SUB";
	Synthesizer::addToCurrentBody("\t" + command + " EAX, EBX\n");
}

void Synthesizer::handleMulDiv(TokenTreeNode* ttn)
{
	std::string command = ttn->children[1]->value == "*" ? "IMUL" : "IDIV";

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

	if (ttn->value == "&")
		command = "AND";
	else if (ttn->value == "|")
		command = "OR";
	else if (ttn->value == "^")
		command = "XOR";
	else if (ttn->value == "~")
		command = "NOT";
	else if (ttn->value == "<<")
		command = "SHL";
	else if (ttn->value == ">>")
		command = "SHR";

	Synthesizer::addToCurrentBody("\t" + command + " EAX, EBX\n");
}

void Synthesizer::handleMath(TokenTreeNode* ttn)
{
	std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) += "\n";
	str += "\tMOV EBX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) += "\n";
	Synthesizer::addToCurrentBody(str);

	if (Helper::vectorFind({ "+", "-" }, ttn->children[1]->value))
		Synthesizer::handleAddSub(ttn);

	else if (Helper::vectorFind({ "*", "/" }, ttn->children[1]->value))
		Synthesizer::handleMulDiv(ttn);

	else if (Helper::vectorFind(bitwiseOperators, ttn->children[1]->value))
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
	Synthesizer::currentBody.push_back(name);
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
	Synthesizer::currentBody.push_back(name);
}

void Synthesizer::handleComparison(TokenTreeNode* ttn)
{
	std::string str = "";
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tSET" + Synthesizer::getTokenAsm(ttn->children[1]).substr(1) + " AL\n";
	str += "\tMOVZX EAX, AL\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
	Synthesizer::addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleTerms(TokenTreeNode* ttn)
{
	if (ttn->is(Term) && !ttn->children.empty())
	{
		if (!Helper::vectorFind({ "true", "false" }, ttn->children[0]->value))
		{
			std::string name = Synthesizer::getBodyName();

			std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
			str += "\tCMP EAX, 0\n";
			str += "\tJG " + name + "\n";

			size_t i = ttn->parent->i;
			if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
				str += "\tJMP " + name + "_ELSE\n\n";

			else
				str += "\tJMP " + name + "_FINAL\n\n";

			Synthesizer::addToCurrentBody(str);
			Synthesizer::currentBody.push_back(name);


			for (TokenTreeNode* child : ttn->parent->children[1]->children)
				Synthesizer::generateOutput(child);

			i = ttn->parent->i;
			if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
			{
				Synthesizer::addToCurrentBody("\tJMP " + name + "_ELSE\n");
				Synthesizer::currentBody.push_back(name + "_ELSE");
			}

			else
			{
				Synthesizer::addToCurrentBody("\tJMP " + name + "_FINAL\n");
				Synthesizer::currentBody.push_back(name + "_FINAL");
			}
			
			TokenTreeNode* temp = ttn;
			temp->parent->removeChild(temp->i);
			delete temp;

			return nullptr;
		}


		else if (ttn->children[0]->is("true"))
		{
			std::string name = Synthesizer::getBodyName();

			Synthesizer::addToCurrentBody("\tJMP " + name + "\n");
			Synthesizer::currentBody.push_back(name);
		}
	}

	return ttn;
}