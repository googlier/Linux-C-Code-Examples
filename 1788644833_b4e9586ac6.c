#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int is_connected;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count >= MAX_CONNECTIONS) {
        printf("No available connections\n");
        return -1;
    }
    pool->connections[pool->count].id = pool->count + 1;
    pool->connections[pool->count].is_connected = 1;
    return pool->connections[pool->count].id;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i].id == id) {
            pool->connections[i].is_connected = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int id = getConnection();
    if (id != -1) {
        printf("Connection ID: %d\n", id);
        // Simulate some operations with the connection
        sleep(rand() % 5);
        releaseConnection(id);
    }
    return 0;
}