#include "Synthesizer.h"
#include "parser.h"

#include <fstream>
#include <ranges>
#include <algorithm>

size_t Synthesizer::offset = 0;
size_t Synthesizer::bodyCount = 0;

BodiesHandler Synthesizer::bodies;
std::map<TokenType, std::function<TokenTreeNode*(TokenTreeNode*)>> Synthesizer::heatmap { { Assignment, [](TokenTreeNode* ttn) { return handleVariableAssignment(ttn); } }, { VariableDefinition, [](TokenTreeNode* ttn) { return handleVariableDefinition(ttn); } }, { FunctionDefinition, [](TokenTreeNode* ttn) { return handleFunctionDefinition(ttn); } }, { FunctionCall, [](TokenTreeNode* ttn) { return handleCall(ttn); } }, { Loop, [](TokenTreeNode* ttn) { return handleLoop(ttn); } }, { Term, [](TokenTreeNode* ttn) { return handleTermCondition(ttn); } }, { CloseBody, [](TokenTreeNode* ttn) { return handleCloseBody(ttn); } }, { Keyword, [](TokenTreeNode* ttn) { return handleKeyword(ttn); } } };

std::string Synthesizer::synthesize(TokenTreeNode* root, const std::string& path)
{
	generateOutput(root);
	std::string output = ".intel_syntax\n\n";

	output += "\n";

	output += createDataSection();

	output += bodies.str();

	std::replace(output.begin(), output.end(), '$', '_');
	return output;
}

std::string Synthesizer::createDataSection()
{
	std::string output = "";
	if (dataSection.size() > 0)
	{
		std::map<VariableType, std::string> dataType = { { Int, ".long" }, { Float, ".long" }, { Double, ".quad" }, { Char, ".byte" }, { Short, ".short" }, { Long, ".long" }, { LongLong, ".quad" }, { LongDouble, ".quad" }, { String, ".asciz"} };

		output += ".section .data\n";
		for (const auto& var : dataSection)
		{
			VariableType additionalType = UnknownType;

			for (const auto& function : functions | std::views::values)
				if (function.variables.contains(var.first))
					additionalType = function.variables.at(var.first).additionalType;

			if (additionalType == UnknownType)
				additionalType = dataSection[var.first][0].additionalType;

			output += "\t" + var.first + ": " + dataType[additionalType] + " ";

			for (const auto& data : var.second)
				output += data.value + ", ";

			output.pop_back();
			output.pop_back();
			output += "\n";
		}
	}
	return output + "\n";
}

void Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string res;

	if(ttn == nullptr)
		return;

	if(heatmap.contains(ttn->type))
		ttn = heatmap[ttn->type](ttn);

	if(ttn == nullptr)
		return;

	for(TokenTreeNode* child : ttn->children)
		if(child != nullptr)
			generateOutput(child);
}

size_t Synthesizer::getVariableOffset(const std::string& varName)
{
	for(const auto& funcInfo : functions | std::views::values)
		if(funcInfo.variables.contains(varName))
			return funcInfo.variables.at(varName).offset;

	throw std::runtime_error("Couldn't find variable offset for " + varName);
}

std::string Synthesizer::getVariableOffsetStr(const std::string& varName) { return std::to_string(getVariableOffset(varName)); }

void Synthesizer::addToCurrentBody(const std::string& str)
{
	if(bodies.isLastEmpty())
		addToBody("$Globals", str);

	else
		addToBody(bodies.lastBody(), str);
}

std::string Synthesizer::getTokenAsm(const TokenTreeNode* ttn)
{
	switch(ttn->type)
	{
		case VariableDefinition:
		case Variable: 
			if (dataSection.contains(ttn->value))
				return "[" + ttn->value + "]";

			return asmPtr.at(ttn->additionalType) + " [esp + " + std::to_string(getVariableOffset(ttn->value)) + "]";

		case FunctionDefinition: return "_" + ttn->value.substr(ttn->value.find(' ') + 1);

		case Value: 
			if (ttn->is(String))
			{
				std::string name = "str" + std::to_string(dataSection.size());
				dataSection[name] = { Token(ttn->value, ttn->line, ttn->type, ttn->additionalType, ttn->isDataSectionPointer) };
				return "[" + name + "]";
			}

			return ttn->value;

		case Comparison: return comparisons.at(ttn->value);

		default: break;
	}

	throw std::runtime_error("The current token isn't comparison!");
}

