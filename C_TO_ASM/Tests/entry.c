#define A 1

int main()
{
    int a = A;
    
    if (1 != 5 || a != 5 && (a > 19))
        return 7;

    return 0;
}