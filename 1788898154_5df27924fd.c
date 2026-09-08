#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int in_use;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int next_id;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (pool.next_id == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i].id = i;
            pool.connections[i].in_use = 0;
        }
    }
    return &pool;
}

Connection* getConnection() {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!pool->connections[i].in_use) {
            pool->connections[i].in_use = 1;
            return &pool->connections[i];
        }
    }
    return NULL;
}

void releaseConnection(Connection* conn) {
    ConnectionPool* pool = getConnectionPool();
    conn->in_use = 0;
}

// Problem: Generate a random number between 1 and 100 and check if it's prime

int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100 + 1;
    printf("Random number: %d\n", num);
    if (isPrime(num)) {
        printf("%d is a prime number\n", num);
    } else {
        printf("%d is not a prime number\n", num);
    }
    return 0;
}