size_t Synthesizer::getCurrentFunctionOffset(const TokenTreeNode* ttn)
{
	while(ttn != nullptr && ttn->type != FunctionDefinition)
		ttn = ttn->parent;

	if(ttn != nullptr)
		return functions.at(ttn->value).currentOffset;

	throw std::runtime_error("The function does not exists!");
}

TokenTreeNode* Synthesizer::handleVariableDefinition(TokenTreeNode* ttn)
{
	std::string str = Parser::getCurrentFunction(ttn).name;
	return ttn;
}

TokenTreeNode* Synthesizer::handleFunctionDefinition(TokenTreeNode* ttn)
{
	const std::string name = "_" + ttn->value.substr(ttn->value.find(' ') + 1);
	bodies.pushLastBack(name);

	bodies[name] += "\tpush ebp\n\tmov ebp, esp\n\tsub esp, " + std::to_string(functions.at(ttn->value).currentOffset) + "\n\n";

	return ttn;
}

TokenTreeNode* Synthesizer::handleCall(TokenTreeNode* ttn)
{
	std::deque<TokenTreeNode*> arguments = {};

	if (functions.at(ttn->value).start != nullptr && !functions.at(ttn->value).start->children.empty())
		arguments = functions.at(ttn->value).start->children[0]->children;

	std::deque<std::string> varNames;

	for(const TokenTreeNode* argument : arguments)
		if(argument->is(VariableDefinition))
			varNames.push_back(argument->value);

	std::string str;
	std::string name = "";
	size_t offset = 0;

	for (const TokenTreeNode* child : ttn->children[0]->children)
	{

		VariableType additionalType = UnknownType;

		for (const auto& function : functions)
			for (const auto& var : function.second.variables)
				if (var.first == child->value)
					additionalType = var.second.additionalType;

		if (additionalType == UnknownType)
			additionalType = child->additionalType;

		std::string ax = variableTypeSize[additionalType] == 4 ? "eax" : "al";

		str = "";

		if (child->is(Variable))
			str += "\tmov " + ax + ", " + getTokenAsm(child) + "\n";

		str += "\tmov " + asmPtr[child->additionalType] + " [esp + " + std::to_string(offset) + "], ";

		if (child->is(String))
			offset += 4;

		else
			offset += variableTypeSize[child->additionalType];

		if (child->is(Variable))
			str += ax + "\n";

		else if (child->is(Value))
		{
			name = getTokenAsm(child);

			if (name.starts_with("[") && name.ends_with("]"))
			{
				name.pop_back();
				name.erase(name.begin());

				name = "OFFSET FLAT:" + name;
			}

			str += name;
		}

		else if (child->is(FunctionCall))
			str += asmPtr.at(functions.at(child->value).rType) + " [esp + " + getVariableOffsetStr(varNames[child->i] + "]");

		addToCurrentBody(str + "\n");
	}

	str = "\tcall _" + ttn->value + "\n";
	//str += "\tadd esp, " + std::to_string(offset) + "\n\n";

	addToCurrentBody(str);

	return ttn;
}

