#include "Synthesizer.h"
#include "Parser.h"

size_t Synthesizer::offset = 0;
size_t Synthesizer::bodyCount = 0;

BodiesHandler Synthesizer::bodies;

std::string Synthesizer::synthesize(TokenTreeNode* root)
{
	generateOutput(root);
	std::string output = ".global _main\n";

	output += "\n";

	output += bodies.str();

	output += createDataSection();

	return output;
}

std::string Synthesizer::createDataSection()
{
	std::string output = "";
	if (Globals::dataSection.size() > 0)
	{
		output += "section .data\n";
		for (auto entry : Globals::dataSection)
		{
			output += entry.first + ":\n\t";
			for (auto data : entry.second)
			{
				output += "db " + data.value + "\n\t";
			}
			output += "\n\n";
		}
	}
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
			handleFunctionDefinition(ttn);
			break;

		case Function_Call:
			handleCall(ttn);
			break;

		case Loop:
			if (ttn->value == "for")
				ttn = handleLoopFor(ttn);

			else if (ttn->value == "while")
			{
				if (ttn->type == Do_While)
					ttn = handleLoopDoWhile(ttn);

				else
					ttn = handleLoopWhile(ttn);
			}
			break;

		case Assignment:
			ttn = handleAssignment(ttn);

			break;

		case Term:
			ttn = handleTermCondition(ttn);

			break;

		case Value:
			break;

		case Comparison:
			if (!ttn->parent->is(Term))
				return;

			if (ttn->parent != nullptr && ttn->parent->parent != nullptr && ttn->parent->parent->is(Condition))
			{
				const std::string name = getBodyName();

				const std::string first = getTokenAsm(ttn->children[0]);
				const std::string second = getTokenAsm(ttn->children[1]);

				res = "\tMOV EAX, " + second + "\n";
				res += "\tCMP EAX, " + first + "\n";
				res += "\t" + getTokenAsm(ttn) + " " + name + "\n\n";

				addToCurrentBody(res);

				bodies.pushLastBack(name);
			}

			break;

		case Close_Body:
			if (ttn->parent->parent != nullptr && ttn->parent->parent->is(Function_Definition) && ttn->parent->children.back() == ttn && ttn->parent->children.size() != 1 && !ttn->parent->children.at(ttn->i - 1)->is("return"))
			{
				addToCurrentBody("\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n\n");
				bodies.popLastBack();
			}

			break;

		case Keyword:
			if (ttn->is("return"))
			{
				res = "\tMOV EAX, " + getTokenAsm(ttn->children[0]) + "\n";
				res += "\tMOV ESP, EBP\n\tPOP EBP\n\tRET\n\n";
				addToCurrentBody(res);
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

			break;

		default:
			break;
	}

	if (ttn == nullptr)
		return;

	for (TokenTreeNode* child : ttn->children)
		if (child != nullptr)
			generateOutput(child);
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
	return std::to_string(getVariableOffset(varName).first);
}

void Synthesizer::addToCurrentBody(const std::string &str)
{
	if (bodies.isLastEmpty())
		addToBody("$Globals", str);

	else
		addToBody(bodies.lastBody(), str);
}

