#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

// define constants 
const int NUM_ACCOUNTS = 5;
const int TRANSACTIONS_PER_TELLER = 2; 
const int NUM_THREADS = 3;


// Shared data structure accounts 
typedef struct { 
    int account_id;
    double balance;
    int transaction_count; 
} Account;

// Global accounts array (shared resource)
Account accounts[NUM_ACCOUNTS];
void* teller_thread(void* arg);
void deposit(Account* account, double ammount);
void withdraw(Account* account, double ammount);


int main()
{
    // global threads array
    pthread_t TELLER_THREADS[NUM_THREADS];
    // array to store thread ids
    int TELLER_IDS[NUM_THREADS];

    // create accounts with a random balance
    for(int i=0; i < NUM_ACCOUNTS; i++){
        // generate a random number between 1,000 and 5,000
        int rd_num = rand() % (50000 - 10000 + 1) + 10000;

        // create an account and store in array
        Account account = {i,(double) rd_num,0};
        printf("account created with id: %d, balance: %.2lf\n", account.account_id, account.balance);

        accounts[i] = account;
    }

    // create the threads based on the number specified
    for(int i=0; i < NUM_THREADS; i++){
        pthread_t teller;
        TELLER_IDS[i] = i;
        printf("%d ",TELLER_IDS[i]);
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

    // Perform multiple transactions
    for (int i = 0; i < TRANSACTIONS_PER_TELLER; i++) { 
        int arr_size = sizeof(accounts) / sizeof(accounts[0]);
        // Select random account in between 1 and n 
        int rd_account_idx = rand() % arr_size;


        int rd_operation_num = rand() % 2 + 1;
        double rd_ammount = rand() %  4001 + 1;

        
        printf("selected random account %d\n", rd_account_idx);
         
        // Perform deposit or withdrawal
        rd_operation_num == 1 ? deposit(&accounts[rd_account_idx], rd_ammount ) : withdraw(&accounts[rd_account_idx], rd_ammount);

        // THIS WILL HAVE RACE CONDITIONS!
    printf("Teller %d: Transaction: %d\n", teller_id , i); 
    }
    return NULL; 
}

// transaction functions: Take in ammount and return the remaining balance
void deposit(Account* account, double ammount){
    printf("depositing %.2lf$ into account %d...\n", (*account).balance, (*account).account_id );
    (*account).balance += ammount;
    return;
}

// function to withdraw. s
void withdraw(Account* account, double amount){
    if((*account).balance > 0){
        // check if the ammount will put it in the negative 
        if(amount < (*account).balance){
            printf("withdrawing %.2lf$ from account %d\n", (*account).balance, (*account).account_id);
            (*account).balance -= amount;
        }else{
            (*account).balance = 0;
            printf("random ammount was greater than the balance, reset to zero\n");
        }
    }
    else{
        return;
    }

    return;
}
  
