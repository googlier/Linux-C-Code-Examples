#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPoolGetInstance() {
    static ConnectionPool* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->count = 0;
    }
    return instance;
}

void ConnectionPoolAdd(ConnectionPool* pool, int connection) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connection;
        printf("Added connection: %d\n", connection);
    } else {
        printf("Connection pool full\n");
    }
}

void ConnectionPoolRemove(ConnectionPool* pool, int connection) {
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            printf("Removed connection: %d\n", connection);
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = ConnectionPoolGetInstance();

    for (int i = 0; i < 20; i++) {
        ConnectionPoolAdd(pool, rand() % 100);
    }

    for (int i = 0; i < 20; i++) {
        ConnectionPoolRemove(pool, rand() % 100);
    }

    return 0;
}