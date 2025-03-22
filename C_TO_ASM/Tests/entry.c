#define A 4
#define C 'd'

int a = A;
char c = C;

int add(int a, int b)
{
    return a + b;
}

int main()
{
    int* arr = {2, 3, 4};

    for (int i = 0; i < 3; i++)
    {
        *(arr + 1) -= add(1, 2);
    }
    
    return 0;
}   
