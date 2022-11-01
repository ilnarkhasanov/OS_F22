#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Disclaimer:
10 MBs were not enough for my computer to see something intersting. That's why I've decided to allocate 1 GB each time.

Finding:
According to the top, when I start my program firstly it occupies more and more memory percentage, but when it reaches the end, program disappears from the top since it is killed (not enough memory).
*/

int main(){
    int* mem[10];
    for (int second = 0; second < 10; second++){
        mem[second] = malloc(1024 * 1024 * 256 * sizeof(int));

        memset(mem[second], 0, 1024 * 1024 * 256 * sizeof(int));

        sleep(1);
    }

    for (int second = 0; second < 10; second++){
        free(mem[second]);
    }
}