std::string Synthesizer::getTokenAsm(TokenTreeNode* ttn)
{
	switch (ttn->generalType)
	{
		case Variable_Definition:
		case Variable:
			return asmPtr.at(ttn->type) + " [EBP - " + getVariableOffsetStr(ttn->value) + "]";

		case Function_Definition:
			return "_" + ttn->value.substr(ttn->value.find(' ') + 1);

		case Assignment:
			handleAssignment(ttn);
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

	throw std::runtime_error("The function does not exists!");
}

void Synthesizer::handleFunctionDefinition(TokenTreeNode* ttn)
{
	const std::string name = "_" + ttn->value.substr(ttn->value.find(' ') + 1);
	bodies.pushLastBack(name);

	bodies[name] += "\tMOV EBP, ESP\n\tSUB ESP, " + std::to_string(Globals::functions.at(ttn->value).currentOffset) + "\n\n";
}

void Synthesizer::handleCall(TokenTreeNode* ttn)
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
			str += getVariableOffsetStr(child->value);

		else if (child->is(Value))
			str += child->value;

		else if (child->is(Function_Call))
			str += asmPtr.at(Globals::functions.at(child->value).rType) + " [EBP - " + getVariableOffsetStr(varNames[child->i]) + "]";

		str += "\n";

		addToCurrentBody(str);
	}

	str = "\tCALL _" + ttn->value + "\n\n";
	addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleAssignment(TokenTreeNode* ttn)
{
	if (ttn->children.size() != 2)
		throw std::runtime_error("An Assignment Token must have 2 children!");


	std::string str;
	if(ttn->children[0]->isDataSectionPointer)
	{
		str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", OFFSET FLAT:" + ttn->children[1]->value + "\n";
		addToCurrentBody(str);
	}
	else
	{
		if (ttn->children[1]->is(LogOP))
			handleOrAnd(ttn, ttn->children[1]->is("&&"));

		else if (Helper::vectorFind({ MathOP, BitOP }, ttn->children[1]->generalType))
			ttn = handleMath(ttn);

		else if (ttn->children[1]->is(Comparison))
			handleComparison(ttn);

		else if (ttn->children[1]->is(Variable))
		{
			// this can be turned into 4 lines with turnery expressions
			if (ttn->children[0]->isReference && ttn->children[1]->isReference)
			{
				str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tMOV EDX, DWORD PTR [EAX]\n";
				str += "\tMOV EAX, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tMOV DWORD PTR [EAX], EDX\n\n";
				addToCurrentBody(str);
			}
			else if (ttn->children[1]->isReference)
			{
				str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tMOV EAX, DWORD PTR [EAX]\n";
				str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", EAX\n\n";
				addToCurrentBody(str);
			}
			else if (ttn->children[0]->isReference)
			{
				str = "\tMOV EDX, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tMOV EAX, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tMOV DWORD PTR [EAX], EDX\n\n";
				addToCurrentBody(str);

			}
			else
			{
				str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", EAX\n\n";
				addToCurrentBody(str);
			}
		}

		else if (ttn->children[1]->is(Value))
		{
			if (!ttn->children[0]->isReference)
			{
				str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", " + getTokenAsm(ttn->children[1]) + "\n\n";
				addToCurrentBody(str);
			}
			else
			{
				if(ttn->children[0]->offset != 0)
				{
					str += "\tMOV ESI, " + getTokenAsm(ttn->children[0]) + "\n";
					str += "\tADD ESI, " +  std::to_string(ttn->children[0]->offset * typeByteSize[ttn->children[0]->type == Void ? Int : ttn->children[0]->type]) + "\n";
					str += "\tMOV DWORD PTR [ESI], " + getTokenAsm(ttn->children[1]) + "\n\n";

				}
				else
				{
					str += "\tMOV EAX, " + getTokenAsm(ttn->children[0]) + "\n";
					str += "\tMOV DWORD PTR [EAX], " + getTokenAsm(ttn->children[1]) + "\n\n";
				}
				
				addToCurrentBody(str);
			}
		}

		else if (ttn->children[1]->is(Function_Call))
		{
			handleCall(ttn->children[1]);
			const size_t offset = getVariableOffset(ttn->children[1]->value + "$return").first - getCurrentFunctionOffset(ttn);

			if (offset > 0)
				str = "\tMOV EAX, " + asmPtr.at(Globals::functions.at(ttn->children[1]->value).rType) + " [EBP - " + std::to_string(offset) + "]\n";

			else
				str = "\tMOV EAX, " + asmPtr.at(Globals::functions.at(ttn->children[1]->value).rType) + " [EBP + " + std::to_string(0 - offset) + "]\n";

			if (ttn->children[0]->isReference)
			{
				str += "\tMOV EDX, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tMOV DWORD PTR[EDX], EAX\n";
			}
			else
			{
				str += "\tMOV " + getTokenAsm(ttn->children[0]) + "EAX\n\n";
			}

			addToCurrentBody(str);
			ttn->removeAndDelete(1);

			return nullptr;
		}
	}
	return ttn;
}

