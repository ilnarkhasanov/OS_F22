#include <stdio.h>
#include <stdlib.h>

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
    *result = *(int*)b / *(int*)a;
    return result;
}

void* meanDouble(const void* a, const void* b){
    double* result = malloc(sizeof(double));
    *result =  *(double*)b / *(double*)a;
    return result;
}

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
            if (opr == &mulInt){
                *(int*)result *= *(int*)opr(pointer_size, base + i * 4);
            }
            else{
                *(int*)result += *(int*)opr(pointer_size, base + i * 4);
            }
        }
    }
    else if (size / n == sizeof(double)){
        result = (double*)malloc(sizeof(double));
        double* pointer_size = (double*)malloc(sizeof(double));
        *pointer_size = n;

        *(double*)result = *(double*)initial_value;

        for (int i = 0; i < n; i++){
            if (opr == &mulDouble){
                *(double*)result *= *(double*)opr(pointer_size, base + i * 8);
            }
            else{
                *(double*)result += *(double*)opr(pointer_size, base + i * 8);
            }
        }
    }

    return result;
}

int main(){
    int arr_int[] = { 1, 2, 3, 4, 5 };
    int initial_value_int = 0;
    
    int* a = aggregate(arr_int, sizeof(arr_int), 5, &initial_value_int, &addInt);

    printf("%d\n", *a);
    free(a);

    double arr_double[] = { 1.5, 2, 3, 4, 5 };
    double initial_value_double = 0;
    
    double* b = aggregate(arr_double, sizeof(arr_double), 5, &initial_value_double, &addDouble);

    printf("%f\n", *b);
    free(b);

    initial_value_int = 1;
    int* c = aggregate(arr_int, sizeof(arr_int), 5, &initial_value_int, &mulInt);

    printf("%d\n", *c);
    free(c);

    initial_value_double = 1;
    double* d = aggregate(arr_double, sizeof(arr_double), 5, &initial_value_double, &mulDouble);

    printf("%f\n", *d);
    free(d);

    initial_value_int = 0;
    
    int* e = aggregate(arr_int, sizeof(arr_int), 5, &initial_value_int, &meanInt);

    printf("%d\n", *e);
    free(e);

    initial_value_double = 0;
    double* f = aggregate(arr_double, sizeof(arr_double), 5, &initial_value_double, &meanDouble);

    printf("%f\n", *f);
    free(f);

    return 0;
}