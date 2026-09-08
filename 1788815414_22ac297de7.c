#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 5

typedef struct {
    int* connections;
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        instance->count = 0;
    }
    return instance;
}

void connect(ConnectionPool* pool, int id) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("Connection pool is full\n");
    }
}

void disconnect(ConnectionPool* pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = getInstance();

    for (int i = 0; i < 10; i++) {
        connect(pool, rand() % 10);
        disconnect(pool, rand() % 10);
    }

    free(pool->connections);
    free(pool);

    return 0;
}