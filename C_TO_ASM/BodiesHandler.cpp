#include "BodiesHandler.h"
#include "Globals.hpp"
#include <iostream>

std::string& BodiesHandler::operator[](const std::string& name)
{
	return this->bodies[name];
}

void BodiesHandler::addToBody(const std::string& name, const std::string& str)
{
	this->bodies[name] += str;
}

void BodiesHandler::setBody(const std::string& name, const std::string& str)
{
	this->bodies[name] = str;
}

bool BodiesHandler::hasCurrentBody() const
{
	if(this->lastBodies.empty())
		return false;

	return this->hasBody(this->lastBody());
}

std::string BodiesHandler::str() const
{
	std::string str = ".text\n";

	for (const auto& body : this->bodies)
	{
		if (functions.contains(body.first.substr(1)))
		{
			str += "\t .global \t" + body.first + "\n";
			str += "\t.def\t" + body.first + ";\t.scl\t2;\t.type\t32;\t.endef\n";
		}

		str += body.first + ":\n" + body.second + "\n";
	}

	return str;
}
