#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

int producers = 2;
int consumers = 2;
int items_per_producer =10;

int total_items = 0;
int produced_count = 0;
int consumed_count=0;

sem_t empty_slots;
sem_t full_slots;

pthread_mutex_t buffer_mutex;

void *producer(void *arg){
    int id=(int)(long)arg;

    while (1)   {
        int item;

        pthread_mutex_lock(&buffer_mutex);
        if (produced_count >= total_items) {

            pthread_mutex_unlock(&buffer_mutex);
            break;
        }
        item = produced_count;

        produced_count++;
        pthread_mutex_unlock(&buffer_mutex);

        sem_wait(&empty_slots);

        pthread_mutex_lock(&buffer_mutex);
        buffer[in_pos]=item;
        in_pos = (in_pos + 1)%BUFFER_SIZE;
        
        printf("Producer %d produced %d\n",id,item);
        pthread_mutex_unlock(&buffer_mutex);

        sem_post(&full_slots);
    }

    return NULL;
}

void *consumer(void *arg){
    int id = (int)(long)arg;

    while (1){
        int item;

        pthread_mutex_lock(&buffer_mutex);

        if (consumed_count >= total_items) {
        pthread_mutex_unlock(&buffer_mutex);

            break;
        }
        pthread_mutex_unlock(&buffer_mutex);

        sem_wait(&full_slots);

        pthread_mutex_lock(&buffer_mutex);
        item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;

        consumed_count++;

        printf("Consumer %d consumed %d\n", id, item);
        pthread_mutex_unlock(&buffer_mutex);

        sem_post(&empty_slots);
    }

    return NULL;
}

int main(int argc, char *argv[]){
    pthread_t prod_threads[16];
    pthread_t cons_threads[16];
    int i;

    if (argc >= 2){
       producers = atoi(argv[1]);
        if (producers <= 0){
            producers = 2;
        }
    }

    if (argc >=3){
        consumers = atoi(argv[2]);

        if (consumers <= 0){
             consumers = 2;
        }
    }

    if (argc >= 4){
        items_per_producer = atoi(argv[3]);
        if (items_per_producer <= 0){
             items_per_producer = 10;
        }
    }

    total_items = producers * items_per_producer;

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);

    pthread_mutex_init(&buffer_mutex,NULL);

    printf("Producers: %d, Consumers: %d, Items per producer: %d\n",producers, consumers,items_per_producer);
    printf("Total items: %d\n", total_items);

    for (i=0; i < producers; i++){
    pthread_create(&prod_threads[i], NULL, producer, (void *)(long)i);
    }

    for (i = 0; i < consumers; i++){
        
        pthread_create(&cons_threads[i], NULL, consumer,(void *)(long)i);
    }

    for (i = 0; i < producers;i++)   {
        pthread_join(prod_threads[i],NULL);
    }

    for (i = 0;i < consumers; i++){
           pthread_join(cons_threads[i], NULL);
    }

    printf("Produced: %d, Consumed: %d\n", produced_count, consumed_count);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    pthread_mutex_destroy(&buffer_mutex);

    return 0;
}

