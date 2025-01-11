#include <string>
#include <vector>

// well, tf is a hitmap?
// -- no comment --

template <typename T>

class hitmap
{
public:
	hitmap(std::vector<bool(*)(T)> functions);
	~hitmap();

	std::string calculate(T obj);
	std::string getString();
	
private:

	const std::vector<bool(*)(T)> _functions;
	std::vector<int> _hits;

};