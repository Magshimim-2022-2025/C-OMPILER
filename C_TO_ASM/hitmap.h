#include <string>
#include <vector>
#include <algorithm>

// well, tf is a hitmap?
// -- no comment --

template <typename T>

class hitmap
{

private:

	const std::vector<bool(*)(T)> _functions;
	std::vector<int> _hits;

public:
	hitmap(std::vector<bool(*)(T)> functions) : _functions(functions.begin(), functions.end()){}

	//get value
	std::string calculate(T obj)
	{
		_hits = {};

		for(int i = 0; i < _functions.size(); i++)
		{
			bool(*func)(T) = _functions[i];
		
			// get hits
			_hits.push_back(func(obj) == false ? 0 : 1);
		}

		return getString();
	}

	std::string getString()
	{
		if(_hits.empty())
			return "";

		// calculate hit string
		std::string str;
		std::transform(_hits.begin(), _hits.end(), std::back_inserter(str), [](int hit) { return hit == 0 ? '0' : '1'; });
		
		return str;
	}

	 
	// check matches
	bool match(std::string s)
	{
		return getString() == s;
	}

	bool match(hitmap h)
	{
		return h.getString() == getString();
	}

	bool match(std::vector<int> v)
	{
		if(v.size() != _hits.size())
		{
			return false;
		}

		for (int i = 0; i < std::min(v.size(), _hits.size()); i++)
		{
			if (_hits[i] != v[i])
			{
				return false;
			}
		}

		return true;
	}
};