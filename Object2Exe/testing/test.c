#include <stdio.h>
#include "test.h"

int printf (const char * any, ...)
{
	return 10;
}

int main(void)
{
	printf("hello, world!");
	printf("%d", calc(15, 17));
	return 10;
}