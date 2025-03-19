int dvideByTwo(int c)
{
	return c/5;
}

int calcTheValue(int a, int b)
{
	return dvideByTwo(a * b);
}


int main(void)
{
	int a = 10;
	int b = 15;

	a += b;
	a = a * b;
	a /= 5;

	return calcTheValue(a, b);
}