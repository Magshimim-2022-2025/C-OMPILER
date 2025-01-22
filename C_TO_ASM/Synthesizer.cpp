#include "Synthesizer.h"
#include "Parser.h"

size_t Synthesizer::offset = 0;
size_t Synthesizer::bodyCount = 0;

BodiesHandler Synthesizer::bodies;

std::string Synthesizer::synthesize(TokenTreeNode* root)
{
	Synthesizer::generateOutput(root);
	std::string output = ".global _main\n";

	output += "\n";

	output += Synthesizer::bodies.str();

	return output;
}

void Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string res;

	if (ttn == nullptr)
		return;

	switch (ttn->generalType)
	{
		case Function_Definition:
			Synthesizer::handleFunctionDefinition(ttn);
			break;

		case Function_Call:
			Synthesizer::handleCall(ttn);
			break;

		case Loop:
			if (ttn->value == "for")
				ttn = Synthesizer::handleLoopFor(ttn);

			else if (ttn->value == "while")
				ttn = Synthesizer::handleLoopWhile(ttn);
			break;

		case Assignment:
			ttn = Synthesizer::handleAssignment(ttn);

			break;

		case Term:
			ttn = Synthesizer::handleTermCondition(ttn);

			break;

		case Value:
			break;

		case Comparison:
			if (!ttn->parent->is(Term))
				return;

			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->is(Condition))
			{
				const std::string name = Synthesizer::getBodyName();

				const std::string first = Synthesizer::getTokenAsm(ttn->children[0]);
				const std::string second = Synthesizer::getTokenAsm(ttn->children[1]);

				res = "\tMOV EAX, " + second + "\n";
				res += "\tCMP EAX, " + first + "\n";
				res += "\t" + Synthesizer::getTokenAsm(ttn) + " " + name + "\n\n";

				Synthesizer::addToCurrentBody(res);

				Synthesizer::bodies.pushLastBack(name);
			}

			break;

		case Close_Body:
			if (ttn->parent->parent->is(Function_Definition) && ttn->parent->children.back() == ttn && ttn->parent->children.size() != 1 && !ttn->parent->children.at(ttn->i - 1)->is("return"))
			{
				Synthesizer::addToCurrentBody("\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n");
				Synthesizer::bodies.popLastBack();
			}

			break;

		case Keyword:
			if (ttn->is("return"))
			{
				if (Synthesizer::bodies.hasCurrentBody())
				{
					std::deque<std::string> words = Helper::wordsInString(Synthesizer::bodies.lastBodyContent());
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
					size_t counter = 1, j = 0;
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

		default:
			break;
	}

	if (ttn == nullptr)
		return;

	for (TokenTreeNode* child : ttn->children)
		if (child != nullptr)
			Synthesizer::generateOutput(child);
}

std::pair<size_t, bool> Synthesizer::getVariableOffset(const std::string& varName)
{
	for (auto& [funcName, funcInfo] : Globals::functions)
		if (funcInfo.variables.contains(varName))
			return std::make_pair(funcInfo.variables.at(varName).offset, true);

	throw std::runtime_error("Couldn't find variable offset for " + varName);
}

std::string Synthesizer::getVariableOffsetStr(const std::string& varName)
{
	return std::to_string(Synthesizer::getVariableOffset(varName).first);
}

void Synthesizer::addToCurrentBody(const std::string &str)
{
	if (Synthesizer::bodies.isLastEmpty())
		Synthesizer::addToBody("$Globals", str);

	else
		Synthesizer::addToBody(Synthesizer::bodies.lastBody(), str);
}

std::string Synthesizer::getTokenAsm(TokenTreeNode* ttn)
{
	switch (ttn->generalType)
	{
		case Variable_Definition:
		case Variable:
			return asmPtr.at(ttn->type) + " [EBP - " + Synthesizer::getVariableOffsetStr(ttn->value) + "]";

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

		default:
			break;
	}

	throw std::runtime_error("The current token isn't comparison!");
}

std::string Synthesizer::getOpposite(const TokenTreeNode* ttn)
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

	throw std::runtime_error("The current token isn't comparison");
}

size_t Synthesizer::getCurrentFunctionOffset(const TokenTreeNode* ttn)
{
	while (ttn != nullptr && ttn->generalType != Function_Definition)
		ttn = ttn->parent;

	if (ttn != nullptr)
		return Globals::functions.at(ttn->value).currentOffset;

	return 0;
}

