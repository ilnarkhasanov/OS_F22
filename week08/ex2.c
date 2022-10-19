#include <stdio.h>
#include <stdlib.h>

int main(){
    int N;
    printf("Enter the N: ");
    scanf("%d", &N);

    int* arr = calloc(0, sizeof(int) * N);

    for (int i = 1; i < N; i++){
        *(arr+i) = *(arr+(i-1)) + 1;
    }

    printf("Array: ");
    for (int i = 0; i < N; i++){
        printf("%d ", *(arr+i));
    }

    free(arr);
}