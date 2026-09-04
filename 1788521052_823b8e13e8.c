#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int in_use;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPoolGetInstance() {
    static ConnectionPool instance;
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i].id = i;
            instance.connections[i].in_use = 0;
        }
        instance.count = MAX_CONNECTIONS;
        initialized = 1;
    }

    return &instance;
}

int getConnection() {
    ConnectionPool* pool = ConnectionPoolGetInstance();
    for (int i = 0; i < pool->count; i++) {
        if (!pool->connections[i].in_use) {
            pool->connections[i].in_use = 1;
            return pool->connections[i].id;
        }
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionPool* pool = ConnectionPoolGetInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i].id == id) {
            pool->connections[i].in_use = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int ids[10];
    for (int i = 0; i < 10; i++) {
        ids[i] = getConnection();
        if (ids[i] != -1) {
            printf("Connection %d obtained\n", ids[i]);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        releaseConnection(ids[i]);
        printf("Connection %d released\n", ids[i]);
    }

    return 0;
}