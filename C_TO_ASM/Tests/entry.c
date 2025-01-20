#define A 1

int main(void)
{
    for (int i = 0; i < 5 && i > 1; i++)
    {
        for (int j = 0; j < i; j++)
	    {
            return i + j;
	    }
    }
    
    int a = 14 > 0 ? 12 : 11;
    
    return 0;
}
