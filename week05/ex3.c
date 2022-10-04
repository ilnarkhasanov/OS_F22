#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

struct Interval{
    int a;
    int b;
};

bool is_prime(int* n){
    for (int i = 2; i < *n; i++){
        if (*n % i == 0){
            return false;
        }
    }
    return true;
}

void* routine(void* interval){
    int* primes = (int*)malloc(sizeof(int));
    *primes = 0;

    for (int number = ((struct Interval*)interval)->a; 
         number <= ((struct Interval*)interval)->b; 
         number++){
        if (is_prime(&number)){
            if (number == 0 || number == 1){
                continue;
            }

            (*primes)++;
        }
    }

    free(interval);

    pthread_exit((void*)primes);
}

int main(int argc, char *argv[]){
    clock_t begin = clock();

    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    pthread_t threads[m];

    int total = 0;
    void* result;

    for (int i = 0; i < m; i++){
        struct Interval* i_p = malloc(sizeof(struct Interval));
        i_p->a = i * (n / m) + 1;
        i_p->b = (i + 1) * (n / m);

        if (i_p->b < n && i == m - 1){
            i_p->b = n;
        }

        // printf("%d %d\n", i_p->a, i_p->b);

        if (i_p->b > n){
            i_p->b = n;
        }
        
        pthread_create(&threads[i], NULL, routine, i_p);
        pthread_join(threads[i], &result);

        total += *(int*)result;

        free(result);
    }
    
    clock_t end = clock();
    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;

    printf("n = %d, m = %d\nTime: %f\n\n", n, m, time_spent);
}