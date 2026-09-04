#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance->connections[i] = -1;
        }
    }
    return instance;
}

void allocateConnection(int id) {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
        printf("Connection %d allocated\n", id);
    } else {
        printf("No more connections available\n");
    }
}

void releaseConnection(int id) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = -1;
            printf("Connection %d released\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;

    allocateConnection(id);
    allocateConnection(id);
    releaseConnection(id);
    allocateConnection(id);

    return 0;
}