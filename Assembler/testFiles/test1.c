int MakeCalculation(int a, int b)
{
	a += b;
	a -= 2;
	a *= 5;
	b = b/5;
	return 2;
}

int printString(void)
{
	int counter = 0;

	counter += 100;

	return counter;
}

int main(int argc, char** argv)
{
	int a = 10; 
	int b = 15;

	a = MakeCalculation(10, 15);
	b = printString();
	return MakeCalculation(1, 3);
}