TokenTreeNode* Synthesizer::handleVariableAssignment(TokenTreeNode* ttn)
{
	if(ttn->children.size() != 2)
		throw std::runtime_error("An Assignment Token must have 2 children!");


	std::string str;

	if (ttn->children[0]->is(VariableDefinition) && ttn->children[1]->is(Value) && (ttn->children[0]->value.starts_with("$") || ttn->children[0]->is(Char)))
	{
		Token tn = *ttn->children[1];
		dataSection[ttn->children[0]->value].push_back(tn);
		ttn->parent->removeAndDelete(ttn->i);
		return nullptr;
	}

	else
	{
		if (ttn->children[1]->is(LogOP))
			handleOrAnd(ttn);

		else if (Helper::vectorFind({ MathOP, BitOP }, ttn->children[1]->type))
			ttn = handleMath(ttn);

		else if (ttn->children[1]->is(Comparison))
			handleComparison(ttn);

		else if (ttn->children[1]->is(Variable))
		{
			// this can be turned into 4 lines with turnery expressions
			if (ttn->children[0]->isReference && ttn->children[1]->isReference)
			{
				str = "\tmov eax, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tmov edx, dword ptr[eax]\n";
				str += "\tmov eax, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tmov dword ptr [eax], edx\n\n";
				addToCurrentBody(str);
			}
			else if (ttn->children[1]->isReference)
			{
				str = "\tmov eax, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tmov eax, dword ptr [eax]\n";
				str += "\tmov " + getTokenAsm(ttn->children[0]) + ", eax\n\n";
				addToCurrentBody(str);
			}
			else if (ttn->children[0]->isReference)
			{
				str = "\tmov edx, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tmov eax, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tmov dword ptr [eax], edx\n\n";
				addToCurrentBody(str);

			}
			else
			{
				str = "\tmov eax, " + getTokenAsm(ttn->children[1]) + "\n";
				str += "\tmov " + getTokenAsm(ttn->children[0]) + ", eax\n\n";
				addToCurrentBody(str);
			}
		}

		else if (ttn->children[1]->is(Value))
		{
			if (!ttn->children[0]->isReference)
			{
				str += "\tmov " + getTokenAsm(ttn->children[0]) + ", " + getTokenAsm(ttn->children[1]) + "\n\n";
				addToCurrentBody(str);
			}
			else
			{
				if(ttn->children[0]->offset != "0")
				{
					str += "\tmov esi, " + ttn->children[0]->value + "\n";
					str += "\tADD esi, " +  ttn->children[0]->offset + "\n";
					str += "\tmov dword ptr [esi], " + getTokenAsm(ttn->children[1]) + "\n\n";

				}
				else
				{
					str += "\tmov eax, " + getTokenAsm(ttn->children[0]) + "\n";
					str += "\tmov dword ptr [eax], " + getTokenAsm(ttn->children[1]) + "\n\n";
				}
				
				addToCurrentBody(str);
			}
		}

		else if (ttn->children[1]->is(FunctionCall))
		{
			handleCall(ttn->children[1]);
			const std::string name = functions.at(ttn->children[1]->value).returnVar;

			if (offset > 0)
				str = "\tmov eax, " + asmPtr.at(functions.at(ttn->children[1]->value).rType) + "[" + name + "]\n";

			else
				str = "\tmov eax, " + asmPtr.at(functions.at(ttn->children[1]->value).rType) + "[" + name + "]\n";

			if (ttn->children[0]->isReference)
			{
				str += "\tmov edx, " + getTokenAsm(ttn->children[0]) + "\n";
				str += "\tmov dword ptr[edx], eax\n";
			}
			else
			{
				str += "\tmov " + getTokenAsm(ttn->children[0]) + ", eax\n\n";
			}

			addToCurrentBody(str);
			ttn->removeAndDelete(1);

			return nullptr;
		}
	}
	return ttn;
}

