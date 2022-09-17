#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int foo(const int age){
    return 2022 - age;
}

int main(){
    const int x = 10;
    const int* q = &x;

    const int* const p = malloc(5 * sizeof(int));

    int* tmp;

    for (int i = 0; i < 5; i++){
        tmp = p + i;
        *tmp = x;

        printf("%d\n", *(p+i));
    }

    int age;

    for (int i = 0; i < 5; i++){
        fscanf(stdin, "%d", &age);

        tmp = p + i;
        *tmp = age;
    }

    for (int i = 0; i < 5; i++){
        tmp = p + i;
        *tmp = foo(*tmp);

        printf("%d\n", *tmp);
    }

    free(p);

    return 0;
}