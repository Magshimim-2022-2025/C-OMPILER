#include "BodiesHandler.h"

#include <iostream>

std::string& BodiesHandler::operator[] ( const std::string& name )
{
	if ( !this->names.contains ( name ) )
		this->names[name] = this->names.size ();

	if ( this->names.at ( name ) >= this->bodies.size () )
		this->bodies.push_back ( name + ":\n" );

	return this->bodies[this->names.at ( name )];
}

void BodiesHandler::addToBody ( const std::string& name, const std::string& str )
{
	if ( !this->names.contains ( name ) )
		this->names[name] = this->names.size ();

	if ( this->names.at ( name ) >= this->bodies.size () )
		this->bodies.push_back ( name + ":\n" );

	this->bodies[this->names.at ( name )] += str;
}

void BodiesHandler::setBody ( const std::string& name, const std::string& str )
{
	if ( !this->names.contains ( name ) )
		this->names[name] = this->names.size ();

	if ( this->names.at ( name ) >= this->bodies.size () )
		this->bodies.push_back ( name + ":\n" );

	this->bodies[this->names.at ( name )] = str;
}

bool BodiesHandler::hasCurrentBody () const
{
	if ( this->lastBodies.empty () )
		return false;

	return this->hasBody ( this->lastBody () );
}

std::string BodiesHandler::str () const
{
	std::string str;

	for ( const std::string& body : this->bodies )
		str += body + "\n";

	return str;
}
