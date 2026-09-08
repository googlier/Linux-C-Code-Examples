#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_id;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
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

int GetConnectionId() {
    srand(time(NULL));
    return rand() % 1000;
}

void UseConnection(ConnectionPool* pool, int id) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count].connection_id = id;
        pool->count++;
        printf("Connection %d used\n", id);
    } else {
        printf("No available connections\n");
    }
}

int main() {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    for (int i = 0; i < 15; i++) {
        int id = GetConnectionId();
        UseConnection(pool, id);
    }
    return 0;
}