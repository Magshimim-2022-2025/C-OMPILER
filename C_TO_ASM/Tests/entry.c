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

    int i = 0;

    *(arr + i) = 12;
}   
