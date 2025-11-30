#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

long long counter = 0;
long long iterations = 1000000;
int thread_count = 4;

int mode = 0;

pthread_mutex_t counter_mutex;
pthread_spinlock_t counter_spin;

void *worker(void *arg){
    long long i;

    if (mode == 0){
        for (i = 0; i < iterations;i++){
            counter++;
        }
    } else if (mode ==1){

        for (i = 0; i <iterations; i++){
            pthread_mutex_lock(&counter_mutex);
            counter++;
            pthread_mutex_unlock(&counter_mutex);
        }
    } else {

        for (i =0; i < iterations; i++){
            pthread_spin_lock(&counter_spin);
            counter++;

            pthread_spin_unlock(&counter_spin);
        }
    }

    return NULL;
}

int main(int argc,char *argv[]){
    pthread_t threads[16];
    int i;

    if (argc>=2){
        if (strcmp(argv[1], "mutex") == 0){

            mode = 1;
        }
     else if (strcmp(argv[1], "spin")==0){
            mode = 2;
        } else  {
            mode = 0;
        }
    }



    if (argc>=3){
        thread_count = atoi(argv[2]);
        if (thread_count <= 0){

            thread_count = 4;
        }
    }

    if (argc >= 4)   {
        iterations = atoll(argv[3]);
        if (iterations <= 0)
	{
            iterations = 1000000;
       }
    }

    if (mode == 1)  {
        pthread_mutex_init(&counter_mutex, NULL);
    } 
    else if (mode == 2){
        pthread_spin_init(&counter_spin, PTHREAD_PROCESS_PRIVATE);
    }

    for (i=0; i < thread_count; i++){
        pthread_create(&threads[i], NULL, worker, NULL);
    }

    for (i = 0; i<thread_count; i++){
        pthread_join(threads[i], NULL);
    }

    if (mode == 1) {
        pthread_mutex_destroy(&counter_mutex);
    } else if (mode ==2){
        pthread_spin_destroy(&counter_spin);
    }

    printf("Mode: ");
    if (mode == 0)
    {
        printf("no sync\n");
    } else if (mode==1){
        printf("mutex\n");
    } else {
       printf("spinlock\n");
    }

    printf("Threads: %d\n", thread_count);
    printf("Iterations per thread: %lld\n", iterations);
    printf("Expected value: %lld\n", (long long)thread_count*iterations);
    printf("Actual value: %lld\n",counter);

    return 0;
}

