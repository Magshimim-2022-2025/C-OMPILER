#define A 1

int main(void)
{
    int a = A ;
    
    if (a == 5)
    {
        if (a == 3)
            return 3;

        else if (a == 2)
            return 2;

        else
            return 7;

        return 5;
    }

    else if (a == 9)
        return 9;

    return 0;
}