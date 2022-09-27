#include <stdio.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    int n;
    sscanf(argv[1], "%d", &n);

    for (int forking_iteration = 0; forking_iteration < n; forking_iteration++){
        pid_t pid = fork();
        sleep(5);
    }
}