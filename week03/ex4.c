#include <stdio.h>
#include <stdlib.h>

void* aggregate(
    void* base, // the pointer to the type
    size_t size, // the size of the array datatype
    int n, // the number of items of the array
    void* initial_value, // the pointer to the initial value of the aggregation operation
    void* (*opr) (const void*, const void*) // the function pointer, used to apply the corresponding operation on the parameters
    ){
    void* result;

    if (size / n == sizeof(int)){
        result = (int*)malloc(sizeof(int));
        *(int*)result = *(int*)initial_value;

        for (int i = 0; i < n - 1; i+=2){
            printf("%d\n", *(int*)opr(base+4*i, base+4*(i+1)));
            *(int*)result += *(int*)opr(base, base+4);
        }
    }
    else if (size / n == sizeof(double)){
        result = (double*)malloc(sizeof(double));
    }

    // printf("%d\n", *(int*)opr((int*)base, (int*)(base+1)));

    // int a = 4;
    // int b = 3;

    // printf("%d\n", *(int*)opr(base, base+4));

    return result;
}

int* sum(const int* a, const int* b){
    int* result = malloc(sizeof(int));
    *result = *a + *b;
    return result;
}

int main(){
    int arri[] = { 1, 2, 3, 4, 5 };
    int initial_value = 0;

    int* a = aggregate(arri, sizeof(arri), 5, &initial_value, &sum);

    printf("%d", *a);

    free(a);

    return 0;
}