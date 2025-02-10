#define A 1

int main()
{
    int a = 4;
    int b = 3;
    int c = 2;
    int d = 1;
    
    int res = a > b ? a : b > c ? b : c > d ? c : d;

    return 0;
}

int temp(int a, int b)
{
    return a;
}


