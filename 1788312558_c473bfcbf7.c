#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int ConnectionPool_getConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count >= MAX_CONNECTIONS) {
        printf("Connection pool full\n");
        return -1;
    }
    int conn_id = pool->count;
    pool->connections[pool->count++] = conn_id;
    return conn_id;
}

void ConnectionPool_releaseConnection(int conn_id) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn_id) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
    if (i == pool->count) {
        printf("Invalid connection ID\n");
    }
}

int main() {
    srand(time(NULL));
    int i, conn_id;
    for (i = 0; i < 10; i++) {
        conn_id = ConnectionPool_getConnection();
        if (conn_id != -1) {
            printf("Connection %d allocated\n", conn_id);
        }
    }
    for (i = 0; i < 5; i++) {
        conn_id = rand() % MAX_CONNECTIONS;
        ConnectionPool_releaseConnection(conn_id);
        printf("Connection %d released\n", conn_id);
    }
    return 0;
}