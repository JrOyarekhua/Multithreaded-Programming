#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

// define constants 
const int NUM_ACCOUNTS = 15;
const int TRANSACTIONS_PER_TELLER = 5; 
const int NUM_THREADS = 5;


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
void safe_transfer(int from_id, int to_id,double amount);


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
        int rd_num = rand() % (15000 - 10000 + 1) + 10000;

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
    };

    // destroy all mutexts
    for(int i=0; i < NUM_ACCOUNTS; i++){
        pthread_mutex_destroy(&accounts[i].lock);
    };
    pthread_mutex_destroy(&print_lock);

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

        double rd_ammount = rand_r(&seed) %  2001 + 1;

        safe_transfer(rand_acc_one, rand_acc_two,rd_ammount);
      
    }
    return NULL; 
}

//void transfer
void safe_transfer(int from_id, int to_id,double amount){
    if(from_id == to_id){
        printf("can't perform a transfer between the same account\n");
        return;
    }
    int first = (from_id < to_id) ? from_id  : to_id;
    int second = (from_id < to_id) ? to_id : from_id;

    printf("thread %ld: attempring to transfer %.2f$ from %d to %d\n", (unsigned long)pthread_self(),amount,from_id,to_id);

    pthread_mutex_lock(&accounts[first].lock);
    printf("Thread %ld: Locked account %d\n", (unsigned long)pthread_self(), first);

    // Simulate processing delay - gives other thread time to create deadlock

    usleep(100); // Sleep for 100 microseconds
    printf("Thread %ld: Waiting for account %d\n", (unsigned long)pthread_self(), second); 
    pthread_mutex_lock(&accounts[second].lock);

    // If we get here, no deadlock occurred this time
    if(amount > accounts[from_id].balance){
        amount = accounts[from_id].balance; // perform a transfer using the entire account balance instead
        accounts[from_id].balance = 0; // reset balance to 0 
    }else{
        accounts[from_id].balance -= amount; 
    }
    accounts[to_id].balance += amount;
    

    printf("new account %d balance:%.2lf$ (initiator). New account %d balance: %.2lf$ (recipient).\n", from_id, accounts[from_id].balance, to_id, accounts[to_id].balance);
    pthread_mutex_unlock(&accounts[second].lock); 
    pthread_mutex_unlock(&accounts[first].lock);
    return;

}




