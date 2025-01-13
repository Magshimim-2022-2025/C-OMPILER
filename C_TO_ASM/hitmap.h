#include <string>
#include <vector>

// well, tf is a hitmap?
// -- no comment --

template <typename T>

class hitmap
{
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
		if(_hits.size() == 0)
			return "";

		// calculate hit string
		std::string str = "";
		for(int hit : _hits)
		{
			str += hit == 0 ? '0' : '1';
		}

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

		bool allMatch = true;

		for(int i = 0; allMatch && i < std::min(v.size(), _hits.size()); i++)
		{
			// loop would stop the moment one of them is not the same, this code is valid
			allMatch = _hits[i] == v[i];
		}

		return allMatch;
	}

	bool match(int arr[])
	{
		int elements = sizeof(arr) / sizeof(int);
		std::vector<int> ints(arr, arr + elements);
	
		return match(ints);
	}
	
private:

	const std::vector<bool(*)(T)> _functions;
	std::vector<int> _hits;

};