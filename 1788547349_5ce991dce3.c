#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_count;
    int* connections;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (!pool.connection_count) {
        pool.connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        pool.connection_count = 0;
    }
    return &pool;
}

void connect(ConnectionPool* pool, int id) {
    if (pool->connection_count < MAX_CONNECTIONS) {
        pool->connections[pool->connection_count++] = id;
        printf("Connected %d\n", id);
    } else {
        printf("Connection pool is full\n");
    }
}

void disconnect(ConnectionPool* pool, int id) {
    for (int i = 0; i < pool->connection_count; i++) {
        if (pool->connections[i] == id) {
            for (int j = i; j < pool->connection_count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->connection_count--;
            printf("Disconnected %d\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = getConnectionPool();

    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        connect(pool, ids[i]);
        if (rand() % 2 == 0) {
            disconnect(pool, ids[i]);
        }
    }

    free(pool->connections);

    return 0;
}