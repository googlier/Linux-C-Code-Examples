#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_GetInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int GetConnection() {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = pool->count;
        return pool->count;
    }
    return -1;
}

void FreeConnection(int connection) {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

// Problem: Simulate a simple database connection manager using a Singleton pattern
int main() {
    srand(time(NULL));

    int connections[10];
    for (int i = 0; i < 10; i++) {
        connections[i] = GetConnection();
        if (connections[i] != -1) {
            printf("Connection %d obtained\n", connections[i]);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        FreeConnection(connections[i]);
        printf("Connection %d freed\n", connections[i]);
    }

    return 0;
}