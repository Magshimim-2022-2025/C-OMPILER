#define A 1

int main(void)
{
    for (int i = 0; i < 5 && 1 != 2; i++)
        return i;
    
    return 0;
}
