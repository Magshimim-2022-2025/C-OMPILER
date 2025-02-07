#define A 0

int main()
{
    //int* arr2 = {12, 13, 14, 15};

    int* a = 0;
    int* c = 3;
    float* b = 0;


    *a = c;
    // MOV EAX, DWORD PTR [A_LOC]
    // MOV EDX, DWORD PTR [C_LOC]
    // MOV DWORD PTR [EAX], EDX

    a = *a;
    // MOV EAX, DWORD PTR [A_LOC]
    // MOV EAX, DWORD PTR[EAX]
    // MOV DWORD PTR[A_LOC], EAX

    
    return 0;
}


