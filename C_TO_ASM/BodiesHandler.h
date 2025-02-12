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
		std::string& operator[] ( const std::string& name );

		[[nodiscard]] const std::string& lastBody () const;
		[[nodiscard]] const std::string& lastBodyContent () const;
		void pushLastBack ( const std::string& name );
		void pushLastFront ( const std::string& name );
		void popLastBack ();
		void popLastFront ();
		[[nodiscard]] bool isLastEmpty () const;

		void addToBody ( const std::string& name, const std::string& str );
		void addToCurrentBody ( const std::string& str );
		void setBody ( const std::string& name, const std::string& str );
		void setCurrentBody ( const std::string& str );
		[[nodiscard]] bool hasBody ( const std::string& name ) const;
		[[nodiscard]] bool hasCurrentBody () const;
		[[nodiscard]] std::string str () const;
};
