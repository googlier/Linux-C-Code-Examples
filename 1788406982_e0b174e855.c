#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->count = 0;
    }
    return instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = rand() % 100;
        return pool->connections[pool->count - 1];
    }
    return -1;
}

void releaseConnection(int conn) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

// Problem: Implement a function to simulate a simple banking system using the Singleton Design Pattern.
// The function should allow customers to deposit and withdraw money from their accounts.
// The system should ensure that only one instance of the bank account exists.

// C code to simulate a simple banking system using the Singleton Design Pattern
int main() {
    srand(time(NULL));
    int choice, amount, conn;

    while (1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 3) {
            break;
        }

        printf("Enter amount: ");
        scanf("%d", &amount);

        if (choice == 1) {
            conn = getConnection();
            if (conn == -1) {
                printf("No available connections\n");
                continue;
            }
            printf("Depositing %d into account %d\n", amount, conn);
            releaseConnection(conn);
        } else if (choice == 2) {
            conn = getConnection();
            if (conn == -1) {
                printf("No available connections\n");
                continue;
            }
            printf("Withdrawing %d from account %d\n", amount, conn);
            releaseConnection(conn);
        }
    }

    return 0;
}