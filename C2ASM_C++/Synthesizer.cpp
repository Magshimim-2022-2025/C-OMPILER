#include "Synthesizer.h"

#include <sstream>

TokenTreeNode* Synthesizer::root = Parser::root;
TokenTreeNode* Synthesizer::currentParent = Parser::root;

std::vector<std::string> Synthesizer::bodies;
std::map<std::string, std::pair<TokenType, int>> Synthesizer::variables;


std::string Synthesizer::getBodyName(void)
{
	Synthesizer::bodies.push_back(std::to_string(Synthesizer::bodies.size() + 1));

	return "L" + std::to_string(Synthesizer::bodies.size());
}

std::string Synthesizer::addBodies(TokenTreeNode* ttn, bool inBody, std::string str, int count)
{
	if (ttn->token.type == TokenType::Open_Body || inBody)
	{
		count++;

		if (!inBody)
		{
			std::string str1 = Synthesizer::bodies[0];
			Synthesizer::bodies.erase(Synthesizer::bodies.begin());
			str += "L" + str1 + ": ";
			inBody = true;
		}

		else
			str = " " + Synthesizer::generateOpCodes(ttn->token);

		for (auto& child : ttn->children)
			str += Synthesizer::addBodies(child, true, str, count);

		if (ttn->token.type == TokenType::Keyword && ttn->token.value == "return")
			str += " %eax ret ";
	}

	else
		for (auto& child : ttn->children)
			str = Synthesizer::addBodies(child, false, str, count);

	return str;

}

std::string Synthesizer::generateOpCodes(Token token)
{
	switch (token.type)
	{
		case TokenType::Assignment:
			return "movl";

		case TokenType::Variable_Definition:
			return std::to_string(Synthesizer::variables.at(token.value.substr(token.value.find(' ') + 1)).second) + "(%esp)";

		case TokenType::Function_Definition:
			return "_" + token.value;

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
			return token.value;

		case TokenType::Equal:
			return "je";

		case TokenType::NotEqual:
			return "jne";

		case TokenType::EqualOrGreaterThan:
			return "jge";

		case TokenType::GreaterThan:
			return "jg";

		case TokenType::EqualOrLessThan:
			return "jle";

		case TokenType::LessThan:
			return "jl";

		case TokenType::Add:
			return "add";

		case TokenType::Sub:
			return "sub";

		case TokenType::Mul:
			return "mul";

		case TokenType::Div:
			return "div";

		case TokenType::Keyword:
			if (token.value == "return")
				return "movl";

			break;

		case TokenType::Open_Body:
			return Synthesizer::getBodyName();
	}
	
	return "";
}



std::string Synthesizer::generateOutput(TokenTreeNode* ttn)
{
	std::string str = "";
	
	if (!Helper::vectorFind(comparisonOperators, ttn->token.value))
		str = Synthesizer::generateOpCodes(ttn->token);

	if (ttn->token.type != TokenType::Open_Body)
	{
		for (auto& child : ttn->children)
		{
			if (!Helper::vectorFind(comparisonOperators, ttn->token.value))
			{
				str += " ";
				str += Synthesizer::generateOutput(child);
			}
		}
	}

	else
		str += " ";

	if (Helper::vectorFind(comparisonOperators, ttn->token.value))
	{
		str += Synthesizer::handleComparison(ttn);
		str += " " + Synthesizer::generateOpCodes(ttn->token);
	}

	if (ttn->token.value == "return" && ttn->token.type == TokenType::Keyword)
		str += " %eax ret ";

	return str;
}

std::string Synthesizer::handleComparison(TokenTreeNode* ttn)
{
	TokenTreeNode* left = ttn->children[0];
	TokenTreeNode* right = ttn->children[1];
	int leftOffset = 0, rightOffset = 0;

	if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, left->token.type))
	{
		leftOffset = Synthesizer::variables.at(left->token.value).second;

		if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, right->token.type))
		{
			rightOffset = Synthesizer::variables.at(right->token.value).second;

			return "movl " + std::to_string(rightOffset) + "(%esp) %eax cmpl " + std::to_string(leftOffset) + "(%esp) %eax";
		}

		else
			return "movl " + right->token.value + "(%esp) %eax cmpl " + std::to_string(leftOffset) + "(%esp) %eax";
	}

	else if (Helper::vectorFind({ TokenType::Variable, TokenType::Variable_Definition }, right->token.type))
	{
		rightOffset = Synthesizer::variables.at(right->token.value).second;

		return "movl " + std::to_string(rightOffset) + "(%esp) %eax cmpl " + left->token.value + "(%esp) %eax";
	}

	else
		return "cmpl " + left->token.value + " " + right->token.value;

}

std::string Synthesizer::format(std::string input)
{
	const std::vector<std::string> singleParameterInstructions = {
	"jg", "jne", "je", "jb", "jbe", "jge", "jl", "jle"
	};

	const std::vector<std::string> noParameterInstructions = {
		"ret", "dex"
	};

	std::istringstream iss(input);
	std::string instruction;
	std::string formattedCode;
	int i = -1;

	while (iss >> instruction)
	{
		if (i < 0)
		{
			if (i == -2)
				formattedCode += instruction + ", ";

			else if (i == -1) 
				formattedCode += instruction + "\n";
		}

		else
		{
			formattedCode += instruction + " ";
			i = -3;
		}

		if (Helper::vectorFind(singleParameterInstructions, instruction))
			i++;

		if (Helper::vectorFind(noParameterInstructions, instruction))
		{
			formattedCode += '\n';
			i += 2;
		}

		if (instruction.find(':') != std::string::npos)
		{
			i += 2;
			formattedCode += '\n';
		}

		i++;
	}

	return formattedCode;
}

std::string Synthesizer::synthesize(void)
{
	int offset = 0;

	for (auto& var : Parser::variables)
	{
		if (!var.second.second)
		{
			offset += bytes.at(var.second.first);
			Synthesizer::variables.insert(std::make_pair(var.first, std::make_pair(var.second.first, offset)));
		}
	}

	std::string output = Synthesizer::generateOutput(Synthesizer::root);

	output += Synthesizer::addBodies(Synthesizer::root);

	std::string formatted = ".global _main\n\n" + Synthesizer::format(output);
	std::cout << formatted << std::endl;
	return formatted;
}
