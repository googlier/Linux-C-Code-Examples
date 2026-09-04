#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPoolInstance = NULL;

ConnectionPool* GetConnectionPoolInstance() {
    if (ConnectionPoolInstance == NULL) {
        ConnectionPoolInstance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        ConnectionPoolInstance->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            ConnectionPoolInstance->connections[i] = i + 1;
        }
    }
    return ConnectionPoolInstance;
}

int GetConnection() {
    ConnectionPool* pool = GetConnectionPoolInstance();
    if (pool->count > 0) {
        int connection = pool->connections[--pool->count];
        return connection;
    }
    return -1;
}

void ReleaseConnection(int connection) {
    ConnectionPool* pool = GetConnectionPoolInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connection;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        int connection = GetConnection();
        if (connection != -1) {
            printf("Connection %d acquired\n", connection);
            ReleaseConnection(connection);
        } else {
            printf("No available connections\n");
        }
    }
    return 0;
}