#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Disclaimer:
10 MBs were not enough for my computer to see something intersting. That's why I've decided to allocate 1 GB each time.

Finding:
When I start my program firstly it fills the RAM + swap, but when it reaches the end, program stops since there is no any place for allocating one more GB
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