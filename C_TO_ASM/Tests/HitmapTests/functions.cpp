#include "functions.h"

bool isBiggerThanTen(int i)			{return isLargerThan(i, 10);}
bool isBiggerThanFifteen(int i)		{return isLargerThan(i, 15);}
bool isBiggerThanTwenty(int i)		{return isLargerThan(i, 20);}
bool isBiggerThanFifty(int i)		{return isLargerThan(i, 50);}
bool isDivisibleByTwo(int i)		{return isDivisible(i, 2);}
bool isDivisibleByThree(int i)		{return isDivisible(i, 3);}
bool isDivisibleByFour(int i)		{return isDivisible(i, 4);}
bool isDivisibleByFive(int i)		{return isDivisible(i, 5);}
bool isDivisible(int i, int divisor){return i%divisor==0;}
bool isLargerThan(int i, int num)	{return i>num;}
