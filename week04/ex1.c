#include <stdio.h>
#include <unistd.h>
#include <time.h>

int main(){
    pid_t child1 = fork();
    pid_t pid = getpid();

    if (child1 == 0){
        printf("I am a child 1. My PID: %d. My parent's PID: %d. I have consumed: %ld.\n", pid, getppid(), clock());
    }
    else{
        // We are in parent

        pid_t child2 = fork();
        pid = getpid();

        if (child2 == 0){
            printf("I am a child 2. My PID: %d. My parent's PID: %d. I have consumed: %ld.\n", pid, getppid(), clock());
        }
        else{
            printf("I am a parent. My PID: %d. My parent's PID: %d. I have consumed: %ld.\n", pid, getppid(), clock());
        }
    }
}