void Synthesizer::handleAddSub(TokenTreeNode* ttn)
{
	const std::string command = ttn->children[1]->value == "+" ? "ADD" : "SUB";
	addToCurrentBody("\t" + command + " EAX, EBX\n");
}

void Synthesizer::handleMulDiv(TokenTreeNode* ttn)
{
	const std::string command = ttn->children[1]->value == "*" ? "IMUL" : "IDIV";

	std::string str = "\tCDQ\n";
	str += "\t" + command + " EAX, EBX\n";
	addToCurrentBody(str);
}

void Synthesizer::handleModulo(TokenTreeNode* ttn)
{
	std::string str = "\tCDQ\n";
	str += "\tIDIV EBX\n";
	str += "\tMOV EAX, EDX\n";
	addToCurrentBody(str);
}

void Synthesizer::handleBitwise(TokenTreeNode* ttn)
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

	else
		throw std::runtime_error("\"" + ttn->value + "\" is not a bitwise operator!");

	addToCurrentBody("\t" + command + " EAX, EBX\n");
}

std::string Synthesizer::handleMathOpFloat(TokenTreeNode* ttn)
{
	if (ttn->is("*"))
		return "fmul ";

	if(ttn->is("-"))

		return "fsub ";

	if(ttn->is("/"))
		return "fdiv ";

	if(ttn->is("+"))
		return "fadd ";

	throw std::runtime_error("The current Token is not a floated math operator!");
}

void Synthesizer::handleFloatOp(TokenTreeNode* ttn)
{
	std::string str = "\tfld dword ptr " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\t" + handleMathOpFloat(ttn->children[1]) + "dword ptr " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tfstp dword ptr " + getTokenAsm(ttn->children[0]) + "\n\n";
	addToCurrentBody(str);
}


TokenTreeNode* Synthesizer::handleMath(TokenTreeNode* ttn)
{
	if (ttn->children[1]->children[0]->type == Float)
	{
		handleFloatOp(ttn);
		return ttn;
	}

	std::string str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]->children[0]) += "\n";
	str += "\tMOV EBX, " + getTokenAsm(ttn->children[1]->children[1]) += "\n";
	addToCurrentBody(str);

	if (Helper::vectorFind({ "+", "-" }, ttn->children[1]->value))
		handleAddSub(ttn);

	else if (Helper::vectorFind({ "*", "/" }, ttn->children[1]->value))
		handleMulDiv(ttn);

	else if (Helper::vectorFind(bitwiseOperators, ttn->children[1]->value))
		handleBitwise(ttn);

	str = "\tMOV " + getTokenAsm(ttn->children[0]) += ", EAX\n\n";
	ttn->parent->removeAndDelete(ttn->i);
	addToCurrentBody(str);

	return nullptr;
}

void Synthesizer::handleOrAnd(TokenTreeNode* ttn, const bool isAnd)
{
	std::string str;
	str += "\tMOV eax, " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tSETNZ AL\n\n";
	str += "\tMOV eax, " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tCMP EBX, 0\n";
	str += "\tSETNZ BL\n\n";

	if (isAnd)
		str += "\tAND AL, BL\n";

	else
		str += "\tOR AL, BL\n";

	str += "\tMOVZX EAX, AL\n\n";
	str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", EAX\n\n";
	addToCurrentBody(str);
}

