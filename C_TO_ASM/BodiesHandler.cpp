#include "BodiesHandler.h"

#include <iostream>

std::string& BodiesHandler::operator[](const std::string& name)
{
	if (this->names.find(name) == this->names.end())
		this->names[name] = this->names.size();

	if (this->names.at(name) >= this->bodies.size())
		this->bodies.push_back(name + ":\n");

	return this->bodies[this->names.at(name)];
}

const std::string& BodiesHandler::lastBody(void) const
{
	return this->lastBodies.back();
}

const std::string& BodiesHandler::lastBodyContent(void) const
{
	return this->bodies.at(this->names.at(this->lastBody()));
}

void BodiesHandler::pushLastBack(const std::string& name)
{
	this->lastBodies.push_back(name);
}

void BodiesHandler::pushLastFront(const std::string& name)
{
	this->lastBodies.push_front(name);
}

void BodiesHandler::popLastBack(void)
{
	this->lastBodies.pop_back();
}

void BodiesHandler::popLastFront(void)
{
	this->lastBodies.pop_front();
}

bool BodiesHandler::isLastEmpty(void)
{
	return this->lastBodies.empty();
}

void BodiesHandler::addToBody(const std::string& name, const std::string& str)
{
	if (this->names.find(name) == this->names.end())
		this->names[name] = this->names.size();

	if (this->names.at(name) >= this->bodies.size())
		this->bodies.push_back(name + ":\n");

	this->bodies[this->names.at(name)] += str;
}

void BodiesHandler::addToCurrentbody(const std::string& str)
{
	this->operator[](this->lastBody()) += str;
}

void BodiesHandler::setBody(const std::string& name, const std::string& str)
{
	if (this->names.find(name) == this->names.end())
		this->names[name] = this->names.size();

	if (this->names.at(name) >= this->bodies.size())
		this->bodies.push_back(name + ":\n");

	this->bodies[this->names.at(name)] = str;
}

void BodiesHandler::setCurrentBody(const std::string& str)
{
	this->bodies[this->names.at(this->lastBody())] = str;
}

bool BodiesHandler::hasBody(const std::string& name) const
{
	return this->names.find(name) != this->names.end();
}

bool BodiesHandler::hasCurrentBody(void) const
{
	if (this->lastBodies.empty())
		return false;

	return this->hasBody(this->lastBody());
}

std::string BodiesHandler::str(void) const
{
	std::string str = "";

	for (const std::string& body : this->bodies)
		str += body + "\n";

	return str;
}
