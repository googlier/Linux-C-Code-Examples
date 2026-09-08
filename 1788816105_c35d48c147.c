#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 5

typedef struct {
    int count;
    int connections[MAX_CONNECTIONS];
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool instance = {0, {0}};
    return &instance;
}

int allocateConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
        return 1;
    }
    return -1;
}

int deallocateConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            return 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;
    printf("Allocating connection with ID %d\n", id);
    if (allocateConnection(id) == 1) {
        printf("Connection allocated successfully\n");
    } else {
        printf("Failed to allocate connection\n");
    }

    printf("Deallocating connection with ID %d\n", id);
    if (deallocateConnection(id) == 1) {
        printf("Connection deallocated successfully\n");
    } else {
        printf("Failed to deallocate connection\n");
    }

    return 0;
}