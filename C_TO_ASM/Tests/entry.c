#define A 1

int main()
{
    int a = A;
    
    for (int i = 0; ((i < 5) && (1 != 2) || 123); i++)
        return i;

    return 0;
}