#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

struct Thread{
    pthread_t id;
    int i;
    char message[256];
};

void* routine(struct Thread* thread_p){
    printf("%s\n", thread_p->message);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]){
    int n = atoi(argv[1]);

    struct Thread threads[n];

    for (int i = 0; i < n; i++){
        threads[i].i = i;
        sprintf(threads[i].message, "Hello from thread %d", threads[i].i);

        pthread_create(&threads[i].id, NULL, &routine, &threads[i]);
        printf("Thread %d is created\n", threads[i].i);

        pthread_join(threads[i].id, NULL);
        printf("Thread %d exits\n\n", threads[i].i);
    }

    // pthread_t t1, t2;
    // pthread_create(&t1, NULL, &routine, NULL);
    // pthread_create(&t2, NULL, &routine, NULL);

    // pthread_join(t1, NULL);
    // pthread_join(t2, NULL);
}