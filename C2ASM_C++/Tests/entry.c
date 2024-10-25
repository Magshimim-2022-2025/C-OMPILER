#define A 4
#define B 15
#define C 48
 
int main()
{
    int a = A;
    int b = B;
    int c = C;

    if ((a != b && a != c) && (c != b || c != 5))
    {
        return a;
    }


    return b;
}