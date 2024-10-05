#include "stdio.h"

int calculate(int a, int b)
{
	return a + b;
}

int main(void)
{
	printf("hello, world!");
	printf("%d", calculate(15, 17));
	return 0;
}