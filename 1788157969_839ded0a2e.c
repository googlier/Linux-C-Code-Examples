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
    static ConnectionPool instance;
    if (instance.count == 0) {
        instance.count = 5;
        for (int i = 0; i < instance.count; i++) {
            instance.connections[i] = i + 1;
        }
    }
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connection;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int connection = getConnection();
        if (connection != -1) {
            printf("Got connection %d\n", connection);
            releaseConnection(connection);
        } else {
            printf("No available connections\n");
        }
    }
    return 0;
}