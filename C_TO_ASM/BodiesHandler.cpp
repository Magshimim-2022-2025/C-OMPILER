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

const std::string& BodiesHandler::lastBody () const { return this->lastBodies.back (); }

const std::string& BodiesHandler::lastBodyContent () const { return this->bodies.at ( this->names.at ( this->lastBody () ) ); }

void BodiesHandler::pushLastBack ( const std::string& name ) { this->lastBodies.push_back ( name ); }

void BodiesHandler::pushLastFront ( const std::string& name ) { this->lastBodies.push_front ( name ); }

void BodiesHandler::popLastBack () { this->lastBodies.pop_back (); }

void BodiesHandler::popLastFront () { this->lastBodies.pop_front (); }

bool BodiesHandler::isLastEmpty () const { return this->lastBodies.empty (); }

void BodiesHandler::addToBody ( const std::string& name, const std::string& str )
{
	if ( !this->names.contains ( name ) )
		this->names[name] = this->names.size ();

	if ( this->names.at ( name ) >= this->bodies.size () )
		this->bodies.push_back ( name + ":\n" );

	this->bodies[this->names.at ( name )] += str;
}

void BodiesHandler::addToCurrentBody ( const std::string& str ) { this->operator[] ( this->lastBody () ) += str; }

void BodiesHandler::setBody ( const std::string& name, const std::string& str )
{
	if ( !this->names.contains ( name ) )
		this->names[name] = this->names.size ();

	if ( this->names.at ( name ) >= this->bodies.size () )
		this->bodies.push_back ( name + ":\n" );

	this->bodies[this->names.at ( name )] = str;
}

void BodiesHandler::setCurrentBody ( const std::string& str ) { this->bodies[this->names.at ( this->lastBody () )] = str; }

bool BodiesHandler::hasBody ( const std::string& name ) const { return this->names.contains ( name ); }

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
