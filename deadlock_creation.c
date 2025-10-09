#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

// define constants 
const int NUM_ACCOUNTS = 3;
const int TRANSACTIONS_PER_TELLER = 1; 
const int NUM_THREADS = 3;


// Shared data structure accounts 
typedef struct { 
    int account_id;
    double balance;
    int transaction_count; 
    pthread_mutex_t lock; // mutex for account 
} Account;


// Global accounts array (shared resource)
Account accounts[NUM_ACCOUNTS];
void* teller_thread(void* arg);
void transfer(int from_id, int to_id,double amount);


// mutex for printing 
pthread_mutex_t print_lock;

int main() 
{
    // create mutex 
    pthread_mutex_init(&print_lock,NULL);

    // global threads array
    pthread_t TELLER_THREADS[NUM_THREADS];
    // array to store thread ids
    int TELLER_IDS[NUM_THREADS];

    // create accounts with a random balance
    for(int i=0; i < NUM_ACCOUNTS; i++){

        // generate a random number between 1,000 and 5,000
        int rd_num = rand() % (5000 - 1000 + 1) + 1000;

        // create an account and store in array
        Account account = {i,(double) rd_num,0};
        
        // pthread_mutex_lock(&print_lock);
        printf("account created with id: %d, balance: %.2lf\n", account.account_id, account.balance);
        // pthread_mutex_unlock(&print_lock);


        accounts[i] = account;

        // create the mutex 
        pthread_mutex_init(&accounts[i].lock,NULL);
    }

    // create the threads based on the number specified
    for(int i=0; i < NUM_THREADS; i++){
        pthread_t teller;
        TELLER_IDS[i] = i;
        pthread_create(&teller, NULL, teller_thread,&TELLER_IDS[i]);
        TELLER_THREADS[i] = teller;
    }
    // wait for all threads for finish
    for(int i=0; i < NUM_THREADS; i++){
        pthread_join(TELLER_THREADS[i],NULL);
    }
    return 0;

}

// Thread function
void* teller_thread(void* arg) {

    int teller_id = *(int*)arg; // Cast void* to int* and dereference

    unsigned int seed = time(NULL) + ((uintptr_t)pthread_self());


    // Perform multiple transactions
    for (int i = 0; i < TRANSACTIONS_PER_TELLER; i++) { 
        int arr_size = sizeof(accounts) / sizeof(accounts[0]);
        // Select random account in between 1 and n 

        int rand_acc_one = rand_r(&seed) % arr_size;
        int rand_acc_two = rand_r(&seed) % arr_size;

        double rd_ammount = rand_r(&seed) %  40001 + 1;

        transfer(rand_acc_one, rand_acc_two,rd_ammount);
      
    }
    return NULL; 
}

//void transfer
void transfer(int from_id, int to_id,double amount){
    printf("thread %ld: attempring to transfer %.2lf$ from %d to %d\n", (unsigned long)pthread_self(),amount,from_id,to_id);

    pthread_mutex_lock(&accounts[from_id].lock);
    printf("Thread %ld: Locked account %d\n", (unsigned long)pthread_self(), from_id);

    // Simulate processing delay - gives other thread time to create deadlock

    sleep(100); // Sleep for 100 microseconds
    printf("Thread %ld: Waiting for account %d\n", (unsigned long)pthread_self(), to_id); 
    pthread_mutex_lock(&accounts[to_id].lock);

    // If we get here, no deadlock occurred this time
    accounts[from_id].balance -= amount; accounts[to_id].balance += amount;
    pthread_mutex_unlock(&accounts[to_id].lock); pthread_mutex_unlock(&accounts[from_id].lock);
    return;

}




