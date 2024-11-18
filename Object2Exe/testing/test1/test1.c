#include "test.h"
#include "math.h"

int calc(int a, int b)
{
	return power(add(a, b), add(a / 4, b / 4));
}