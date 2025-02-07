#define A 0

int main()
{
    //int* arr2 = {12, 13, 14, 15};

    int* a = 0;
    int* c = 3;
    float* b = 0;


    *a = c;

    *c = a;


    a = *a;
    *a = a;
    a = *c;

    *a = *c;

    *a = 4;

    
    return 0;
}


