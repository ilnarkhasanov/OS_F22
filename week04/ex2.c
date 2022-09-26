#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>

int main(){
    srand(time(NULL));

    int u[120];
    int v[120];

    for (int index_of_u = 0; index_of_u < 120; index_of_u++){
        u[index_of_u] = rand() % 100;
    }
    for (int index_of_v = 0; index_of_v < 120; index_of_v++){
        v[index_of_v] = rand() % 100;
    }

    int n; fscanf(stdin, "%d", &n);
    
    for (int process_iteration = 0; process_iteration < n; process_iteration++){
        pid_t child = fork();

        if (child == 0){
            // printf("I am a child. PID: %d. Process iteration: %d\n", getpid(), process_iteration);
            // printf("Porniton of vectors: %d-%d\n", process_iteration * 120 / n, (process_iteration + 1) * 120 / n);

            int result = 0;
            for (int vector_index = process_iteration * 120 / n; vector_index < (process_iteration + 1) * 120 / n; vector_index++){
                result += v[vector_index] * u[vector_index];
            }
            
            FILE* writeFile = fopen("temp.txt", "a");
            if (writeFile != NULL){
                fprintf(writeFile, "%d\n", result);
                fclose(writeFile);
            }

            kill(getpid(), SIGTERM);
        }
        else{
            wait(NULL);
        }
    }

    int number;
    int result = 0;
    FILE* readFile = fopen("temp.txt", "r");
    if (readFile != NULL){
        while (fscanf(readFile, "%d", &number) == 1){
            result += number;
        }
    }

    printf("%d", result);
    
    return 0;
}