#include "BodiesHandler.h"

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
	std::string str = "section .text\n\tglobal _main\n\n";

	for (const auto& body : this->bodies)
		str += body.first + ":\n" + body.second + "\n";

	return str;
}
