#define A 1

int main(void)
{
    int a = A;

    if (A == a)
    {
        if (A == 2)
            return 2;

        else if (A == 3)
            return 3;

        else
            return 4;

        return 5;
    }

    else if (A == 0)
        return 1;

    return 0;
}