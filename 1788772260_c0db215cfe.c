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
        instance.count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = 0;
        }
    }
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        int id = pool->count++;
        pool->connections[id] = 1;
        return id;
    } else {
        return -1; // No available connection
    }
}

void releaseConnection(int id) {
    ConnectionPool* pool = getInstance();
    if (id >= 0 && id < MAX_CONNECTIONS && pool->connections[id] == 1) {
        pool->connections[id] = 0;
        pool->count--;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int id = getConnection();
        if (id != -1) {
            printf("Connection %d acquired\n", id);
        } else {
            printf("No available connections\n");
        }
        if (id >= 0) {
            releaseConnection(id);
            printf("Connection %d released\n", id);
        }
    }

    return 0;
}