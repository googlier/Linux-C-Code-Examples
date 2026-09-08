#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
    int is_connected;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_GetInstance() {
    static ConnectionPool instance;
    return &instance;
}

int ConnectionPool_GetConnection() {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    if (pool->count == MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
        return -1;
    }
    pool->connections[pool->count].connection_id = pool->count;
    pool->connections[pool->count].is_connected = 1;
    return pool->count++;
}

void ConnectionPool_ReleaseConnection(int connection_id) {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    if (connection_id < 0 || connection_id >= pool->count) {
        printf("Invalid connection ID\n");
        return;
    }
    pool->connections[connection_id].is_connected = 0;
}

int main() {
    srand(time(NULL));
    int connections[MAX_CONNECTIONS];
    int i;

    for (i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = ConnectionPool_GetConnection();
    }

    for (i = 0; i < MAX_CONNECTIONS / 2; i++) {
        ConnectionPool_ReleaseConnection(connections[i]);
    }

    for (i = MAX_CONNECTIONS / 2; i < MAX_CONNECTIONS; i++) {
        connections[i] = ConnectionPool_GetConnection();
    }

    for (i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] != -1) {
            ConnectionPool_ReleaseConnection(connections[i]);
        }
    }

    return 0;
}