void Synthesizer::handleComparison(TokenTreeNode* ttn)
{
	std::string str;
	str += "\tMOV EAX, " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tCMP EAX, " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tSET" + getTokenAsm(ttn->children[1]).substr(1) + " AL\n";
	str += "\tMOVZX EAX, AL\n";
	str += "\tMOV " + getTokenAsm(ttn->children[0]) + ", EAX\n\n";
	addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleLoopFor(TokenTreeNode* ttn)
{
	const std::string name = getBodyName();


	for (TokenTreeNode* child : ttn->children[0]->children)
		generateOutput(child);

	addToCurrentBody("\tJMP " + name + "_LOOP\n");
	bodies.pushLastBack(name + "_LOOP");

	handleTermLoop(ttn->children[1], name + "_LOOP");

	for (TokenTreeNode* child : ttn->children[2]->children)
		generateOutput(child);

	for (TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	addToCurrentBody("\tJMP " + name + "_LOOP\n");
	bodies.pushLastBack(name + "_LOOP_FINAL");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopWhile(TokenTreeNode* ttn)
{
	const std::string name = getBodyName();

	addToCurrentBody("\tJMP " + name + "_LOOP\n");
	bodies.pushLastBack(name + "_LOOP");


	auto* term = new TokenTreeNode(ttn->children[0]);
	ttn->addChild(term, static_cast<size_t>(1));
	handleTermLoop(term, name + "_LOOP");

	for (TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	addToCurrentBody("\tJMP " + name + "_LOOP\n");
	bodies.pushLastBack(name + "_LOOP_FINAL");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopDoWhile(TokenTreeNode* ttn)
{
	const std::string name = getBodyName();

	bodies.addToCurrentBody("\tJMP " + name + "_LOOP\n");
	bodies.pushLastBack(name + "_LOOP");

	for (TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	handleTermLoop(ttn->children[0], name + "_LOOP");

	bodies.pushLastBack(name + "_LOOP_FINAL");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleTermCondition(TokenTreeNode* ttn)
{
	if (!ttn->is(Term))
		throw std::runtime_error("To hadle a Term a Term Token must be passed!");

	if (ttn->children.size() < 2)
		throw std::runtime_error("Term Token must have 2 children!");

	const std::string name = getBodyName();

	for (auto* child : ttn->children[0]->children)
		generateOutput(child);

	std::string str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJNZ " + name + "\n";

	size_t i = ttn->parent->i;
	if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
		str += "\tJMP " + name + "_ELSE\n\n";

	else
		str += "\tJMP " + name + "_FINAL\n\n";

	addToCurrentBody(str);
	bodies.pushLastBack(name);

	for (const auto* child : ttn->children)
		ttn->removeAndDelete(child->i);

	for (TokenTreeNode* child : ttn->parent->children[1]->children)
		generateOutput(child);

	for (size_t j = 0; j < ttn->parent->children[1]->children.size(); j++)
		ttn->parent->children[1]->removeAndDelete(j);


	i = ttn->parent->i;
	if (i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
	{
		addToCurrentBody("\tJMP " + name + "_FINAL\n");
		bodies.pushLastBack(name + "_ELSE");

		generateOutput(ttn->parent->parent->children[i + 1]);

		ttn->parent->parent->removeAndDelete(i + 1);

		addToCurrentBody("\tJMP " + name + "_FINAL\n");
		bodies.pushLastBack(name + "_FINAL");
	}

	else
	{
		addToCurrentBody("\tJMP " + name + "_FINAL\n");
		bodies.pushLastBack(name + "_FINAL");
	}

	ttn->parent->removeAndDelete(ttn->i);

	return nullptr;
}

void Synthesizer::handleTermLoop(TokenTreeNode* ttn, const std::string& targetName)
{
	if (!ttn->is(Term))
		throw std::runtime_error("To hadle a Term a Term Token must be passed!");

	if (ttn->children.size() < 2)
		throw std::runtime_error("Term Token must have 2 children!");

	for (TokenTreeNode* child : ttn->children[0]->children)
		generateOutput(child);

	std::string name = bodies.lastBody();
	if (!targetName.empty())
		name = targetName;

	std::string str = "\tMOV EAX, " + getTokenAsm(ttn->children[1]) + "\n";
	str += "\tCMP EAX, 0\n";
	str += "\tJZ " + name + "_FINAL\n\n";

	addToCurrentBody(str);
	bodies.pushLastBack(name);

	ttn->parent->removeAndDelete(ttn->i);
}
