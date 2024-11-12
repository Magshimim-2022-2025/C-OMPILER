int MakeCalculation(int a, int b)
{
	a += b;
	a -= 2;
	a *= 5;
	b = b/5;
	return 2;
}

int printString(char* str)
{
	int counter = 0;
	for (int i = 0; i < 13; ++i)
	{
		counter += str[i];
	}
	return counter;
}

int main(int argc, char** argv)
{
	int a = 10; 
	int b = 15;

	a = MakeCalculation(10, 15);
	b = printString("hello, world!");
}