#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool->connections[i] = (Connection*)malloc(sizeof(Connection));
            pool->connections[i]->connection_id = i + 1;
        }
    }
    return pool;
}

Connection* getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count > 0) {
        pool->count--;
        return pool->connections[pool->count];
    } else {
        return NULL;
    }
}

void releaseConnection(Connection* conn) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = conn;
        pool->count++;
    }
}

int main() {
    srand(time(NULL));
    Connection* conn = getConnection();
    if (conn != NULL) {
        printf("Connection ID: %d\n", conn->connection_id);
        releaseConnection(conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}