void Synthesizer::handleFloatOp(const TokenTreeNode* ttn)
{
	std::string str = "\tfld dword ptr " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\t" + math.at(ttn->children[1]->value) + "dword ptr " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tfstp dword ptr " + getTokenAsm(ttn->children[0]) + "\n\n";
	addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleMath(TokenTreeNode* ttn)
{
	if(ttn->children[1]->children[0]->additionalType == Float)
	{
		handleFloatOp(ttn);
		return ttn;
	}

	std::string ax = "eax", bx = "ebx", cx = "ecx", dx = "edx";

	if (ttn->children[0]->is(Char))
	{
		ax = "al";
		bx = "bl";
		cx = "cl";
		dx = "dl";
	}
	
	std::string str = "\tmov " + ax + ", " + getTokenAsm(ttn->children[1]->children[0]) += "\n";
	str += "\tmov " + bx + ", " + getTokenAsm(ttn->children[1]->children[1]) += "\n";
	addToCurrentBody(str);

	if(ttn->children[1]->is("*", "/", "%"))
		addToCurrentBody("\tcdq\n");

	addToCurrentBody("\t" + math.at(ttn->children[1]->value) + " " + ax + ", " + bx + "\n\n");

	if(ttn->children[1]->is(("%")))
		addToCurrentBody("\tmov " + ax + ", " + dx + "\n");

	str = "\tmov " + getTokenAsm(ttn->children[0]) += ", " + ax + "\n\n";
	ttn->parent->removeAndDelete(ttn->i);
	addToCurrentBody(str);

	return nullptr;
}

void Synthesizer::handleOrAnd(const TokenTreeNode* ttn)
{
	std::string command = ttn->children[1]->is("&&") ? "and" : "or";
	std::string ax = bytes.at(ttn->children[0]->additionalType) == 4 ? "eax" : "al";
	std::string str;

	str += "\tmov " + ax + ", " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\t" + command + " " + ax + ", " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tcmp " + ax + ", 0\n";
	str += "\tsetn al\n";

	if (ax == "eax")
		str += "\tmovzx eax, al\n";

	str += "\tmov " + getTokenAsm(ttn->children[0]) + ", " + ax + "\n\n";


	addToCurrentBody(str);
}

void Synthesizer::handleComparison(const TokenTreeNode* ttn)
{
	std::string str;
	str += "\tmov eax, " + getTokenAsm(ttn->children[1]->children[0]) + "\n";
	str += "\tcmp eax, " + getTokenAsm(ttn->children[1]->children[1]) + "\n";
	str += "\tSET" + getTokenAsm(ttn->children[1]).substr(1) + " al\n";
	str += "\tmovzx eax, al\n";
	str += "\tmov " + getTokenAsm(ttn->children[0]) + ", eax\n\n";
	addToCurrentBody(str);
}

TokenTreeNode* Synthesizer::handleCloseBody(TokenTreeNode* ttn)
{
	if(ttn->parent->parent != nullptr && ttn->parent->parent->is(FunctionDefinition) && ttn->parent->children.back() == ttn && ttn->parent->children.size() != 1 && !ttn->parent->children.at(ttn->i - 1)->is("return"))
	{
		addToCurrentBody("\tmov esp, ebp\n\tpop ebp\n\tret\n\n");
		bodies.popLastBack();
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleKeyword(TokenTreeNode* ttn)
{
	if(ttn->is("return"))
	{
		FunctionHeader h = Parser::getCurrentFunction(ttn);
		std::string ax = variableTypeSize[h.rType] == 4 ? "eax" : "al";
		
		std::string res = "\tmov " + ax + ", " + getTokenAsm(ttn->children[0]) + "\n";
		res += "\tmov [" + h.name + "_return]" + ", " + ax + "\n";
		res += "\tmov esp, ebp\n\tpop ebp\n\tret\n\n";
		addToCurrentBody(res);
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleLoopFor(const TokenTreeNode* ttn)
{
	const std::string name = getBodyName();

	for(TokenTreeNode* child : ttn->children[0]->children)
		generateOutput(child);

	addToCurrentBody("\tjmp " + name + "_loop\n");
	bodies.pushLastBack(name + "_loop");

	handleTermLoop(ttn->children[1], name + "_loop");

	for(TokenTreeNode* child : ttn->children[2]->children)
		generateOutput(child);

	for(TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	addToCurrentBody("\tjmp " + name + "_loop\n");
	bodies.pushLastBack(name + "_loop_final");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopWhile(TokenTreeNode* ttn)
{
	const std::string name = getBodyName();

	addToCurrentBody("\tjmp " + name + "_loop\n");
	bodies.pushLastBack(name + "_loop");

	auto* term = new TokenTreeNode(ttn->children[0]);
	ttn->addChild(term, static_cast<size_t>(1));
	handleTermLoop(term, name + "_loop");

	for(TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	addToCurrentBody("\tjmp " + name + "_loop\n");
	bodies.pushLastBack(name + "_loop_final");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoopDoWhile(const TokenTreeNode* ttn)
{
	const std::string name = getBodyName();

	bodies.addToCurrentBody("\tjmp " + name + "_loop\n");
	bodies.pushLastBack(name + "_loop");

	for(TokenTreeNode* child : ttn->children[1]->children)
		generateOutput(child);

	handleTermLoop(ttn->children[0], name + "_loop");

	bodies.pushLastBack(name + "_loop_final");

	ttn->parent->removeAndDelete(ttn->i);
	return nullptr;
}

TokenTreeNode* Synthesizer::handleLoop(TokenTreeNode* ttn)
{
	if(ttn->value == "for")
		ttn = handleLoopFor(ttn);

	else if(ttn->value == "while")
	{
		if(ttn->additionalType == DoWhile)
			ttn = handleLoopDoWhile(ttn);

		else
			ttn = handleLoopWhile(ttn);
	}

	return ttn;
}

TokenTreeNode* Synthesizer::handleTermCondition(TokenTreeNode* ttn)
{
	if(!ttn->is(Term))
		throw std::runtime_error("To handle a Term a Term Token must be passed!");

	if(ttn->children.size() < 2)
		throw std::runtime_error("Term Token must have 2 children!");

	const std::string name = getBodyName();

	for(auto* child : ttn->children[0]->children)
		generateOutput(child);

	std::string str = "\tmov eax, " + getTokenAsm(ttn->children[0]->children.back()->children[0]) + "\n";
	str += "\tcmp eax, 0\n";
	str += "\tjnz " + name + "\n";

	size_t i = ttn->parent->i;
	if(i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
		str += "\tjmp " + name + "_else\n\n";

	else
		str += "\tjmp " + name + "_final\n\n";

	addToCurrentBody(str);
	bodies.pushLastBack(name);

	for(const auto* child : ttn->children)
		ttn->removeAndDelete(child->i);

	for(TokenTreeNode* child : ttn->parent->children[1]->children)
		generateOutput(child);

	for(size_t j = 0; j < ttn->parent->children[1]->children.size(); j++)
		ttn->parent->children[1]->removeAndDelete(j);

	i = ttn->parent->i;
	if(i < ttn->parent->parent->children.size() && Helper::vectorFind({ "else if", "else" }, ttn->parent->parent->children[i + 1]->value))
	{
		addToCurrentBody("\tjmp " + name + "_final\n");
		bodies.pushLastBack(name + "_else");

		generateOutput(ttn->parent->parent->children[i + 1]);

		ttn->parent->parent->removeAndDelete(i + 1);

		addToCurrentBody("\tjmp " + name + "_final\n");
		bodies.pushLastBack(name + "_final");
	}

	else
	{
		addToCurrentBody("\tjmp " + name + "_final\n");
		bodies.pushLastBack(name + "_final");
	}

	ttn->parent->removeAndDelete(ttn->i);

	return nullptr;
}

void Synthesizer::handleTermLoop(const TokenTreeNode* ttn, const std::string& targetName)
{
	if(!ttn->is(Term))
		throw std::runtime_error("To handle a Term a Term Token must be passed!");

	if(ttn->children.size() < 2)
		throw std::runtime_error("Term Token must have 2 children!");

	for(TokenTreeNode* child : ttn->children[0]->children)
		generateOutput(child);

	std::string name = bodies.lastBody();
	if(!targetName.empty())
		name = targetName;

	std::string str = "\tmov eax, " + getTokenAsm(ttn->children[1]) + "\n";
	str += "\tcmp eax, 0\n";
	str += "\tjz " + name + "_final\n\n";

	addToCurrentBody(str);
	bodies.pushLastBack(name);

	ttn->parent->removeAndDelete(ttn->i);
}