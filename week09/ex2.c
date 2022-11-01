#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){
    int* mem[10];
    for (int second = 0; second < 10; second++){
        mem[second] = malloc(134217728 * sizeof(int));

        memset(second, 0, 134217728 * sizeof(int));

        sleep(1);
    }

    for (int second = 0; second < 10; second++){
        free(mem[second]);
    }
}