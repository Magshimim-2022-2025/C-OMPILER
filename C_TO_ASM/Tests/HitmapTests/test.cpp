#include "hitmap.h"
#include "functions.h"
#include <iostream>

std::vector<bool(*)(int)> functions = {isBiggerThanTen, isBiggerThanFifteen, isBiggerThanTwenty, isBiggerThanFifty, isDivisibleByTwo, isDivisibleByThree, isDivisibleByFour, isDivisibleByFive};

int main(int argc, char const *argv[])
{
	hitmap<int> hm1(functions);

	hitmap<int> hm(functions);
	
	std::string str = hm.calculate(10);
	std::cout << str << std::endl;
	
	hm1.calculate(10);

	int arr[8] = {0, 0, 0, 0, 1, 0, 0, 1};
	std::vector<int> test = {0, 0, 0, 0, 1, 0, 0, 1};

	std::cout << hm.match("00001001") << std::endl;
	std::cout << hm.match(arr) << std::endl;
	std::cout << hm.match(test) << std::endl;
	std::cout << hm.match(hm1) << std::endl;


	return 0;
}