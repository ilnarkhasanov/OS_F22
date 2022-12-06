#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

int main() {
    int state = 0;
    // 0 = reading the E, 1 = reading the A, 2 = reading the C, 3 = reading the R

    FILE *fp = fopen("input.txt", "r");
    char line[100];

    int N;
    int C[100][100];
    int R[100][100];
    int lines_added_C = 0;
    int lines_added_R = 0;
    int E[100];
    int A[100];

    while (fgets(line, 100, fp) != NULL) {
        if (line[0] == '\n') {
            state++;
        }
        else{
            if (state == 0) {
                // reading E
                char *token = strtok(line, " ");
                int i = 0;
                while (token != NULL) {
                    E[i] = atoi(token);
                    token = strtok(NULL, " ");
                    i++;
                }

                // N equals the number of elements in E
                N = i;
            }
            else if (state == 1) {
                // reading A
                char *token = strtok(line, " ");
                int i = 0;
                while (token != NULL) {
                    A[i] = atoi(token);
                    token = strtok(token, " ");
                    i++;
                }
            }
            else if (state == 2) {
                // reading C

                // append the line to C
                char *token = strtok(line, " ");
                int i = 0;
                while (token != NULL) {
                    C[lines_added_C][i] = atoi(token);
                    token = strtok(NULL, " ");
                    i++;
                }
                lines_added_C++;
            }
            else if (state == 3) {
                // reading R

                // append the line to R
                char *token = strtok(line, " ");
                int i = 0;
                while (token != NULL) {
                    R[lines_added_R][i] = atoi(token);
                    token = strtok(NULL, " ");
                    i++;
                }
                lines_added_R++;
            }
        }
    }
    fclose(fp);

    int result[N];
    for (int i = 0; i < N; i++) {
        result[i] = 0;
    }

    int size = sizeof(C) / sizeof(C[0]);
    for (int i = 0; i < size; i++){
        for (int j = 0; j < N; j++){
            result[j] += C[i][j];
        }
    }
    for (int i = 0; i < N; i++) {
        result[i] += A[i];
    }

    // if result is equal to E, then the system is consistent
    int consistent = 1;
    for (int i = 0; i < N; i++) {
        if (result[i] != E[i]) {
            consistent = 0;
            break;
        }
    }
    if (consistent) {
        printf("OK\n");
    }
    else {
        printf("Error.\n");
    }

    int to_return_to[100];
    int to_return_to_index = 0;

    // Algorithm
    for (int i = 0; i < 100; i++){
        for (int j = 0; j < N; j++){
            if (C[i][j] + A[j] < R[i][j]){
                to_return_to[to_return_to_index] = i;
                to_return_to_index++;
                break;
            }
            else{
                A[j] += C[i][j];
            }
        }
    }

    while (true){
        bool changes = false;

        for (int i = 0; i < to_return_to_index; i++){
            for (int j = 0; j < N; j++){
                if (C[to_return_to[i]][j] == -1){
                    continue;
                }

                if (C[to_return_to[i]][j] + A[j] < R[to_return_to[i]][j]){
                    break;
                }
                else{
                    A[j] += C[to_return_to[i]][j];

                    for (int k = 0; k < N; k++){
                        C[to_return_to[i]][k] = -1;
                    }

                    changes = true;
                }
            }
        }
        if (!changes){
            break;
        }
    }

    for (int i = 0; i < to_return_to_index; i++){
        for (int j = 0; j < N; j++){
            if (C[i][j] + A[j] - R[to_return_to[i]][j] < 0){
                printf("Deadlock detected at %d.\n", to_return_to[i]);
            }
            else{
                A[j] += C[i][j];
            }
        }
    }

    return 0;
}