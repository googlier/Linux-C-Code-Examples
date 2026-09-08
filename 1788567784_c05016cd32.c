#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int next_id;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = {{0}, 0, 0};
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    int id = pool->next_id++;
    pool->connections[pool->count++] = id;
    return id;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int id = getConnection();
        if (id == -1) {
            printf("No more connections available\n");
            break;
        }
        printf("Connection %d acquired\n", id);
    }

    for (int i = 0; i < 5; i++) {
        int id = rand() % 5;
        releaseConnection(id);
        printf("Connection %d released\n", id);
    }

    return 0;
}