#define A 1

int main(void)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < i; j++)
        {
            return i * j;
        }
    }
    
    return 0;
}
