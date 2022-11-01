#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>

/*
Disclaimer:
10 MBs were not enough for my computer to see something intersting. That's why I've decided to allocate 1 GB each time.

Finding:
According to the getrusage function, when I start my program firstly it occupies 1, 2, 3, ... GBs of memory, but when it reaches the end of the memory, program stops since it is killed (not enough memory).
*/

long get_mem_usage(){
    struct rusage myusage;

    getrusage(RUSAGE_SELF, &myusage);
    return myusage.ru_maxrss;
}

int main(){
    int* mem[10];
    for (int second = 0; second < 10; second++){
        mem[second] = malloc(1024 * 1024 * 256 * sizeof(int));

        memset(mem[second], 0, 1024 * 1024 * 256 * sizeof(int));

        printf("%ld\n", get_mem_usage());

        sleep(1);
    }

    for (int second = 0; second < 10; second++){
        free(mem[second]);
    }
}