#include <stdio.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    int n;
    for (int i = 0; i < argc; ++i)
    {
        sscanf(argv[i], "%d", &n);
    }

    for (int forking_iteration = 0; forking_iteration < n; forking_iteration++){
        pid_t pid = fork();
        sleep(5);

        if (pid == 0){
            // We are in child

            break;
        }
    }
}