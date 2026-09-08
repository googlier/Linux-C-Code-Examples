#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int next_id;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool pool;
    if (pool.count == 0) {
        pool.count = 0;
        pool.next_id = 1;
    }
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    return pool->connections[pool->count++] = pool->next_id++;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int connections[10];
    for (int i = 0; i < 10; i++) {
        connections[i] = getConnection();
        if (connections[i] == -1) {
            printf("No more connections available\n");
            break;
        }
        printf("Connection %d acquired\n", connections[i]);
    }
    for (int i = 0; i < 5; i++) {
        releaseConnection(connections[rand() % 10]);
        printf("Connection %d released\n", connections[rand() % 10]);
    }
    return 0;
}