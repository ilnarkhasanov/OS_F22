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
        int* pointer_size = (int*)malloc(sizeof(int));
        *pointer_size = n;

        *(int*)result = *(int*)initial_value;

        for (int i = 0; i < n; i++){
            *(int*)result += *(int*)opr(pointer_size, base + i * 4);
        }
    }
    else if (size / n == sizeof(double)){
        result = (double*)malloc(sizeof(double));
        double* pointer_size = (double*)malloc(sizeof(double));
        *pointer_size = n;

        *(double*)result = *(double*)initial_value;

        for (int i = 0; i < n; i++){
            *(double*)result += *(double*)opr(pointer_size, base + i * 8);
        }
    }

    return result;
}

void* addInt(const void* a, const void* b){
    int* result = malloc(sizeof(int));

    *(int*)a = 0;

    *result = *(int*)a + *(int*)b;
    return result;
}

void* addDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));

    *(double*)a = 0;

    *result = *(double*)a + *(double*)b;
    return result;
}

void* mulInt(const void* a, const void* b){
    int* result = malloc(sizeof(int));
    
    *(int*)a = 1;
    
    *result = *(int*)a * *(int*)b;
    return result;
}

void* mulDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));

    *(double*)a = 1;

    *result = *(double*)a * *(double*)b;
    return result;
}

void* meanInt(const void* a, const void* b){
    int* result = malloc(sizeof(int));

    printf("%f\n", *(double*)b / *(double*)a);

    *result = (int)(*(double*)b / *(double*)a);
    return result;
}

void* meanDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));
    *result =  *(double*)b / *(double*)a;
    return result;
}

int main(){
    int arri[] = { 1, 2, 3, 4, 6 };
    int initial_value = 0;

    int* a = aggregate(arri, sizeof(arri), 5, &initial_value, &meanInt);

    printf("%d", *a);

    free(a);

    return 0;
}