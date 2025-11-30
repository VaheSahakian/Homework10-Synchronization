#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

int N = 10;
int K = 3;

sem_t printers;
pthread_mutex_t count_mutex;

int in_print = 0;
int max_in_print = 0;

void *print_job(void *arg){
    int id = (int)(long)arg;

    sem_wait(&printers);

  pthread_mutex_lock(&count_mutex);
    in_print++;
    if (in_print > max_in_print) {

     max_in_print=in_print;
    }
    printf("Thread %d is printing... (currently %d in printing)\n",id,in_print);
    pthread_mutex_unlock(&count_mutex);

    usleep(200000);

    pthread_mutex_lock(&count_mutex);
    in_print--;

   pthread_mutex_unlock(&count_mutex);

    sem_post(&printers);

    return NULL;
}

int main(int argc, char *argv[]){

    pthread_t threads[64];

        int i;

    if (argc >= 2)   {
        N = atoi(argv[1]);
        if (N <= 0)
        {
            N = 10;
        }
    }

    if (argc >=3){
        K = atoi(argv[2]);

        if (K <= 0) {
          K =3;
        }
    }

    printf("Jobs (threads): %d, Printers: %d\n", N, K);

    sem_init(&printers,0,K);
    pthread_mutex_init(&count_mutex, NULL);

    for (i=0;i<N;i++){
        pthread_create(&threads[i],NULL,print_job,(void *)(long)i);
    }

    for (i =0; i < N; i++) {

        pthread_join(threads[i], NULL);
    }

    printf("Maximum threads in printing section at once: %d\n",max_in_print);

    sem_destroy(&printers);
    pthread_mutex_destroy(&count_mutex);
    
    return 0;
}

