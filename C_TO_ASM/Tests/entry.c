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
    
    if (c == '2')
    {
        return 2;
    }

    else if (a == 5)
    {
        return a;
    }

    a += 2;
    c -= '0';

    while (a != 5)
    {
        a += 1;
    }

    while (c != '0' && (a != 5 || 6))
    {
        c += 1;
    }
    return 0;
}   
