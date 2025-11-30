#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>

long long balance=0;

int use_mutex = 1;
int long_cs = 0;

int deposit_threads = 4;
int withdraw_threads = 4;
long long ops_per_thread = 10000;

pthread_mutex_t balance_mutex;
pthread_spinlock_t balance_spin;

void lock_balance(){
    if (use_mutex)
    {
    pthread_mutex_lock(&balance_mutex);
    } else {
        pthread_spin_lock(&balance_spin);
    }
}

void unlock_balance(){
    if (use_mutex){
        
        pthread_mutex_unlock(&balance_mutex);
    } 
    else {
        pthread_spin_unlock(&balance_spin);
    }
}

void *deposit_func(void *arg){
    long long i;

    for (i=0; i<ops_per_thread; i++){
        lock_balance();
        balance++;
        if (long_cs)    {
             usleep(100);
        }
         unlock_balance();
    }

    return NULL;
}

void *withdraw_func(void *arg){
    long long i;

    for (i = 0; i < ops_per_thread; i++){
        lock_balance();

        balance--;

        if (long_cs)  
         {
            usleep(100);
        }
        unlock_balance();
    }

    return NULL;
}

int main(int argc, char *argv[]){
    pthread_t dep[32];
    pthread_t wit[32];
    int i;
    struct timeval start, end;
    long long elapsed_ms;

    if (argc >=2){
        if (strcmp(argv[1], "spin") == 0){
            use_mutex = 0;
        } else {
            use_mutex=1;
        }
    }

    if (argc >= 3){
        if (strcmp(argv[2], "long")==0){
            long_cs=1;
        } else {
            long_cs=0;
        }
    }

    if (argc >= 4){
        deposit_threads = atoi(argv[3]);

        if (deposit_threads <= 0){
  
            deposit_threads = 4;
        }
    }

    if (argc >=5){
        withdraw_threads=atoi(argv[4]);
        if (withdraw_threads <= 0){
            withdraw_threads = 4;
        }
    }

    if (argc >= 6){
        ops_per_thread = atoll(argv[5]);
        if (ops_per_thread <= 0){
            ops_per_thread = 10000;
        }
    }

    if (use_mutex){
        pthread_mutex_init(&balance_mutex, NULL);
    } else {
      
        pthread_spin_init(&balance_spin, PTHREAD_PROCESS_PRIVATE);
    }

    gettimeofday(&start, NULL);

    for (i = 0; i<deposit_threads; i++){
          pthread_create(&dep[i], NULL, deposit_func, NULL);
    }

    for (i = 0; i < withdraw_threads; i++)  {
         pthread_create(&wit[i], NULL, withdraw_func, NULL);
    }

    for (i = 0; i < deposit_threads; i++){
     pthread_join(dep[i], NULL);

    }
    for (i = 0; i < withdraw_threads; i++){
        pthread_join(wit[i], NULL);

    }

    gettimeofday(&end,NULL);

    if (use_mutex){
    pthread_mutex_destroy(&balance_mutex);
    } else {
        pthread_spin_destroy(&balance_spin);
    }

    elapsed_ms = (end.tv_sec - start.tv_sec)*1000LL+(end.tv_usec - start.tv_usec) / 1000;

    printf("Mode: %s\n", use_mutex ? "mutex" : "spinlock");
    printf("Critical section: %s\n", long_cs ? "long" : "short");
    printf("Deposit threads: %d, Withdraw threads: %d\n",deposit_threads, withdraw_threads);
    printf("Operations per thread: %lld\n", ops_per_thread);
    printf("Final balance: %lld\n",balance);
    printf("Elapsed time: %lld ms\n", elapsed_ms);

    return 0;
}

