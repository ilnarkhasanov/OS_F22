#include <stdio.h>
#include <unistd.h>
#include <time.h>

double render_time(clock_t ticks){
    return (double) (clock() - ticks) / CLOCKS_PER_SEC * 1000;
}

int main(){
    clock_t now = clock();
    pid_t child1 = fork();
    pid_t pid = getpid();

    if (child1 == 0){
        now = clock();
        printf("I am a child 1. My PID: %d. My parent's PID: %d. I have consumed: %f.\n", pid, getppid(), render_time(now));
    }
    else{
        // We are in parent
        wait(NULL);

        pid_t child2 = fork();
        pid = getpid();

        if (child2 == 0){
            now = clock();
            printf("I am a child 2. My PID: %d. My parent's PID: %d. I have consumed: %f.\n", pid, getppid(), render_time(now));
        }
        else{
            wait(NULL);
            printf("I am a parent. My PID: %d. My parent's PID: %d. I have consumed: %f.\n", pid, getppid(), render_time(now));
        }
    }
}