#include <stdio.h>
#include "test.h"

int printf (const char * any, ...)
{
	return calc(15, 17);
}

int main(void)
{
	printf("%d");
	return calc(15, 17);
}