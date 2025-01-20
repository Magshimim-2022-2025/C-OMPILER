#include "pch.h"
#include "hitmap.h"
#include "functions.h"
#include <iostream>

TEST(TestCaseName, TestName) {
	std::vector<bool(*)(int)> functions = { isBiggerThanTen, isBiggerThanFifteen, isBiggerThanTwenty, isBiggerThanFifty, isDivisibleByTwo, isDivisibleByThree, isDivisibleByFour, isDivisibleByFive };

	hitmap<int> hm1(functions);

	hitmap<int> hm(functions);
	hm1.calculate(10);
	std::vector<int> test = { 0, 0, 0, 0, 1, 0, 0, 1 };

	EXPECT_TRUE(hm.match("00001001"));
	EXPECT_TRUE(hm.match(test));
	EXPECT_TRUE(hm.match(hm1));
}