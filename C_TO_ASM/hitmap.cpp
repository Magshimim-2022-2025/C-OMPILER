#include "hitmap.h"

hitmap::hitmap(std::vector<bool(*)(T)> functions)
{
	_functions = functions;
}

std::string hitmap::calculate(T obj)
{
	_hits = [];
	for(bool(*)(T) func : functions)
	{
		_hits.push_back(func(obj) == false ? 0 : 1);
	}

	return getString();
}

std::string hitmap::getString()
{
	std::string str = "";
	for(int hit : _hits)
	{
		str += hit == 0 ? '0' : '1';
	}

	return str;
}