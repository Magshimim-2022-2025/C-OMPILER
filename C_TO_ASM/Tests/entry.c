#define A 1

int main()
{
    int a = A;
    
    if ((5 != 6 || (a > 5)) && (a == 5 || (a == 6)) && 123)
        return a;

    return 0;
}