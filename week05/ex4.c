#include <pthread.h>
#include <stdio.h>

pthread_mutex_t mutex;

int k = 0;
int c = 0;

int is_prime(int n)
{
    if (n <= 1)
        return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0)
            return 0;
    return 1;
}

void* prime_checker(void* n){
    while (1){
        pthread_mutex_lock(&mutex);
        printf("c = %d, k = %d\n", c, k);

        if (k >= *(int*)n){
            pthread_mutex_unlock(&mutex);
            pthread_exit(NULL);
            break;
        }

        if (is_prime(k) && k > 1){
            c++;
        }

        k++;
        pthread_mutex_unlock(&mutex);
    }
}

int main(int argc, char *argv[]){
    pthread_mutex_init(&mutex, NULL);

    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    pthread_t threads[m];
    for (int i = 0; i < m; i++){
        pthread_create(&threads[i], NULL, prime_checker, &n);
    }
    for (int i = 0; i < m; i++){
        pthread_join(threads[i], NULL);
    }

    pthread_attr_destroy(&mutex);

    printf("%d", c);
}

// pthread_mutex_t mutex;
// int mails = 0;
// int k;

// void* routine(void* arg) {
//     for (int i = 0; i < 1000000; i++){
//         pthread_mutex_lock(&mutex);
//         mails++;
//         pthread_mutex_unlock(&mutex);
//     }
// }

// int main(){
//     pthread_mutex_init(&mutex, NULL);

//     pthread_t threads[2];

//     for (int i = 0; i < 2; i++){
//         pthread_create(&threads[i], NULL, routine, NULL);
//     }

//     for (int i = 0; i < 2; i++){
//         pthread_join(threads[i], NULL);
//     }

//     printf("%d", mails);

//     pthread_attr_destroy(&mutex);
// }