#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* get_connection_pool() {
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
        srand(time(NULL));
    }
    return pool;
}

int get_connection() {
    ConnectionPool* pool = get_connection_pool();
    if (pool->count < MAX_CONNECTIONS) {
        int conn = rand() % 100;
        pool->connections[pool->count++] = conn;
        return conn;
    }
    return -1; // No available connections
}

void release_connection(int conn) {
    ConnectionPool* pool = get_connection_pool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

int main() {
    int conn1 = get_connection();
    if (conn1 != -1) {
        printf("Connection 1: %d\n", conn1);
        release_connection(conn1);
    } else {
        printf("No available connections\n");
    }

    int conn2 = get_connection();
    if (conn2 != -1) {
        printf("Connection 2: %d\n", conn2);
        release_connection(conn2);
    } else {
        printf("No available connections\n");
    }

    return 0;
}