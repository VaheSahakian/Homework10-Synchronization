#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

int N = 5;

sem_t semA;
sem_t semB;
sem_t semC;

pthread_mutex_t print_mutex;

void *thread_A(void *arg){
    int i;

    for (i = 0; i < N; i++)  {

        sem_wait(&semA);

        pthread_mutex_lock(&print_mutex);
        printf("Thread A: A %d\n", i);
        pthread_mutex_unlock(&print_mutex);

        sem_post(&semB);
    }

    return NULL;
}

void *thread_B(void *arg){
    int i;

    for (i = 0;i < N;i++) {

        sem_wait(&semB);

        pthread_mutex_lock(&print_mutex);
        printf("Thread B: B %d\n", i);
        pthread_mutex_unlock(&print_mutex);

        sem_post(&semC);
    }

    return NULL;
}

void *thread_C(void *arg)   {
      int i;

    for (i=0; i<N; i++)
    {
        sem_wait(&semC);

        pthread_mutex_lock(&print_mutex);
        printf("Thread C: C %d\n", i);
        pthread_mutex_unlock(&print_mutex);

        sem_post(&semA);
    }

    return NULL;
}

int main(int argc, char *argv[]){
    pthread_t tA, tB, tC;

    if (argc >= 2){

      N = atoi(argv[1]);

        if (N <= 0){
            N = 5;
                }
    }

    sem_init(&semA, 0, 1);   // A runs first
    sem_init(&semB, 0, 0);
    sem_init(&semC,0, 0);

    pthread_mutex_init(&print_mutex, NULL);

    pthread_create(&tA, NULL,thread_A, NULL);
    pthread_create(&tB, NULL, thread_B, NULL);
    pthread_create(&tC, NULL, thread_C,NULL);

    pthread_join(tA,NULL);
    pthread_join(tB,NULL);
    pthread_join(tC,NULL);

    sem_destroy(&semA);
    sem_destroy(&semB);
    sem_destroy(&semC);

    pthread_mutex_destroy(&print_mutex);

    return 0;
}

