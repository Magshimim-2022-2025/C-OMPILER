#define A 1

int main(void)
{
    int a = 5;
    int b = 10;
    int c = 15;
    int d = 20;

    return a > b ? a : b > c ? b : c > d ? c : d && 1;
    return 0;
}
