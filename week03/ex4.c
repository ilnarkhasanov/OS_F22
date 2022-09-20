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

        for (int i = 0; i < n; i++){
            *(int*)result = *(int*)opr((int*)result, base + i * 4);
        }
    }
    else if (size / n == sizeof(double)){
        result = (double*)malloc(sizeof(double));

        *(double*)result = *(double*)initial_value;

        for (int i = 0; i < n; i++){
            *(double*)result = *(double*)opr((double*)result, base + i * 8);
        }
    }

    return result;
}

void* addInt(const void* a, const void* b){
    int* result = malloc(sizeof(int));
    *result = *(int*)a + *(int*)b;
    return result;
}

void* addDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));
    *result = *(double*)a + *(double*)b;
    return result;
}

void* mulInt(const void* a, const void* b){
    int* result = malloc(sizeof(int));
    *result = *(int*)a * *(int*)b;
    return result;
}

void* mulDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));
    *result = *(double*)a * *(double*)b;
    return result;
}

int main(){
    double arri[] = { 1, 2, 3, 4, 5 };
    double initial_value = 1;

    double* a = aggregate(arri, sizeof(arri), 5, &initial_value, &mulDouble);

    printf("%f", *a);

    free(a);

    return 0;
}