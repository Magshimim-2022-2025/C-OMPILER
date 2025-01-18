#pragma once

#include <string>
#include <deque>
#include <map>


class BodiesHandler
{
	private:
		std::map<std::string, size_t> names;
		std::deque<std::string> bodies;

		std::deque<std::string> lastBodies;

	public:
		std::string& operator[](const std::string& name);

		const std::string& lastBody(void) const;
		const std::string& lastBodyContent(void) const;
		void pushLastBack(const std::string& name);
		void pushLastFront(const std::string& name);
		void popLastBack(void);
		void popLastFront(void);
		bool isLastEmpty(void);

		void addToBody(const std::string& name, const std::string& str);
		void addToCurrentbody(const std::string& str);
		void setBody(const std::string& name, const std::string& str);
		void setCurrentBody(const std::string& str);
		bool hasBody(const std::string& name) const;
		bool hasCurrentBody(void) const;
		std::string str(void) const;
};

