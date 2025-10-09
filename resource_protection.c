#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

// define constants 
const int NUM_ACCOUNTS = 10;
const int TRANSACTIONS_PER_TELLER = 5; 
const int NUM_THREADS = 20;


// Shared data structure accounts 
typedef struct { 
    int account_id;
    double balance;
    int transaction_count; 
    pthread_mutex_t lock; // mutex for account 
} Account;

// return for operation functions 
typedef struct {
    double old_balance;
    double new_balance;
    double amount_deposited;

}Op_return;

// Global accounts array (shared resource)
Account accounts[NUM_ACCOUNTS];
void* teller_thread(void* arg);
Op_return deposit(Account* account, double ammount);
Op_return withdraw(Account* account, double ammount);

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
        
        pthread_mutex_lock(&print_lock);
        printf("account created with id: %d, balance: %.2lf\n", account.account_id, account.balance);
        pthread_mutex_unlock(&print_lock);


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
        int rd_account_idx = rand_r(&seed) % arr_size;


        int rd_operation_num = rand_r(&seed) % 2 + 1;
        double rd_amount = rand_r(&seed) %  40001 + 1;

        double old_amount;
        double new_amount;

        pthread_mutex_lock(&print_lock);
        printf("Teller %d performing a %s of %.2f to account %d\n", teller_id , rd_operation_num == 1 ? "deposit" : "withdrawal",rd_amount, rd_account_idx);
        // write transaction logic in here. function should return all neccesary info to print to stdout
        Op_return transaction_return;
        if(rd_operation_num == 1){
            // deposit 
            transaction_return = deposit(&accounts[rd_account_idx], rd_amount);
            printf("Old Amount: %.2lf$, New Amount: %.2lf$, Amount deposited: %.2lf$, Transaction Count: %d\n",
                   transaction_return.old_balance,
                   transaction_return.new_balance,
                   transaction_return.amount_deposited,
                   accounts[rd_account_idx].transaction_count);
        }else{
            // withdrawal 
            transaction_return = withdraw(&accounts[rd_account_idx], rd_amount);
            if(transaction_return.new_balance == transaction_return.old_balance){
                printf("Unable to withdraw due to insufficient funds (Transaction Count: %d)\n",
                       accounts[rd_account_idx].transaction_count);
            }
            else{
                printf("Old Amount: %.2lf$, New Amount: %.2lf$, Amount withdrew: %.2lf$, Transaction Count: %d\n",
                       transaction_return.old_balance,
                       transaction_return.new_balance,
                       transaction_return.amount_deposited,
                       accounts[rd_account_idx].transaction_count);
            }
        }
        
        pthread_mutex_unlock(&print_lock);
    }
    return NULL; 
}

// transaction functions: Take in amount and return the remaining balance
Op_return deposit(Account* account, double amount){
    int account_id = (*account).account_id; 

    // lock the account in the global accounts arr
    pthread_mutex_lock(&accounts[account_id].lock);
    
    double old_balance = account -> balance;
    (*account).balance += amount;
    account->transaction_count++; // increment transaction count
    double new_balance = account -> balance;
    Op_return return_struct = {old_balance, new_balance, amount};
    pthread_mutex_unlock(&accounts[account_id].lock);
    return return_struct;
}

// function to withdraw
Op_return withdraw(Account* account, double amount){
    int account_id = (*account).account_id;

    // lock the account in the global accounts arr
    pthread_mutex_lock(&accounts[account_id].lock);
    double old_amount = account -> balance;
    double new_amount = account -> balance;
    if(account -> balance > 0){
        // account balance is greater than 0
        if(amount < account -> balance){

            account -> balance -= amount;
            new_amount = account -> balance; 
        }else{
            // the amount we are trying to withdraw is greater than the balance
            account -> balance = 0;
            new_amount = account -> balance;   // update new amount  
        }
        account->transaction_count++; // increment transaction count only when valid transaction
    }
    else{
       // account balance is 0 or less 
       new_amount = account -> balance; // update new amount 
    }

    Op_return withdraw_return = {old_amount,new_amount,amount};
    pthread_mutex_unlock(&accounts[account_id].lock);
    return withdraw_return;
}
