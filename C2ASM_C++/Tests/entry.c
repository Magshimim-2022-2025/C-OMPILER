#define A 4
#define B 5
#define C 6
int main()
{
    int a = A;
    int b = B;
    int c = C;

    if (b < a)
        return 1;

    if (c < b)
        return 2;

    if (a < c)
        return 3;
    return 0;
}