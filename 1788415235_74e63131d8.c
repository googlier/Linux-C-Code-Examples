#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = { {0}, 0 };
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

// Problem: Implement a simple bank account system using the Singleton pattern
// The system should allow multiple threads to access the account balance
// and perform deposits and withdrawals safely.

typedef struct {
    int balance;
} BankAccount;

BankAccount* getBankAccount() {
    static BankAccount account = { 0 };
    return &account;
}

void deposit(int amount) {
    BankAccount* account = getBankAccount();
    account->balance += amount;
}

void withdraw(int amount) {
    BankAccount* account = getBankAccount();
    if (account->balance >= amount) {
        account->balance -= amount;
    }
}

int getBalance() {
    BankAccount* account = getBankAccount();
    return account->balance;
}

int main() {
    srand(time(NULL));

    // Test the bank account system
    int balance = getBalance();
    printf("Initial balance: %d\n", balance);

    deposit(100);
    printf("After deposit: %d\n", getBalance());

    withdraw(50);
    printf("After withdrawal: %d\n", getBalance());

    return 0;
}