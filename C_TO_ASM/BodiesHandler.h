#pragma once

#include <deque>
#include <map>
#include <string>

class BodiesHandler
{
	private:
		std::map<std::string, size_t> names;
		std::deque<std::string> bodies;

		std::deque<std::string> lastBodies;

	public:

		/// <summary>
		/// A function which returns body's content.
		/// </summary>
		/// <param name="name">The name of the body</param>
		/// <returns>The body's content</returns>
		///
		std::string& operator[] ( const std::string& name );

		/// <summary>
		/// A function which returns the name of the last edited body.
		/// </summary>
		/// <returns>The last edited body</returns>
		[[nodiscard]] const std::string& lastBody () const { return this->lastBodies.back (); }

		/// <summary>
		/// A function which returns the content of the last edited body.
		/// </summary>
		/// <returns>The content of the last edited body</returns>
		[[nodiscard]] const std::string& lastBodyContent () const { return this->bodies.at ( this->names.at ( this->lastBody () ) ); }

		/// <summary>
		/// A function which adds a body name to the back of the edited bodies list.
		/// </summary>
		/// <param name="name">A new body name to push to the back of the edited bodies list</param>
		void pushLastBack ( const std::string& name ) { this->lastBodies.push_back ( name ); }

		/// <summary>
		/// A function which adds a body name to the front of the edited bodies list.
		/// </summary>
		/// <param name="name">A new body name to push to the front of the edited bodies list</param>
		void pushLastFront ( const std::string& name ) { this->lastBodies.push_front ( name ); }

		/// <summary>
		/// A function which removes the name of the last edited body.
		/// </summary>
		void popLastBack () { this->lastBodies.pop_back (); }

		/// <summary>
		/// A function which removes the name of the first edited body.
		/// </summary>
		void popLastFront () { this->lastBodies.pop_front (); }

		/// <summary>
		/// A function which returns whether the last edited body's content is empty
		/// </summary>
		/// <returns>Whether the last edited body's content is empty</returns>
		[[nodiscard]] bool isLastEmpty () const { return this->lastBodies.empty (); }

		/// <summary>
		/// A function which adds content to a body.
		/// </summary>
		/// <param name="name">The name of the body</param>
		/// <param name="str">The content to add</param>
		void addToBody ( const std::string& name, const std::string& str );

		/// <summary>
		/// A function which adds content to the last edited body.
		/// </summary>
		/// <param name="str">The content to add</param>
		void addToCurrentBody ( const std::string& str ) { this->operator[] ( this->lastBody () ) += str; }

		/// <summary>
		/// A function which resets body's content to a new content.
		/// </summary>
		/// <param name="name">The name of the body</param>
		/// <param name="str">The new content</param>
		void setBody ( const std::string& name, const std::string& str );

		/// <summary>
		/// A function which resets the current edited body a new body name.
		/// </summary>
		/// <param name="str">The new body name</param>
		void setCurrentBody ( const std::string& str ) { this->bodies[this->names.at ( this->lastBody () )] = str; }

		/// <summary>
		/// A function which checks if a body exists.
		/// </summary>
		/// <param name="name">The body name</param>
		/// <returns>Whether the given body exists</returns>
		[[nodiscard]] bool hasBody ( const std::string& name ) const { return this->names.contains ( name ); }

		/// <summary>
		/// A function which returns if the current edited body exists in the bodies list.
		/// </summary>
		/// <returns>Whether the current edited body exists in the bodies list</returns>
		[[nodiscard]] bool hasCurrentBody () const;

		/// <summary>
		/// A function which converts the bodies list to string.
		/// </summary>
		/// <returns>The bodies list as string</returns>
		[[nodiscard]] std::string str () const;
};
