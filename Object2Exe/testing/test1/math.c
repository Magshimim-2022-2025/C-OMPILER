#include "math.h"

int power(int a, int b)
{
	int res = a;
	for (int i = 0; i < b; i++)
	{
		res = res * a;
	}
}

int add(int a, int b)
{
	return a + b;
}