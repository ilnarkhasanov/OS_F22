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

int is_prime(int* n)
{
  if (*n <= 1)
    return 0;
  for (int d = 2; d * d <= *n; d++)
    if (*n % d == 0)
      return 0;
  return 1;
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

        if (i_p->b > n){
            i_p->b = n;
        }
        
        pthread_create(&threads[i], NULL, routine, i_p);
    }

    for (int i = 0; i < m; i++){
        pthread_join(threads[i], &result);
        
        total += *(int*)result;

        free(result);
    }
}