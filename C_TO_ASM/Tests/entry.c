#define A 1

int main(void)
{
    int i = 0;
    while (i < 5)
    {
        int j = 0;
        while (j < i)
        {
            return i * j;
            j++;
        }

        i++;
    }
    
    return 0;
}
