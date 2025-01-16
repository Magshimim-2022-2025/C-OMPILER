#include "ParserNewFunctions.h"
#include "hitmap.h"

class ParserNew
{
public:
	ParserNew();
	~ParserNew();
private:
	void parse();
	void generateAst();	

	static const std::vector<void(*)(Token)> functions;
	static const std::map<TokenType, int> TokenTypeToFunctionIndex;

};