void Synthesizer::handleFunctionDefinition(const TokenTreeNode* ttn)
{
	const std::string name = "_" + ttn->value.substr(ttn->value.find(' ') + 1);
	Synthesizer::bodies.pushLastBack(name);

	Synthesizer::bodies[name] += "\tMOV EBP, ESP\n\tSUB ESP, " + std::to_string(Globals::functions.at(ttn->value).currentOffset) + "\n\n";
}

void Synthesizer::handleCall(const TokenTreeNode* ttn)
{
	const std::deque<TokenTreeNode*> arguments = Globals::functions.at(ttn->value).start->children[0]->children;
	std::deque<std::string> varNames;

	for (const TokenTreeNode* argument : arguments)
		if (argument->is(Variable_Definition))
			varNames.push_back(argument->value);

	std::string str;

	for (const TokenTreeNode* child : ttn->children[0]->children)
	{
		str = "\tPUSH ";


		if (child->is(Variable))
			str += Synthesizer::getVariableOffsetStr(child->value);

		else if (child->is(Value))
			str += child->value;

		else if (child->is(Function_Call))
			str += asmPtr.at(Globals::functions.at(child->value).rType) + " [EBP - " + Synthesizer::getVariableOffsetStr(varNames[child->i]) + "]";

		str += "\n";

		Synthesizer::addToCurrentBody(str);
	}

	str = "\tCALL _" + ttn->value + "\n\n";
	Synthesizer::addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleLoopFor(const TokenTreeNode* ttn)
{
	const std::string name = Synthesizer::getBodyName();

	for (TokenTreeNode* child : ttn->children[0]->children)
		Synthesizer::generateOutput(child);

	Synthesizer::bodies.addToCurrentBody("\tJMP " + name + "_LOOP\n");
	Synthesizer::bodies.pushLastBack(name + "_LOOP");

	Synthesizer::handleTermFor(ttn->children[1]);

	Synthesizer::handleTermFor(ttn->children[2]);
	std::string previous = Synthesizer::bodies.lastBody();

	for (TokenTreeNode* child : ttn->children[3]->children)
		Synthesizer::generateOutput(child);

	//Synthesizer::addToCurrentBody("\tJMP " + name + "_LOOP\n\n");
	//Synthesizer::bodies.pushLastBack(name + "_LOOP_FINAL");

	for (TokenTreeNode* child : ttn->children.back()->children)
		Synthesizer::generateOutput(child);

	Synthesizer::addToCurrentBody("\tJMP " + name + "_LOOP\n\n");
	Synthesizer::bodies.pushLastBack(name + "_LOOP_FINAL");

	ttn->parent->deleteChild(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopWhile(TokenTreeNode* ttn)
{
	return nullptr;
}

TokenTreeNode* Synthesizer::handleAssignment(TokenTreeNode* ttn)
{
	if (ttn->children.size() != 2)
		return ttn;

	std::string str;

	if (ttn->children[1]->is(LogOP))
		Synthesizer::handleOrAnd(ttn, ttn->children[1]->is("&&"));

	else if (Helper::vectorFind({MathOP, BitOP }, ttn->children[1]->generalType))
		ttn = Synthesizer::handleMath(ttn);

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

	else if (ttn->children[1]->is(Function_Call))
	{
		Synthesizer::handleCall(ttn->children[1]);
		size_t offset = Synthesizer::getVariableOffset(ttn->children[1]->value + "$return").first - Synthesizer::getCurrentFunctionOffset(ttn);

		if (offset > 0)
			str = "\tMOV EAX, " + asmPtr.at(Globals::functions.at(ttn->children[1]->value).rType) + " [EBP - " + std::to_string(offset) + "]\n";

		else
			str = "\tMOV EAX, " + asmPtr.at(Globals::functions.at(ttn->children[1]->value).rType) + " [EBP + " + std::to_string(-offset) + "]\n";

		str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
		Synthesizer::addToCurrentBody(str);
		ttn->removeChild(1);

		return nullptr;
	}

	return ttn;
}

void Synthesizer::handleAddSub(const TokenTreeNode* ttn)
{
	const std::string command = ttn->children[1]->value == "+" ? "ADD" : "SUB";
	Synthesizer::addToCurrentBody("\t" + command + " EAX, EBX\n");
}

void Synthesizer::handleMulDiv(const TokenTreeNode* ttn)
{
	const std::string command = ttn->children[1]->value == "*" ? "IMUL" : "IDIV";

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

void Synthesizer::handleBitwise(const TokenTreeNode* ttn)
{
	std::string command;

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

std::string Synthesizer::handleMathOpFloat(const TokenTreeNode* ttn)
{
	if (ttn->is("*"))
		return "fmul ";

	if(ttn->is("-"))

		return "fsub ";

	if(ttn->is("/"))
		return "fdiv ";

	if(ttn->is("+"))
		return "fadd ";

	throw std::runtime_error("The current token isn't a float math operation!");
}

void Synthesizer::handleFloatOp(const TokenTreeNode* ttn)
{
	std::string str = "\tfld dword ptr " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\t" + handleMathOpFloat(ttn->children[1]) + "dword ptr " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tfstp dword ptr " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n\n";
	Synthesizer::addToCurrentBody(str);
}


TokenTreeNode* Synthesizer::handleMath(TokenTreeNode* ttn)
{
	if (ttn->children[1]->children[0]->type == VariableType::Float) 
	{
		handleFloatOp(ttn);
		return ttn;
	}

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
	ttn->parent->deleteChild(ttn->i);
	Synthesizer::addToCurrentBody(str);

	return nullptr;
}

void Synthesizer::handleOrAnd(const TokenTreeNode* ttn, const bool isAnd)
{
	std::string str;
	str += "\tMOV eax, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tSETNZ AL\n\n";
	str += "\tMOV eax, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tCMP EBX, 0\n";
	str += "\tSETNZ BL\n\n";

	if (isAnd)
		str += "\tAND AL, BL\n";

	else
		str += "\tOR AL, BL\n";

	str += "\tMOVZX EAX, AL\n\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
	Synthesizer::addToCurrentBody(str);
}

void Synthesizer::handleComparison(const TokenTreeNode* ttn)
{
	std::string str;
	str += "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, " + Synthesizer::getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tSET" + Synthesizer::getTokenAsm(ttn->children[1]).substr(1) + " AL\n";
	str += "\tMOVZX EAX, AL\n";
	str += "\tMOV " + Synthesizer::getTokenAsm(ttn->children[0]) + ", EAX\n\n";
	Synthesizer::addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleTermCondition(TokenTreeNode* ttn)
{
	if (!ttn->is(Term) || ttn->children.empty())
		return ttn;

	const std::string name = Synthesizer::getBodyName();

	std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJNZ " + name + "\n";

	size_t i = ttn->parent->i;
	if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
		str += "\tJMP " + name + "_ELSE\n\n";

	else
		str += "\tJMP " + name + "_FINAL\n\n";

	Synthesizer::addToCurrentBody(str);
	Synthesizer::bodies.pushLastBack(name);

	delete ttn->parent->children[0];
	ttn->parent->children[0] = nullptr;

	ttn->deleteChild(0);

	for (TokenTreeNode* child : ttn->parent->children[2]->children)
		Synthesizer::generateOutput(child);

	for (size_t j = 0; j < ttn->parent->children[2]->children.size(); j++)
		ttn->parent->children[2]->removeAndDelete(j);


	i = ttn->parent->i;
	if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
	{
		Synthesizer::addToCurrentBody("\tJMP " + name + "_FINAL\n");
		Synthesizer::bodies.pushLastBack(name + "_ELSE");

		Synthesizer::generateOutput(ttn->parent->parent->children[i + 1]);
		ttn->parent->parent->deleteChild(i + 1);
	}

	else
	{
		Synthesizer::addToCurrentBody("\tJMP " + name + "_FINAL\n");
		Synthesizer::bodies.pushLastBack(name + "_FINAL");
	}

	ttn->parent->deleteChild(ttn->i);

	return nullptr;
}

TokenTreeNode* Synthesizer::handleTermFor(TokenTreeNode* ttn)
{
	if (ttn->is(Term) && !ttn->children.empty())
	{
		std::string name = Synthesizer::bodies.lastBody();

		std::string str = "\tMOV EAX, " + Synthesizer::getTokenAsm(ttn->children[0]) + "\n";
		str += "\tCMP EAX, 0\n";
		str += "\tJZ " + name + "_FINAL\n";
		str += "\tJMP " + name + "\n\n";
		
		Synthesizer::addToCurrentBody(str);
		Synthesizer::bodies.pushLastBack(name);

		delete ttn->parent->children[0];
		ttn->parent->children[0] = nullptr;

		ttn->deleteChild(0);

		for (TokenTreeNode* child : ttn->parent->children[4]->children)
			Synthesizer::generateOutput(child);

		for (size_t j = 0; j < ttn->parent->children[4]->children.size(); j++)
			ttn->parent->children[4]->deleteChild(j);

		//Synthesizer::addToCurrentBody("\tJMP " + name + "_FINAL\n");
		//Synthesizer::bodies.pushLastBack(name + "_FINAL");

		TokenTreeNode* temp = ttn;
		temp->parent->deleteChild(temp->i);

		return nullptr;
	}

	return ttn;
}
